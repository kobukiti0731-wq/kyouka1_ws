#!/usr/bin/env python3
import argparse
import time
import rclpy
from rclpy.node import Node
from kyouka1_nav_rl.srv import ResetEpisode, GetObservation, GetStatus


def wait_service(client, timeout):
    if client.service_is_ready():
        return True
    return client.wait_for_service(timeout_sec=timeout)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--timeout', type=float, default=10.0)
    parser.add_argument('--retries', type=int, default=5)
    args = parser.parse_args()

    if not rclpy.ok():
        rclpy.init()
    node = Node('kyouka1_env_init')

    reset_cli = node.create_client(ResetEpisode, '/kyouka1_env/reset_episode')
    obs_cli = node.create_client(GetObservation, '/kyouka1_env/get_observation')
    status_cli = node.create_client(GetStatus, '/kyouka1_env/get_status')

    ok = False
    for _ in range(args.retries):
        if not wait_service(reset_cli, args.timeout):
            time.sleep(0.5)
            continue
        if not wait_service(obs_cli, args.timeout):
            time.sleep(0.5)
            continue
        if not wait_service(status_cli, args.timeout):
            time.sleep(0.5)
            continue

        future = reset_cli.call_async(ResetEpisode.Request())
        rclpy.spin_until_future_complete(node, future, timeout_sec=args.timeout)
        res = future.result()
        if res is None or not getattr(res, 'ok', False):
            time.sleep(0.5)
            continue

        future = obs_cli.call_async(GetObservation.Request())
        rclpy.spin_until_future_complete(node, future, timeout_sec=args.timeout)
        res = future.result()
        if res is None or not getattr(res, 'ok', False):
            time.sleep(0.5)
            continue

        future = status_cli.call_async(GetStatus.Request())
        rclpy.spin_until_future_complete(node, future, timeout_sec=args.timeout)
        res = future.result()
        if res is None:
            time.sleep(0.5)
            continue

        ok = True
        break

    if ok:
        print('[init_env] ok', flush=True)
    else:
        print('[init_env] failed', flush=True)

    try:
        node.destroy_node()
    except Exception:
        pass
    if rclpy.ok():
        rclpy.shutdown()


if __name__ == '__main__':
    main()
