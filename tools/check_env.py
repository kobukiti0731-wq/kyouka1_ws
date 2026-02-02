#!/usr/bin/env python3
import argparse
import csv
import os
import random
import time
from dataclasses import dataclass
from datetime import datetime
from typing import Dict, List, Tuple

import numpy as np
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
from std_msgs.msg import String

import yaml

from kyouka1_nav_rl.srv import ResetEpisode, GetObservation, GetStatus


def load_config(path: str) -> Dict:
    with open(path, 'r', encoding='utf-8') as f:
        return yaml.safe_load(f)


def now_ts() -> str:
    return datetime.now().strftime('%Y%m%d_%H%M%S')


def has_nan_inf(arr: np.ndarray) -> Tuple[bool, bool]:
    return bool(np.isnan(arr).any()), bool(np.isinf(arr).any())


@dataclass
class EpisodeResult:
    episode_id: int
    steps: int
    done_reason: str
    dg_end: float
    min_scan_end: float
    obs_bad_count: int
    obs_total_count: int


class EnvChecker:
    def __init__(self, node: Node, config: Dict):
        self.node = node
        self.config = config
        self.beams = int(config.get('beams', 20))
        self.expected_obs_len = self.beams + 4
        self.dt = float(config.get('dt', 0.1))
        self.v_max = float(config.get('v_max', 0.22))
        self.w_max = float(config.get('w_max', 1.0))
        self.max_steps = int(config.get('max_steps', 500))
        self.dg_max = float(config.get('dg_max', 7.5))

        self.cmd_pub = node.create_publisher(Twist, '/cmd_vel', 10)
        self.reset_cli = node.create_client(ResetEpisode, '/kyouka1_env/reset_episode')
        self.obs_cli = node.create_client(GetObservation, '/kyouka1_env/get_observation')
        self.status_cli = node.create_client(GetStatus, '/kyouka1_env/get_status')

        self.last_event = None
        self.event_count = 0
        node.create_subscription(String, '/kyouka1_env/event', self._on_event, 10)

    def _on_event(self, msg):
        # Accept any message type with .data
        try:
            self.last_event = msg.data
            self.event_count += 1
        except Exception:
            pass

    def _wait_service(self, client, name: str, timeout: float = 5.0) -> bool:
        if client.service_is_ready():
            return True
        return client.wait_for_service(timeout_sec=timeout)

    def _call(self, client, req, timeout: float = 5.0):
        future = client.call_async(req)
        rclpy.spin_until_future_complete(self.node, future, timeout_sec=timeout)
        return future.result()

    def check_graph(self) -> Dict:
        topics = dict(self.node.get_topic_names_and_types())
        services = dict(self.node.get_service_names_and_types())

        required_topics = ['/scan', '/odom', '/cmd_vel']
        optional_topics = ['/model_states', '/kyouka1_env/event']
        required_services = [
            '/kyouka1_env/reset_episode',
            '/kyouka1_env/get_observation',
            '/kyouka1_env/get_status',
        ]
        gazebo_service_groups = {
            'spawn': ['/spawn_entity', '/gazebo/spawn_entity'],
            'set': ['/set_entity_state', '/gazebo/set_model_state'],
            'pause': ['/pause_physics', '/gazebo/pause_physics'],
            'unpause': ['/unpause_physics', '/gazebo/unpause_physics'],
        }

        topic_ok = {t: (t in topics) for t in required_topics}
        optional_ok = {t: (t in topics) for t in optional_topics}
        service_ok = {s: (s in services) for s in required_services}
        gazebo_ok = {k: any(name in services for name in v) for k, v in gazebo_service_groups.items()}

        return {
            'topics': topic_ok,
            'optional_topics': optional_ok,
            'services': service_ok,
            'gazebo_services': gazebo_ok,
            'all_topics': list(topics.keys()),
            'all_services': list(services.keys()),
        }

    def reset_and_get(self) -> Tuple[bool, str, np.ndarray, Dict]:
        if not self._wait_service(self.reset_cli, 'reset_episode'):
            return False, 'reset service unavailable', np.array([]), {}
        if not self._wait_service(self.obs_cli, 'get_observation'):
            return False, 'get_observation service unavailable', np.array([]), {}
        if not self._wait_service(self.status_cli, 'get_status'):
            return False, 'get_status service unavailable', np.array([]), {}

        reset_res = self._call(self.reset_cli, ResetEpisode.Request())
        if reset_res is None or not getattr(reset_res, 'ok', False):
            return False, 'reset failed', np.array([]), {}

        obs_res = self._call(self.obs_cli, GetObservation.Request())
        if obs_res is None or not getattr(obs_res, 'ok', False):
            return False, 'get_observation failed', np.array([]), {}

        obs = np.array(obs_res.obs, dtype=np.float32)
        status_res = self._call(self.status_cli, GetStatus.Request())
        status = {
            'dg': float(status_res.dg) if status_res is not None else 0.0,
            'min_scan': float(status_res.min_scan) if status_res is not None else 0.0,
            'step': int(status_res.step) if status_res is not None else 0,
            'is_success': bool(status_res.is_success) if status_res is not None else False,
            'is_collision': bool(status_res.is_collision) if status_res is not None else False,
            'is_timeout': bool(status_res.is_timeout) if status_res is not None else False,
        }
        return True, 'ok', obs, status

    def get_observation(self) -> Tuple[bool, np.ndarray]:
        if not self._wait_service(self.obs_cli, 'get_observation'):
            return False, np.array([])
        obs_res = self._call(self.obs_cli, GetObservation.Request())
        if obs_res is None or not getattr(obs_res, 'ok', False):
            return False, np.array([])
        return True, np.array(obs_res.obs, dtype=np.float32)

    def obs_to_goal_metrics(self, obs: np.ndarray) -> Tuple[float, float]:
        if len(obs) < self.expected_obs_len:
            return 0.0, 0.0
        dg_norm = float(obs[self.beams])
        wgt_norm = float(obs[self.beams + 1])
        dg = dg_norm * self.dg_max
        wgt = wgt_norm * np.pi
        return dg, wgt

    def random_episode(self, episode_id: int, safety_mult: int = 2) -> EpisodeResult:
        ok, msg, obs, status = self.reset_and_get()
        obs_bad = 0
        obs_total = 0
        if not ok:
            return EpisodeResult(episode_id, 0, f'reset_fail:{msg}', 0.0, 0.0, 1, 1)

        max_steps = self.max_steps
        safety_limit = max_steps * safety_mult
        steps = 0
        done_reason = 'safety_break'
        dg_end = 0.0
        min_scan_end = 0.0

        while steps < safety_limit:
            # random action
            cmd = Twist()
            cmd.linear.x = random.uniform(0.0, self.v_max)
            cmd.angular.z = random.uniform(-self.w_max, self.w_max)
            self.cmd_pub.publish(cmd)
            time.sleep(self.dt)

            obs_res = self._call(self.obs_cli, GetObservation.Request())
            if obs_res is None or not getattr(obs_res, 'ok', False):
                obs_bad += 1
                obs_total += 1
            else:
                obs_arr = np.array(obs_res.obs, dtype=np.float32)
                has_nan, has_inf = has_nan_inf(obs_arr)
                if len(obs_arr) < self.expected_obs_len or has_nan or has_inf:
                    obs_bad += 1
                obs_total += 1

            status_res = self._call(self.status_cli, GetStatus.Request())
            if status_res is None:
                steps += 1
                continue

            steps += 1
            dg_end = float(status_res.dg)
            min_scan_end = float(status_res.min_scan)
            if status_res.is_success:
                done_reason = 'success'
                break
            if status_res.is_collision:
                done_reason = 'collision'
                break
            if status_res.is_timeout:
                done_reason = 'timeout'
                break

        return EpisodeResult(
            episode_id=episode_id,
            steps=steps,
            done_reason=done_reason,
            dg_end=dg_end,
            min_scan_end=min_scan_end,
            obs_bad_count=obs_bad,
            obs_total_count=obs_total,
        )


def write_summary(path: str, summary: str):
    with open(path, 'w', encoding='utf-8') as f:
        f.write(summary)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--config', required=True)
    parser.add_argument('--reset-count', type=int, default=10)
    parser.add_argument('--episodes', type=int, default=50)
    parser.add_argument('--safety-mult', type=int, default=2)
    parser.add_argument('--goal-test', action='store_true', default=True)
    parser.add_argument('--goal-test-steps', type=int, default=30)
    parser.add_argument('--rotate-seconds', type=float, default=3.0)
    parser.add_argument('--rotate-speed', type=float, default=0.6)
    parser.add_argument('--output-dir', default=None)
    args = parser.parse_args()

    config = load_config(args.config)

    out_dir = args.output_dir
    if out_dir is None:
        out_dir = os.path.join('/home/user/kyouka1_ws/tools', 'check_logs', now_ts())
    os.makedirs(out_dir, exist_ok=True)

    rclpy.init()
    node = Node('kyouka1_env_checker')

    checker = EnvChecker(node, config)

    graph = checker.check_graph()

    graph_txt = os.path.join(out_dir, 'graph.txt')
    with open(graph_txt, 'w', encoding='utf-8') as f:
        f.write('=== Topics ===\n')
        for name, types in sorted(node.get_topic_names_and_types()):
            f.write(f'{name}: {types}\n')
        f.write('\n=== Services ===\n')
        for name, types in sorted(node.get_service_names_and_types()):
            f.write(f'{name}: {types}\n')

    reset_rows = []
    for rid in range(1, args.reset_count + 1):
        ok, msg, obs, status = checker.reset_and_get()
        obs_len = int(len(obs))
        has_nan, has_inf = (False, False)
        if obs_len > 0:
            has_nan, has_inf = has_nan_inf(obs)
        reset_rows.append({
            'reset_id': rid,
            'ok_reset': ok,
            'message': msg,
            'obs_len': obs_len,
            'has_nan': has_nan,
            'has_inf': has_inf,
            'dg': status.get('dg', 0.0),
            'min_scan': status.get('min_scan', 0.0),
            'step': status.get('step', 0),
        })

    episode_results: List[EpisodeResult] = []
    for eid in range(1, args.episodes + 1):
        episode_results.append(checker.random_episode(eid, safety_mult=args.safety_mult))

    goal_signal_rows = []
    if args.goal_test:
        ok, msg, obs, status = checker.reset_and_get()
        if ok:
            dg, wgt = checker.obs_to_goal_metrics(obs)
            goal_signal_rows.append({
                'phase': 'initial',
                'step': 0,
                'dg': dg,
                'wgt': wgt,
            })
            # rotate in place
            rate = 10
            steps = int(max(1, args.rotate_seconds * rate))
            for i in range(steps):
                cmd = Twist()
                cmd.linear.x = 0.0
                cmd.angular.z = float(args.rotate_speed)
                checker.cmd_pub.publish(cmd)
                time.sleep(1.0 / rate)
                ok_obs, obs_i = checker.get_observation()
                if ok_obs:
                    dg_i, wgt_i = checker.obs_to_goal_metrics(obs_i)
                    goal_signal_rows.append({
                        'phase': 'rotate',
                        'step': i + 1,
                        'dg': dg_i,
                        'wgt': wgt_i,
                    })
            # stop
            cmd = Twist()
            checker.cmd_pub.publish(cmd)
        else:
            goal_signal_rows.append({'phase': f'goal_test_fail:{msg}', 'step': 0, 'dg': 0.0, 'wgt': 0.0})

    # Write CSVs
    reset_csv = os.path.join(out_dir, 'reset_checks.csv')
    with open(reset_csv, 'w', newline='', encoding='utf-8') as f:
        writer = csv.DictWriter(f, fieldnames=list(reset_rows[0].keys()))
        writer.writeheader()
        writer.writerows(reset_rows)

    ep_csv = os.path.join(out_dir, 'episodes.csv')
    with open(ep_csv, 'w', newline='', encoding='utf-8') as f:
        writer = csv.DictWriter(
            f,
            fieldnames=['episode_id', 'steps', 'done_reason', 'dg_end', 'min_scan_end', 'obs_bad_count', 'obs_total_count'],
        )
        writer.writeheader()
        for ep in episode_results:
            writer.writerow({
                'episode_id': ep.episode_id,
                'steps': ep.steps,
                'done_reason': ep.done_reason,
                'dg_end': ep.dg_end,
                'min_scan_end': ep.min_scan_end,
                'obs_bad_count': ep.obs_bad_count,
                'obs_total_count': ep.obs_total_count,
            })

    goal_csv = os.path.join(out_dir, 'goal_signal.csv')
    if goal_signal_rows:
        with open(goal_csv, 'w', newline='', encoding='utf-8') as f:
            writer = csv.DictWriter(f, fieldnames=['phase', 'step', 'dg', 'wgt'])
            writer.writeheader()
            writer.writerows(goal_signal_rows)

    # Summary
    reset_fail = [r for r in reset_rows if not r['ok_reset']]
    obs_len_bad = [r for r in reset_rows if r['obs_len'] < checker.expected_obs_len]
    obs_nan = [r for r in reset_rows if r['has_nan']]
    obs_inf = [r for r in reset_rows if r['has_inf']]

    reason_counts: Dict[str, int] = {}
    short_eps = 0
    safety_break = 0
    for ep in episode_results:
        reason_counts[ep.done_reason] = reason_counts.get(ep.done_reason, 0) + 1
        if ep.steps <= 2:
            short_eps += 1
        if ep.done_reason == 'safety_break':
            safety_break += 1

    summary_lines = []
    summary_lines.append('=== kyouka1_env CHECK SUMMARY ===')
    summary_lines.append(f'output_dir: {out_dir}')
    summary_lines.append('')
    summary_lines.append('[Graph]')
    summary_lines.append(f"topics_ok: {graph['topics']}")
    summary_lines.append(f"optional_topics_ok: {graph['optional_topics']}")
    summary_lines.append(f"services_ok: {graph['services']}")
    summary_lines.append(f"gazebo_services_ok: {graph['gazebo_services']}")
    summary_lines.append(f'graph_file: {graph_txt}')
    summary_lines.append('')
    summary_lines.append('[Reset Checks]')
    summary_lines.append(f'reset_count: {args.reset_count}')
    summary_lines.append(f'reset_failures: {len(reset_fail)}')
    summary_lines.append(f'obs_len_bad: {len(obs_len_bad)} (expected >= {checker.expected_obs_len})')
    summary_lines.append(f'obs_nan: {len(obs_nan)}')
    summary_lines.append(f'obs_inf: {len(obs_inf)}')
    summary_lines.append('')
    summary_lines.append('[Episode Checks]')
    summary_lines.append(f'episodes: {args.episodes}')
    summary_lines.append(f'reason_counts: {reason_counts}')
    summary_lines.append(f'episode_len<=2: {short_eps}')
    summary_lines.append(f'safety_break: {safety_break}')
    if goal_signal_rows:
        wgt_vals = [row['wgt'] for row in goal_signal_rows if row['phase'] == 'rotate']
        if wgt_vals:
            wgt_span = max(wgt_vals) - min(wgt_vals)
            summary_lines.append(f'goal_signal_wgt_span: {wgt_span:.3f}')
    summary_lines.append('')
    summary_lines.append('[Hints]')
    if any(not v for v in graph['topics'].values()):
        summary_lines.append('- Missing /scan or /odom or /cmd_vel: check robot model + plugins')
    if any(not v for v in graph['services'].values()):
        summary_lines.append('- Missing kyouka1_env services: env_node not running')
    if not all(graph['gazebo_services'].values()):
        summary_lines.append('- Missing Gazebo spawn/set/pause service: gazebo_ros plugins missing')
    if len(reset_fail) > 0:
        summary_lines.append('- Reset failed: check /kyouka1_env/reset_episode and Gazebo service calls')
    if len(obs_len_bad) > 0:
        summary_lines.append('- Observation length mismatch: beams config or /scan parser issue')
    if len(obs_nan) > 0 or len(obs_inf) > 0:
        summary_lines.append('- NaN/Inf in obs: sensor or clipping bug')
    if short_eps > max(1, args.episodes // 2):
        summary_lines.append('- Many episodes ended in 1-2 steps: done condition too strict or scan invalid')
    if reason_counts.get('timeout', 0) == 0:
        summary_lines.append('- No timeouts observed: step counter/timeout condition may be wrong')
    if safety_break > 0:
        summary_lines.append('- safety_break occurred: done flag never raised (check status service)')
    if goal_signal_rows:
        if wgt_vals and wgt_span < 0.2:
            summary_lines.append('- wgt 변화가 거의 없음: goal/odom座標系ずれ or yaw計算ミス疑い')

    summary_path = os.path.join(out_dir, 'summary.txt')
    write_summary(summary_path, '\n'.join(summary_lines) + '\n')

    node.destroy_node()
    rclpy.shutdown()

    print('Done.')
    print(f'Logs: {out_dir}')
    print(f'- summary: {summary_path}')
    print(f'- reset csv: {reset_csv}')
    print(f'- episodes csv: {ep_csv}')
    if goal_signal_rows:
        print(f'- goal signal csv: {goal_csv}')


if __name__ == '__main__':
    main()
