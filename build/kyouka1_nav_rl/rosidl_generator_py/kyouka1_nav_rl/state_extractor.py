import math
from typing import Tuple, Dict

import numpy as np


def quaternion_to_yaw(q) -> float:
    siny_cosp = 2.0 * (q.w * q.z + q.x * q.y)
    cosy_cosp = 1.0 - 2.0 * (q.y * q.y + q.z * q.z)
    return math.atan2(siny_cosp, cosy_cosp)


def wrap_to_pi(angle: float) -> float:
    return math.atan2(math.sin(angle), math.cos(angle))


class StateExtractor:
    def __init__(self, config: Dict):
        self.beams = int(config.get('beams', 20))
        self.fov_deg = float(config.get('fov_deg', 180.0))
        self.max_range = float(config.get('max_range', 10.0))
        self.dg_max = float(config.get('dg_max', 7.5))
        self.v_max = float(config.get('v_max', 0.22))
        self.w_max = float(config.get('w_max', 1.0))

    def _sanitize_range(self, r: float, range_min: float) -> float:
        if math.isinf(r) or math.isnan(r):
            return self.max_range
        r = max(r, range_min)
        if r > self.max_range:
            r = self.max_range
        return r

    def _sample_scan(self, scan_msg) -> np.ndarray:
        ranges = scan_msg.ranges
        if not ranges:
            return np.full(self.beams, self.max_range, dtype=np.float32)

        angle_min = scan_msg.angle_min
        angle_inc = scan_msg.angle_increment
        total = len(ranges)

        fov_rad = math.radians(self.fov_deg)
        desired_min = -fov_rad / 2.0
        desired_max = fov_rad / 2.0

        start_idx = int(round((desired_min - angle_min) / angle_inc))
        end_idx = int(round((desired_max - angle_min) / angle_inc))
        start_idx = max(0, min(total - 1, start_idx))
        end_idx = max(0, min(total - 1, end_idx))
        if end_idx <= start_idx:
            start_idx = 0
            end_idx = total - 1

        indices = np.linspace(start_idx, end_idx, self.beams).astype(int)
        sampled = np.empty(self.beams, dtype=np.float32)
        for i, idx in enumerate(indices):
            r = self._sanitize_range(ranges[idx], scan_msg.range_min)
            sampled[i] = r
        return sampled

    def process(self, scan_msg, odom_msg, goal_xy: Tuple[float, float], robot_pose=None) -> Tuple[np.ndarray, Dict]:
        sampled = self._sample_scan(scan_msg)
        min_scan = float(np.min(sampled))
        n_norm = np.clip(sampled / self.max_range, 0.0, 1.0)

        pose = odom_msg.pose.pose
        twist = odom_msg.twist.twist
        yaw = quaternion_to_yaw(pose.orientation)
        v = float(twist.linear.x)
        w = float(twist.angular.z)

        if robot_pose is not None:
            if isinstance(robot_pose, tuple):
                rx, ry, ryaw = robot_pose
            else:
                rx = robot_pose.position.x
                ry = robot_pose.position.y
                ryaw = quaternion_to_yaw(robot_pose.orientation)
        else:
            rx = pose.position.x
            ry = pose.position.y
            ryaw = yaw

        if goal_xy is None:
            dg = self.dg_max
            wgt = 0.0
        else:
            dx = goal_xy[0] - rx
            dy = goal_xy[1] - ry
            dg = math.hypot(dx, dy)
            omega_g = math.atan2(dy, dx)
            wgt = wrap_to_pi(omega_g - ryaw)

        dg_norm = min(dg / self.dg_max, 1.0)
        wgt_norm = wgt / math.pi
        v_norm = 0.0 if self.v_max <= 0.0 else max(0.0, min(v / self.v_max, 1.0))
        w_norm = 0.0 if self.w_max <= 0.0 else max(-1.0, min(w / self.w_max, 1.0))

        obs = np.concatenate([n_norm, np.array([dg_norm, wgt_norm, v_norm, w_norm], dtype=np.float32)])
        metrics = {
            'dg': dg,
            'wgt': wgt,
            'v': v,
            'w': w,
            'min_scan': min_scan,
            'yaw': ryaw,
        }
        return obs.astype(np.float32), metrics
