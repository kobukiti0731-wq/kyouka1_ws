import time
from typing import Optional

import gymnasium as gym
import numpy as np
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
import yaml

from kyouka1_nav_rl.srv import ResetEpisode, GetObservation, GetStatus
from kyouka1_nav_rl.reward_done import RewardDone


def load_config(path: str):
    with open(path, 'r', encoding='utf-8') as f:
        return yaml.safe_load(f)


class Kyouka1Env(gym.Env):
    metadata = {'render_modes': []}

    def __init__(self, config_path: str, service_timeout: float = 20.0):
        super().__init__()
        self.config = load_config(config_path)
        self.service_timeout = service_timeout

        self.beams = int(self.config.get('beams', 20))
        self.dt = float(self.config.get('dt', 0.1))
        self.v_max = float(self.config.get('v_max', 0.22))
        self.w_max = float(self.config.get('w_max', 1.0))
        self.dg_max = float(self.config.get('dg_max', 7.5))
        self.cmd_vel_topic = self.config.get('cmd_vel_topic', '/cmd_vel')

        if not rclpy.ok():
            rclpy.init()
        self.node = Node('kyouka1_gym_env')

        self.cmd_pub = self.node.create_publisher(Twist, self.cmd_vel_topic, 10)
        self.reset_cli = self.node.create_client(ResetEpisode, '/kyouka1_env/reset_episode')
        self.obs_cli = self.node.create_client(GetObservation, '/kyouka1_env/get_observation')
        self.status_cli = self.node.create_client(GetStatus, '/kyouka1_env/get_status')

        obs_size = self.beams + 4
        self.observation_space = gym.spaces.Box(low=-1.0, high=1.0, shape=(obs_size,), dtype=np.float32)
        self.action_space = gym.spaces.Box(low=-1.0, high=1.0, shape=(2,), dtype=np.float32)

        self.reward_done = RewardDone(self.config)
        self.step_count = 0
        self.di = 1.0
        self.prev_dg = None

    def _call(self, client, req, timeout: Optional[float] = None):
        timeout = timeout if timeout is not None else self.service_timeout
        for _ in range(5):
            if not client.service_is_ready():
                if not client.wait_for_service(timeout_sec=timeout):
                    time.sleep(0.2)
                    continue
            future = client.call_async(req)
            rclpy.spin_until_future_complete(self.node, future, timeout_sec=timeout)
            if future.result() is not None:
                return future.result()
            time.sleep(0.2)
        raise RuntimeError('Service call failed')

    def _get_observation(self, retries: int = 50):
        for _ in range(retries):
            res = self._call(self.obs_cli, GetObservation.Request())
            if res.ok and len(res.obs) == self.beams + 4:
                return np.array(res.obs, dtype=np.float32)
            time.sleep(0.05)
        raise RuntimeError('Observation not ready')

    def reset(self, seed: Optional[int] = None, options=None):
        super().reset(seed=seed)
        self._call(self.reset_cli, ResetEpisode.Request())
        obs = self._get_observation()
        dg = float(obs[self.beams]) * self.dg_max
        self.di = max(dg, 1e-6)
        self.prev_dg = dg
        self.step_count = 0
        info = {}
        return obs, info

    def step(self, action):
        action = np.clip(action, -1.0, 1.0)
        v = (float(action[0]) + 1.0) * 0.5 * self.v_max
        w = float(action[1]) * self.w_max

        cmd = Twist()
        cmd.linear.x = v
        cmd.angular.z = w
        self.cmd_pub.publish(cmd)
        time.sleep(self.dt)

        obs = self._get_observation()
        status = self._call(self.status_cli, GetStatus.Request())

        wgt_norm = float(obs[self.beams + 1])
        wgt = wgt_norm * np.pi
        reward, reward_terms = self.reward_done.compute_reward(
            dg=float(status.dg),
            wgt=wgt,
            min_scan=float(status.min_scan),
            di=self.di,
            prev_dg=self.prev_dg,
            step=int(status.step),
        )
        self.prev_dg = float(status.dg)

        terminated = bool(status.is_success or status.is_collision)
        truncated = bool(status.is_timeout)

        if terminated or truncated:
            stop = Twist()
            stop.linear.x = 0.0
            stop.angular.z = 0.0
            self.cmd_pub.publish(stop)

        info = {
            'is_success': bool(status.is_success),
            'is_collision': bool(status.is_collision),
            'is_timeout': bool(status.is_timeout),
            'dg': float(status.dg),
            'min_scan': float(status.min_scan),
            'step': int(status.step),
        }
        # Expose reward components for logging/analysis
        info['reward_components'] = dict(reward_terms)
        info.update(reward_terms)

        return obs, float(reward), terminated, truncated, info

    def close(self):
        try:
            self.node.destroy_node()
        except Exception:
            pass
        if rclpy.ok():
            rclpy.shutdown()
