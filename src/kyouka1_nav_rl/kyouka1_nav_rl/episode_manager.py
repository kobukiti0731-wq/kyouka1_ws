import math
import random
from typing import Dict, List, Tuple

from geometry_msgs.msg import Twist
from ament_index_python.packages import get_package_share_directory

from .gazebo_api import pose_from_xy_yaw


def _distance(a: Tuple[float, float], b: Tuple[float, float]) -> float:
    dx = a[0] - b[0]
    dy = a[1] - b[1]
    return math.hypot(dx, dy)


class EpisodeManager:
    def __init__(self, config: Dict, gazebo_api, logger, registry=None):
        self.config = config
        self.gz = gazebo_api
        self.logger = logger
        self.registry = registry
        seed = config.get('seed', None)
        self.rand = random.Random(seed)

        self.world_size = float(config.get('world_size', 10.0))
        self.margin_wall = float(config.get('margin_wall', 0.7))
        self.margin_robot = float(config.get('margin_robot', 1.0))
        self.margin_obs = float(config.get('margin_obs', 0.8))
        self.goal_margin_obs = float(config.get('goal_margin_obs', 1.0))
        self.goal_margin_robot = float(config.get('goal_margin_robot', 1.0))
        self.obstacle_size = float(config.get('obstacle_size', 0.5))
        self.goal_size = float(config.get('goal_size', 0.3))
        self.max_tries = int(config.get('max_tries', 200))
        self.robot_model_name = config.get('robot_model_name', 'turtlebot3_burger')
        self.unique_entity_names = bool(config.get('unique_entity_names', False))
        self.spawn_log = bool(config.get('spawn_log', True))
        self.episode_id = 0
        self._current_entities: List[str] = []

        share = get_package_share_directory('kyouka1_nav_rl')
        with open(f"{share}/models/obstacle_box/model.sdf", 'r', encoding='utf-8') as f:
            self.obstacle_sdf = f.read()
        with open(f"{share}/models/goal_marker/model.sdf", 'r', encoding='utf-8') as f:
            self.goal_sdf = f.read()

        self.last_goal_xy = None
        self._spawned = set()

    def _entity_exists(self, name: str) -> bool:
        if self.registry is not None:
            if self.registry.names():
                return self.registry.has(name)
            return name in self._spawned
        return name in self._spawned

    def _place_entity(self, name: str, sdf: str, pose, twist: Twist = None) -> bool:
        if self._entity_exists(name):
            if self.gz.set_model_state(name, pose, twist=twist):
                if self.spawn_log:
                    self.logger.info(f'set_model_state ok: {name}')
                return True

        if self.gz.spawn_entity(name, sdf, pose):
            self._spawned.add(name)
            if self.spawn_log:
                self.logger.info(f'spawn_entity ok: {name}')
            return True

        if self.gz.set_model_state(name, pose, twist=twist):
            self._spawned.add(name)
            if self.spawn_log:
                self.logger.info(f'set_model_state ok(after spawn fail): {name}')
            return True

        if self.gz.delete_entity(name) and self.gz.spawn_entity(name, sdf, pose):
            self._spawned.add(name)
            if self.spawn_log:
                self.logger.info(f'delete+spawn ok: {name}')
            return True
        if self.spawn_log:
            self.logger.warn(f'place_entity failed: {name}')
        return False

    def _delete_entities(self, names: List[str]):
        for name in names:
            if not self.gz.delete_entity(name):
                self.logger.warn(f'Delete failed for {name} (may not exist)')

    def _sample_xy(self, margin_extra: float, margin_wall: float) -> Tuple[float, float]:
        half = self.world_size / 2.0
        limit = half - margin_wall - margin_extra
        x = self.rand.uniform(-limit, limit)
        y = self.rand.uniform(-limit, limit)
        return x, y

    def _sample_obstacles(self) -> List[Tuple[float, float]]:
        half_size = self.obstacle_size / 2.0
        margin_wall = self.margin_wall
        margin_robot = self.margin_robot
        margin_obs = self.margin_obs

        for relax in range(3):
            positions: List[Tuple[float, float]] = []
            for _ in range(self.max_tries):
                pos = self._sample_xy(half_size, margin_wall)
                if _distance(pos, (0.0, 0.0)) < margin_robot:
                    continue
                if any(_distance(pos, other) < margin_obs for other in positions):
                    continue
                positions.append(pos)
                if len(positions) == 4:
                    return positions
            margin_wall *= 0.95
            margin_robot *= 0.9
            margin_obs *= 0.9
            self.logger.warn('Relaxing obstacle margins due to sampling failure')
        raise RuntimeError('Failed to sample obstacle positions')

    def _sample_goal(self, obstacles: List[Tuple[float, float]]) -> Tuple[float, float]:
        half_size = self.goal_size / 2.0
        margin_wall = self.margin_wall
        goal_margin_obs = self.goal_margin_obs
        goal_margin_robot = self.goal_margin_robot

        for relax in range(3):
            for _ in range(self.max_tries):
                pos = self._sample_xy(half_size, margin_wall)
                if _distance(pos, (0.0, 0.0)) < goal_margin_robot:
                    continue
                if any(_distance(pos, obs) < goal_margin_obs for obs in obstacles):
                    continue
                return pos
            margin_wall *= 0.95
            goal_margin_obs *= 0.9
            goal_margin_robot *= 0.9
            self.logger.warn('Relaxing goal margins due to sampling failure')
        raise RuntimeError('Failed to sample goal position')

    def reset_episode(self) -> Tuple[Tuple[float, float], List[Tuple[float, float]]]:
        self.gz.pause_physics()

        robot_pose = pose_from_xy_yaw(0.0, 0.0, 0.0, z=0.0)
        zero_twist = Twist()
        if not self.gz.set_model_state(self.robot_model_name, robot_pose, twist=zero_twist):
            self.logger.warn('Failed to reset robot pose')

        self.episode_id += 1
        if self.unique_entity_names and self._current_entities:
            self._delete_entities(self._current_entities)
            self._current_entities = []

        obstacles = self._sample_obstacles()
        for i, (x, y) in enumerate(obstacles):
            name = f'obstacle_{i}'
            if self.unique_entity_names:
                name = f'{name}_{self.episode_id}'
            pose = pose_from_xy_yaw(x, y, 0.0, z=self.obstacle_size / 2.0)
            if not self._place_entity(name, self.obstacle_sdf, pose):
                self.logger.warn(f'Failed to place {name}')
            self._current_entities.append(name)

        goal_xy = self._sample_goal(obstacles)
        goal_pose = pose_from_xy_yaw(goal_xy[0], goal_xy[1], 0.0, z=self.goal_size / 2.0)
        goal_name = 'goal'
        if self.unique_entity_names:
            goal_name = f'goal_{self.episode_id}'
        if not self._place_entity(goal_name, self.goal_sdf, goal_pose):
            self.logger.warn('Failed to place goal')
        self.last_goal_xy = goal_xy
        self._current_entities.append(goal_name)

        self.gz.unpause_physics()
        self.logger.info(
            f'Reset episode: goal=({goal_xy[0]:.2f},{goal_xy[1]:.2f}) ' +
            f'obstacles={[f"({o[0]:.2f},{o[1]:.2f})" for o in obstacles]}'
        )
        return goal_xy, obstacles
