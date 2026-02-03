import argparse
import os
import time
import yaml

import numpy as np
from stable_baselines3 import PPO
from torch.utils.tensorboard import SummaryWriter

from env_gymnasium import Kyouka1Env


def load_yaml(path: str):
    with open(path, 'r', encoding='utf-8') as f:
        return yaml.safe_load(f)


def resolve_workspace_root() -> str:
    env_ws = os.environ.get('KYOUKA1_WS')
    if env_ws:
        return os.path.abspath(env_ws)
    return os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))


def resolve_path(path: str, workspace_root: str, config_path: str) -> str:
    if os.path.isabs(path):
        return path

    ws_candidate = os.path.abspath(os.path.join(workspace_root, path))
    if os.path.exists(ws_candidate):
        return ws_candidate

    config_candidate = os.path.abspath(os.path.join(os.path.dirname(config_path), path))
    if os.path.exists(config_candidate):
        return config_candidate

    return ws_candidate


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--config', required=True, help='Path to ppo.yaml')
    parser.add_argument('--model', required=False, help='Path to model zip')
    parser.add_argument('--run_id', required=False, help='Run id for outputs')
    parser.add_argument('--seed', type=int, default=0)
    parser.add_argument('--episodes', type=int, default=None)
    args = parser.parse_args()

    config_path = os.path.abspath(args.config)
    cfg = load_yaml(config_path)
    workspace_root = resolve_workspace_root()

    env_config = cfg.get('env_config')
    if env_config is None:
        raise RuntimeError('env_config missing in ppo.yaml')
    env_config = resolve_path(str(env_config), workspace_root, config_path)

    outputs_root = cfg.get('outputs_root', os.path.join('outputs', 'runs'))
    outputs_root = resolve_path(str(outputs_root), workspace_root, config_path)
    run_id = args.run_id or str(cfg.get('run_id', time.strftime('run_%Y%m%d_%H%M%S')))
    run_dir = os.path.join(outputs_root, run_id)
    os.makedirs(run_dir, exist_ok=True)
    tb_dir = os.path.join(run_dir, 'tensorboard')
    os.makedirs(tb_dir, exist_ok=True)

    model_path = args.model
    if model_path is None:
        model_path = os.path.join(run_dir, 'models', 'ppo_final')
    # SB3 adds .zip automatically if missing; avoid double .zip
    if model_path.endswith('.zip'):
        model_path = model_path[:-4]

    eval_episodes = int(cfg.get('eval_episodes', 20))
    if args.episodes is not None:
        eval_episodes = int(args.episodes)

    np.random.seed(int(args.seed))

    env = Kyouka1Env(env_config)
    print(f'[eval] model_path={model_path}', flush=True)
    model = PPO.load(model_path)

    successes = 0
    collisions = 0
    timeouts = 0
    times = []
    distances = []

    dt = float(cfg.get('dt', 0.1))
    v_max = float(cfg.get('v_max', 0.22))
    stdout_steps = int(cfg.get('eval_stdout_steps', 50))
    tb_flush_steps = int(cfg.get('eval_tb_flush_steps', 50))
    writer = SummaryWriter(log_dir=tb_dir, flush_secs=int(cfg.get('tb_flush_secs', 5)))

    episode = 0
    total_steps = 0
    while eval_episodes <= 0 or episode < eval_episodes:
        episode += 1
        obs, _ = env.reset()
        done = False
        step = 0
        dist = 0.0
        info = {}
        comp_sums = {}
        while not done:
            action, _ = model.predict(obs, deterministic=True)
            obs, reward, terminated, truncated, info = env.step(action)
            done = terminated or truncated
            total_steps += 1
            v_norm = float(obs[env.beams + 2])
            v = max(0.0, min(v_norm * v_max, v_max))
            dist += v * dt
            step += 1
            reward_components = info.get('reward_components', {})
            for k, v in reward_components.items():
                comp_sums[k] = comp_sums.get(k, 0.0) + float(v)

            if stdout_steps > 0 and total_steps % stdout_steps == 0:
                total_r = sum(comp_sums.values())
                parts = ' '.join([f'{k}={v:+.3f}' for k, v in sorted(comp_sums.items())])
                print(f'step={total_steps} episode={episode} total_reward={total_r:+.3f} {parts}')

            if tb_flush_steps > 0 and total_steps % tb_flush_steps == 0:
                total_r = sum(comp_sums.values())
                writer.add_scalar('reward/total', total_r, total_steps)
                for k, v in comp_sums.items():
                    writer.add_scalar(f'reward/components/{k}', v, total_steps)
                writer.add_scalar('eval/step', total_steps, total_steps)
                writer.add_scalar('eval/episode', episode, total_steps)
                writer.flush()

        if info.get('is_success'):
            successes += 1
        elif info.get('is_collision'):
            collisions += 1
        elif info.get('is_timeout'):
            timeouts += 1

        times.append(step * dt)
        distances.append(dist)

        total_r = sum(comp_sums.values())
        writer.add_scalar('reward/total', total_r, total_steps)
        for k, v in comp_sums.items():
            writer.add_scalar(f'reward/components/{k}', v, total_steps)
        writer.add_scalar('eval/step', total_steps, total_steps)
        writer.add_scalar('eval/episode', episode, total_steps)
        writer.flush()

    total = float(max(1, eval_episodes))
    print(f'success_rate: {successes / total:.2f}')
    print(f'collision_rate: {collisions / total:.2f}')
    print(f'timeout_rate: {timeouts / total:.2f}')
    print(f'avg_time_sec: {np.mean(times):.2f}')
    print(f'avg_distance: {np.mean(distances):.2f}')

    try:
        writer.flush()
        writer.close()
    except Exception:
        pass

    env.close()


if __name__ == '__main__':
    main()
