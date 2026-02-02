import math
from typing import Dict, Tuple


class RewardDone:
    def __init__(self, config: Dict):
        self.dot = float(config.get('dot', 0.3))
        self.dgt = float(config.get('dgt', 0.2))
        self.max_steps = int(config.get('max_steps', 500))
        self.wall_threshold = float(config.get('wall_threshold', 0.25))
        self.use_progress_reward = bool(config.get('use_progress_reward', False))
        self.rc_scale = float(config.get('rc_scale', 80.0))
        self.rg_scale = float(config.get('rg_scale', 120.0))
        self.rg_time_bonus = float(config.get('rg_time_bonus', 0.0))
        self.rd_scale = float(config.get('rd_scale', 10.0))
        self.rd_clip = float(config.get('rd_clip', 1.0))
        self.rh_scale = float(config.get('rh_scale', 0.1))
        self.step_penalty = float(config.get('step_penalty', 0.0))

    def compute_reward(self, dg: float, wgt: float, min_scan: float, di: float, prev_dg: float = None, step: int = 0) -> Tuple[float, Dict]:
        rc = 0.0
        rg = 0.0
        rd = 0.0
        rh = 0.0
        rstep = 0.0

        if min_scan <= self.dot:
            rc = -self.rc_scale * (1.0 - (min_scan / self.dot))

        if dg <= self.dgt:
            rg = self.rg_scale
            if self.rg_time_bonus > 0.0 and self.max_steps > 0:
                rg += self.rg_time_bonus * max(0.0, (self.max_steps - step) / self.max_steps)

        if di > 0.0:
            if self.use_progress_reward and prev_dg is not None:
                rd = (prev_dg - dg) / di
            else:
                rd = -dg / di
            rd = self.rd_scale * rd
            if self.rd_clip > 0.0:
                rd = max(-self.rd_clip, min(self.rd_clip, rd))

        if abs(wgt) > 0.1:
            rh = -self.rh_scale * (abs(wgt) / math.pi)

        if self.step_penalty != 0.0:
            rstep = self.step_penalty

        total = rc + rg + rd + rh + rstep
        info = {'rc': rc, 'rg': rg, 'rd': rd, 'rh': rh, 'rstep': rstep}
        return total, info

    def termination(self, dg: float, min_scan: float, step: int) -> Tuple[bool, bool, bool]:
        success = dg <= self.dgt
        collision = (min_scan <= self.dot) or (min_scan <= self.wall_threshold)
        timeout = step >= self.max_steps

        if success:
            collision = False
            timeout = False
        elif collision:
            timeout = False

        return success, collision, timeout
