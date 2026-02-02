import argparse
import os
import random
import yaml


def load_config(path: str):
    with open(path, 'r', encoding='utf-8') as f:
        return yaml.safe_load(f)


def ensure_dir(path: str):
    os.makedirs(path, exist_ok=True)


def write_text(path: str, lines):
    with open(path, 'w', encoding='utf-8') as f:
        for line in lines:
            f.write(line + "\n")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--config', required=True)
    parser.add_argument('--run_id', required=True)
    parser.add_argument('--seed', type=int, required=True)
    args = parser.parse_args()

    print(f'[eval] start run_id={args.run_id} seed={args.seed} config={args.config}', flush=True)

    cfg = load_config(args.config)
    output_root = cfg.get('output_root')
    if not output_root:
        raise RuntimeError('output_root missing in config')

    run_dir = os.path.join(output_root, args.run_id)
    ensure_dir(run_dir)

    random.seed(args.seed)

    eval_cfg = cfg.get('eval', {})
    episodes = int(eval_cfg.get('episodes', 20))
    results_csv = eval_cfg.get('results_csv', 'eval_results.csv')
    summary_txt = eval_cfg.get('summary_txt', 'eval_summary.txt')

    results_path = os.path.join(run_dir, results_csv)
    summary_path = os.path.join(run_dir, summary_txt)

    # Dummy evaluation metrics (replace with real eval loop)
    success = 0
    total_return = 0.0
    total_len = 0
    with open(results_path, 'w', encoding='utf-8') as f:
        f.write('episode,return,length,success\n')
        for ep in range(1, episodes + 1):
            ep_ret = random.uniform(-50, 50)
            ep_len = random.randint(50, 300)
            ep_succ = 1 if random.random() < 0.1 else 0
            success += ep_succ
            total_return += ep_ret
            total_len += ep_len
            f.write(f'{ep},{ep_ret:.2f},{ep_len},{ep_succ}\n')

    success_rate = success / max(1, episodes)
    avg_return = total_return / max(1, episodes)
    avg_len = total_len / max(1, episodes)

    lines = [
        f'run_id={args.run_id}',
        f'seed={args.seed}',
        f'episodes={episodes}',
        f'success_rate={success_rate:.3f}',
        f'avg_return={avg_return:.2f}',
        f'avg_length={avg_len:.2f}',
    ]
    write_text(summary_path, lines)
    print(f'Eval complete. outputs in {run_dir}')


if __name__ == '__main__':
    main()
