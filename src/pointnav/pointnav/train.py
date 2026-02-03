import argparse
import os
import random
import time
import yaml


def load_config(path: str):
    with open(path, 'r', encoding='utf-8') as f:
        return yaml.safe_load(f)


def resolve_workspace_root() -> str:
    env_ws = os.environ.get('KYOUKA1_WS')
    if env_ws:
        return os.path.abspath(env_ws)
    return os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))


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


def ensure_dir(path: str):
    os.makedirs(path, exist_ok=True)


def write_log(path: str, lines):
    with open(path, 'w', encoding='utf-8') as f:
        for line in lines:
            f.write(line + "\n")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--config', required=True)
    parser.add_argument('--run_id', required=True)
    parser.add_argument('--seed', type=int, required=True)
    args = parser.parse_args()

    print(f'[train] start run_id={args.run_id} seed={args.seed} config={args.config}', flush=True)

    config_path = os.path.abspath(args.config)
    cfg = load_config(config_path)
    workspace_root = resolve_workspace_root()
    output_root = cfg.get('output_root')
    if not output_root:
        raise RuntimeError('output_root missing in config')
    output_root = resolve_path(str(output_root), workspace_root, config_path)

    run_dir = os.path.join(output_root, args.run_id)
    ensure_dir(run_dir)
    print(f'[train] output_dir={run_dir}', flush=True)

    random.seed(args.seed)

    dry_run = bool(cfg.get('debug', {}).get('dry_run', False))
    train_cfg = cfg.get('train', {})
    total_steps = int(train_cfg.get('total_steps', 10000))
    model_name = train_cfg.get('save_model_name', 'model.pt')
    log_name = train_cfg.get('log_name', 'train.log')
    metrics_csv = train_cfg.get('metrics_csv', 'train_metrics.csv')

    log_path = os.path.join(run_dir, log_name)
    metrics_path = os.path.join(run_dir, metrics_csv)
    model_path = os.path.join(run_dir, model_name)

    log_lines = []
    log_lines.append(f'run_id={args.run_id}')
    log_lines.append(f'seed={args.seed}')
    log_lines.append(f'total_steps={total_steps}')
    log_lines.append(f'dry_run={dry_run}')

    # Simulated training loop if dry_run
    if dry_run:
        ep = 0
        with open(metrics_path, 'w', encoding='utf-8') as f:
            f.write('episode,return,length\n')
            for step in range(0, total_steps, 1000):
                ep += 1
                ep_ret = random.uniform(-50, 50)
                ep_len = random.randint(50, 300)
                f.write(f'{ep},{ep_ret:.2f},{ep_len}\n')
                print(f'[train] step={step} ep={ep} ret={ep_ret:.2f} len={ep_len}', flush=True)
        with open(model_path, 'w', encoding='utf-8') as f:
            f.write('dummy model placeholder\n')
        log_lines.append('training: dry_run completed')
    else:
        # Placeholder: integrate actual PPO training here
        raise RuntimeError('dry_run is false but training implementation is not configured')

    write_log(log_path, log_lines)
    print(f'Train complete. outputs in {run_dir}')


if __name__ == '__main__':
    main()
