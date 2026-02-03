import argparse
import os
import time
from typing import Dict
import yaml

import numpy as np
from stable_baselines3 import PPO
from stable_baselines3.common.callbacks import CheckpointCallback
from stable_baselines3.common.callbacks import BaseCallback
from stable_baselines3.common.monitor import Monitor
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
    parser.add_argument('--episodes', type=int, default=None, help='Override total_episodes')
    parser.add_argument('--run_id', type=str, default=None, help='Override run_id for outputs')
    args = parser.parse_args()

    config_path = os.path.abspath(args.config)
    cfg = load_yaml(config_path)
    workspace_root = resolve_workspace_root()

    env_config = cfg.get('env_config')
    if env_config is None:
        raise RuntimeError('env_config missing in ppo.yaml')
    env_config = resolve_path(str(env_config), workspace_root, config_path)

    total_episodes = int(cfg.get('total_episodes', 1000))
    if args.episodes is not None:
        total_episodes = int(args.episodes)

    max_steps = int(cfg.get('max_steps', 500))
    total_timesteps = total_episodes * max_steps

    env = Monitor(Kyouka1Env(env_config))

    run_id = args.run_id or str(cfg.get('run_id', time.strftime('run_%Y%m%d_%H%M%S')))
    outputs_root = cfg.get('outputs_root', os.path.join('outputs', 'runs'))
    outputs_root = resolve_path(str(outputs_root), workspace_root, config_path)
    run_dir = os.path.join(outputs_root, run_id)
    log_dir = os.path.join(run_dir, 'tensorboard')
    model_dir = os.path.join(run_dir, 'models')
    os.makedirs(log_dir, exist_ok=True)
    os.makedirs(model_dir, exist_ok=True)
    print(f'[train] run_id={run_id} log_dir={log_dir} model_dir={model_dir}')

    seed = int(cfg.get('seed', 0))
    np.random.seed(seed)

    class RewardComponentCallback(BaseCallback):
        def __init__(self):
            super().__init__()
            self.writer = SummaryWriter(log_dir=log_dir, flush_secs=int(cfg.get('tb_flush_secs', 5)))
            # Emit an initial event so TensorBoard shows the run immediately.
            try:
                self.writer.add_scalar('run/ready', 1.0, 0)
                self.writer.add_text('run/info', f'run_id={run_id}', 0)
                self.writer.flush()
            except Exception:
                pass
            self.stdout_every_steps = int(cfg.get('stdout_log_steps', 50))
            self.tb_every_steps = int(cfg.get('tb_flush_steps', 50))
            self._reset_ep()

        def _reset_ep(self):
            self.ep_steps = 0
            self.comp_sums = {}
            self.last_info = {}

        def _accumulate(self, comp_dict: Dict):
            if not comp_dict:
                return
            for k, v in comp_dict.items():
                self.comp_sums[k] = self.comp_sums.get(k, 0.0) + float(v)

        def _log_episode(self):
            if self.ep_steps <= 0:
                return
            total = 0.0
            for k, v in self.comp_sums.items():
                total += v
                self.logger.record(f'reward_ep/sum_{k}', v)
                self.logger.record(f'reward_ep/avg_{k}', v / self.ep_steps)
                self.writer.add_scalar(f'reward_ep/sum_{k}', v, self.num_timesteps)
                self.writer.add_scalar(f'reward_ep/avg_{k}', v / self.ep_steps, self.num_timesteps)
            self.logger.record('reward_ep/total', total)
            self.logger.record('reward_ep/total_avg', total / self.ep_steps)
            self.writer.add_scalar('reward_ep/total', total, self.num_timesteps)
            self.writer.add_scalar('reward_ep/total_avg', total / self.ep_steps, self.num_timesteps)
            dg_end = self.last_info.get('dg')
            if dg_end is not None:
                self.logger.record('episode/final_dist_to_goal', float(dg_end))
                self.writer.add_scalar('episode/final_dist_to_goal', float(dg_end), self.num_timesteps)
            self.writer.flush()

        def _log_realtime(self):
            if self.ep_steps <= 0:
                return
            total = sum(self.comp_sums.values())
            if self.num_timesteps % self.tb_every_steps == 0:
                self.writer.add_scalar('reward/total', total, self.num_timesteps)
                for k, v in self.comp_sums.items():
                    self.writer.add_scalar(f'reward/components/{k}', v, self.num_timesteps)
                self.writer.flush()
            if self.num_timesteps % self.stdout_every_steps == 0:
                parts = ' '.join([f'{k}={v:+.3f}' for k, v in sorted(self.comp_sums.items())])
                print(f'step={self.num_timesteps} total={total:+.3f} {parts}')

        def _log_step(self, info: Dict):
            reward_terms = info.get('reward_components', {})
            if not reward_terms:
                return
            for k, v in reward_terms.items():
                self.writer.add_scalar(f'reward_step/{k}', float(v), self.num_timesteps)
            self.writer.flush()

        def _on_step(self) -> bool:
            infos = self.locals.get('infos', [])
            dones = self.locals.get('dones', [])
            for done, info in zip(dones, infos):
                self.ep_steps += 1
                self.last_info = info
                self._accumulate(info.get('reward_components'))
                self._log_step(info)
                self._log_realtime()
                if done:
                    total = sum(self.comp_sums.values())
                    parts = ' '.join([f'{k}={v:+.3f}' for k, v in sorted(self.comp_sums.items())])
                    flags = f"succ={int(info.get('is_success', False))} col={int(info.get('is_collision', False))} to={int(info.get('is_timeout', False))}"
                    dg_end = float(info.get('dg', 0.0))
                    print(f'ep_end step={self.num_timesteps} total={total:+.3f} {parts} {flags} dg_end={dg_end:.2f}')
                    self._log_episode()
                    self._reset_ep()
            return True

        def _on_training_end(self) -> None:
            try:
                self.writer.flush()
                self.writer.close()
            except Exception:
                pass

    class EpisodeStatsCallback(BaseCallback):
        def __init__(self):
            super().__init__()
            self.ep = 0
            self.succ = 0
            self.col = 0
            self.to = 0

        def _on_step(self) -> bool:
            infos = self.locals.get('infos', [])
            dones = self.locals.get('dones', [])
            for done, info in zip(dones, infos):
                if done:
                    self.ep += 1
                    if info.get('is_success'):
                        self.succ += 1
                    if info.get('is_collision'):
                        self.col += 1
                    if info.get('is_timeout'):
                        self.to += 1
                    ep_rew = info.get('episode', {}).get('r', None)
                    ep_len = info.get('episode', {}).get('l', None)
                    if ep_rew is not None:
                        self.logger.record('rollout/ep_return', ep_rew)
                    if ep_len is not None:
                        self.logger.record('rollout/ep_length', ep_len)
                    if self.ep > 0:
                        self.logger.record('rollout/success_rate', self.succ / self.ep)
                        self.logger.record('rollout/collision_rate', self.col / self.ep)
                        self.logger.record('rollout/timeout_rate', self.to / self.ep)
                    if ep_rew is not None and ep_len is not None:
                        print(f'ep={self.ep} return={ep_rew:.2f} len={ep_len} succ={self.succ} col={self.col} to={self.to}')
            return True

    model = PPO(
        'MlpPolicy',
        env,
        learning_rate=float(cfg.get('learning_rate', 3e-4)),
        n_steps=int(cfg.get('n_steps', 2048)),
        batch_size=int(cfg.get('batch_size', 64)),
        gamma=float(cfg.get('gamma', 0.99)),
        gae_lambda=float(cfg.get('gae_lambda', 0.95)),
        ent_coef=float(cfg.get('ent_coef', 0.0)),
        clip_range=float(cfg.get('clip_range', 0.2)),
        verbose=1,
        tensorboard_log=log_dir,
        seed=seed,
        device='cpu',
    )

    checkpoint_episodes = int(cfg.get('checkpoint_episodes', 10))
    save_freq = max(1, checkpoint_episodes * max_steps)
    checkpoint_callback = CheckpointCallback(
        save_freq=save_freq,
        save_path=model_dir,
        name_prefix='ppo',
    )

    tb_name = 'sb3'
    callback = [checkpoint_callback, EpisodeStatsCallback(), RewardComponentCallback()]
    model.learn(total_timesteps=total_timesteps, callback=callback, tb_log_name=tb_name)

    final_path = os.path.join(model_dir, 'ppo_final')
    model.save(final_path)
    env.close()


if __name__ == '__main__':
    main()
