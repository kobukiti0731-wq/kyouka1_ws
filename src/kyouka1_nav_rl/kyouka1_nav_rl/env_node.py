import os
import time
import yaml
import math

import rclpy
from ament_index_python.packages import get_package_share_directory
from rclpy.node import Node
from rclpy.executors import MultiThreadedExecutor
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.qos import QoSProfile, ReliabilityPolicy, DurabilityPolicy
from geometry_msgs.msg import PoseStamped
from sensor_msgs.msg import LaserScan
from nav_msgs.msg import Odometry
from std_msgs.msg import Float32, String
from geometry_msgs.msg import Twist

from .gazebo_api import GazeboApi
from .episode_manager import EpisodeManager
from .model_registry import ModelRegistry
from .state_extractor import StateExtractor, quaternion_to_yaw, wrap_to_pi
from .reward_done import RewardDone
from .srv import GetObservation, ResetEpisode, GetStatus


def load_config(path: str):
    with open(path, 'r', encoding='utf-8') as f:
        return yaml.safe_load(f)


class EnvNode(Node):
    def __init__(self):
        super().__init__('kyouka1_env_node')

        default_config = os.path.join(os.path.dirname(__file__), '..', 'config', 'env.yaml')
        default_config = os.path.abspath(default_config)
        self.declare_parameter('config', default_config)
        config_path = self.get_parameter('config').get_parameter_value().string_value
        self.config = load_config(config_path)

        self.cb_group = ReentrantCallbackGroup()
        self.gz = GazeboApi(self)
        self.model_registry = ModelRegistry(self)
        self.episode_manager = EpisodeManager(self.config, self.gz, self.get_logger(), registry=self.model_registry)
        self.state_extractor = StateExtractor(self.config)
        self.reward_done = RewardDone(self.config)
        self.robot_model_name = self.config.get('robot_model_name', 'turtlebot3_burger')
        self.robot_spawn_z = float(self.config.get('robot_spawn_z', 0.0))
        self._robot_sdf_xml = None
        mode = os.environ.get('KYOUKA1_ROBOT_SOURCE', 'auto').lower()
        if mode not in ('auto', 'tb3', 'bundled'):
            mode = 'auto'
        robot_sdf_candidates = []
        if mode in ('auto', 'tb3'):
            try:
                tb3_share = get_package_share_directory('turtlebot3_gazebo')
                robot_sdf_candidates.append(os.path.join(tb3_share, 'models', 'turtlebot3_burger', 'model.sdf'))
            except Exception:
                if mode == 'tb3':
                    raise RuntimeError('turtlebot3_gazebo not found; install it or set KYOUKA1_ROBOT_SOURCE=bundled')
        if mode in ('auto', 'bundled'):
            try:
                nav_share = get_package_share_directory('kyouka1_nav_rl')
                robot_sdf_candidates.append(os.path.join(nav_share, 'models', 'turtlebot3_burger', 'model.sdf'))
            except Exception:
                pass
        for robot_sdf in robot_sdf_candidates:
            try:
                with open(robot_sdf, 'r', encoding='utf-8') as f:
                    self._robot_sdf_xml = f.read()
                self.get_logger().info(f'Loaded robot SDF: {robot_sdf}')
                break
            except Exception:
                continue
        if self._robot_sdf_xml is None:
            self.get_logger().warn('Failed to load turtlebot3_burger model.sdf from all known locations')
            if mode == 'tb3':
                raise RuntimeError('turtlebot3_gazebo model.sdf not found; install it or set KYOUKA1_ROBOT_SOURCE=bundled')
        self.goal_confirm_steps = int(self.config.get('goal_confirm_steps', 1))

        scan_topic = self.config.get('scan_topic', '/scan')
        odom_topic = self.config.get('odom_topic', '/odom')

        qos_scan = QoSProfile(depth=1)
        qos_scan.reliability = ReliabilityPolicy.BEST_EFFORT
        qos_scan.durability = DurabilityPolicy.VOLATILE
        self.scan_sub = self.create_subscription(LaserScan, scan_topic, self._on_scan, qos_scan)
        self.odom_sub = self.create_subscription(Odometry, odom_topic, self._on_odom, qos_scan)

        qos_pub = QoSProfile(depth=1)
        qos_pub.reliability = ReliabilityPolicy.RELIABLE
        qos_pub.durability = DurabilityPolicy.TRANSIENT_LOCAL
        self.goal_pub = self.create_publisher(PoseStamped, '/kyouka1_env/goal_pose', qos_pub)
        self.min_scan_pub = self.create_publisher(Float32, '/kyouka1_env/min_scan', 10)
        self.event_pub = self.create_publisher(String, '/kyouka1_env/event', 10)
        self.cmd_vel_topic = self.config.get('cmd_vel_topic', '/cmd_vel')
        self.cmd_pub = self.create_publisher(Twist, self.cmd_vel_topic, 10)
        self.cmd_log_stride = int(self.config.get('cmd_log_stride', 50))
        self._cmd_pub_count = 0
        self.diag_cmd_vel = bool(self.config.get('diag_cmd_vel', False))
        self.diag_speed = float(self.config.get('diag_speed', 0.1))
        self.diag_duration = float(self.config.get('diag_duration', 1.0))
        self._diag_start_time = None
        self._diag_timer = None

        self.reset_srv = self.create_service(ResetEpisode, '/kyouka1_env/reset_episode', self._on_reset, callback_group=self.cb_group)
        self.obs_srv = self.create_service(GetObservation, '/kyouka1_env/get_observation', self._on_get_observation, callback_group=self.cb_group)
        self.status_srv = self.create_service(GetStatus, '/kyouka1_env/get_status', self._on_get_status, callback_group=self.cb_group)

        self.latest_scan = None
        self.latest_odom = None
        self.goal_xy = None
        self.goal_xy_odom = None
        self.step = 0
        self._did_initial_reset = False
        self._goal_reached_latched = False
        self._goal_reach_count = 0
        self.debug_stride = int(self.config.get('debug_stride', 20))
        self.collision_confirm_steps = int(self.config.get('collision_confirm_steps', 1))
        self.collision_ignore_steps = int(self.config.get('collision_ignore_steps', 0))
        self._collision_count = 0

        if self.diag_cmd_vel:
            self._diag_start_time = time.time()
            self._diag_timer = self.create_timer(0.1, self._on_diag_timer)
            self.get_logger().info(f'Diagnostic cmd_vel enabled: {self.cmd_vel_topic}')
        # Trigger initial reset once sensors are ready
        self._init_timer = self.create_timer(0.5, self._try_initial_reset)

    def _wait_for_data(self, timeout_sec: float = 2.0) -> bool:
        deadline = time.time() + timeout_sec
        while time.time() < deadline:
            if self.latest_scan is not None and self.latest_odom is not None:
                return True
            time.sleep(0.05)
        return False

    def _on_scan(self, msg):
        self.latest_scan = msg

    def _on_odom(self, msg):
        self.latest_odom = msg

    def _get_robot_pose_world(self):
        pose = self.model_registry.get_pose(self.robot_model_name)
        return pose

    def _compute_world_to_odom(self):
        robot_world = self._get_robot_pose_world()
        odom = self.latest_odom
        if robot_world is None or odom is None:
            return None
        yaw_world = quaternion_to_yaw(robot_world.orientation)
        yaw_odom = quaternion_to_yaw(odom.pose.pose.orientation)
        yaw_wo = wrap_to_pi(yaw_world - yaw_odom)
        xw = robot_world.position.x
        yw = robot_world.position.y
        xo = odom.pose.pose.position.x
        yo = odom.pose.pose.position.y
        cos_y = math.cos(yaw_wo)
        sin_y = math.sin(yaw_wo)
        x_wo = xw - cos_y * xo + sin_y * yo
        y_wo = yw - sin_y * xo - cos_y * yo
        return (x_wo, y_wo, yaw_wo)

    def _update_goal_odom(self):
        if self.goal_xy is None:
            return None
        tf = self._compute_world_to_odom()
        if tf is None:
            return None
        self.goal_xy_odom = self._world_to_odom_xy(self.goal_xy)
        return self.goal_xy_odom

    def _world_to_odom_xy(self, xy_world):
        tf = self._compute_world_to_odom()
        if tf is None:
            return xy_world
        x_wo, y_wo, yaw_wo = tf
        dx = xy_world[0] - x_wo
        dy = xy_world[1] - y_wo
        cos_y = math.cos(-yaw_wo)
        sin_y = math.sin(-yaw_wo)
        xo = cos_y * dx - sin_y * dy
        yo = sin_y * dx + cos_y * dy
        return (xo, yo)

    def _publish_goal(self):
        if self.goal_xy is None:
            return
        msg = PoseStamped()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = 'map'
        msg.pose.position.x = float(self.goal_xy[0])
        msg.pose.position.y = float(self.goal_xy[1])
        msg.pose.position.z = 0.0
        msg.pose.orientation.w = 1.0
        self.goal_pub.publish(msg)

    def _emit_event(self, text: str):
        msg = String()
        msg.data = text
        self.event_pub.publish(msg)

    def _publish_cmd(self, cmd: Twist, reason: str = ''):
        self.cmd_pub.publish(cmd)
        self._cmd_pub_count += 1
        if self.cmd_log_stride > 0 and (self._cmd_pub_count % self.cmd_log_stride == 0):
            self.get_logger().info(
                f'cmd_vel[{reason}]: v={cmd.linear.x:.2f} w={cmd.angular.z:.2f}'
            )

    def _on_diag_timer(self):
        if self._diag_start_time is None:
            return
        elapsed = time.time() - self._diag_start_time
        if elapsed < self.diag_duration:
            cmd = Twist()
            cmd.linear.x = self.diag_speed
            cmd.angular.z = 0.0
            self._publish_cmd(cmd, reason='diag')
        else:
            cmd = Twist()
            self._publish_cmd(cmd, reason='diag_stop')
            if self._diag_timer is not None:
                self._diag_timer.cancel()
            self._diag_timer = None
            self._diag_start_time = None

    def _stop_robot(self):
        cmd = Twist()
        cmd.linear.x = 0.0
        cmd.angular.z = 0.0
        self._publish_cmd(cmd, reason='stop')

    def _try_initial_reset(self):
        if self._did_initial_reset:
            return
        # Ensure robot exists first; scan/odom will only appear after spawn
        if not self._ensure_robot_spawned():
            return
        if self.latest_scan is None or self.latest_odom is None:
            return
        try:
            self.goal_xy, _ = self.episode_manager.reset_episode()
            self.step = 0
            self._publish_goal()
            self._emit_event('initial_reset')
            self._did_initial_reset = True
        except Exception as exc:
            self.get_logger().warn(f'Initial reset failed: {exc}')

    def _ensure_robot_spawned(self):
        if self.model_registry.has(self.robot_model_name):
            return True
        if not self._robot_sdf_xml:
            self.get_logger().warn('Robot SDF XML not loaded; cannot spawn robot')
            return False
        from .gazebo_api import pose_from_xy_yaw
        pose = pose_from_xy_yaw(0.0, 0.0, 0.0, z=self.robot_spawn_z)
        ok = self.gz.ensure_model(self.robot_model_name, self._robot_sdf_xml, pose)
        if ok:
            self.get_logger().info(f'Spawned robot: {self.robot_model_name}')
        else:
            self.get_logger().warn(f'Failed to spawn robot: {self.robot_model_name}')
        return ok

    def _on_reset(self, request, response):
        try:
            self._ensure_robot_spawned()
            self.goal_xy, _ = self.episode_manager.reset_episode()
            self.goal_xy_odom = None
            self.step = 0
            self._goal_reached_latched = False
            self._goal_reach_count = 0
            self._collision_count = 0
            self._publish_goal()
            self._emit_event('reset')
            self._wait_for_data(timeout_sec=2.0)
            response.ok = True
            response.message = 'reset done'
        except Exception as exc:
            response.ok = False
            response.message = str(exc)
        return response

    def _on_get_observation(self, request, response):
        scan = self.latest_scan
        odom = self.latest_odom
        if scan is None or odom is None:
            response.obs = []
            response.ok = False
            return response
        self._update_goal_odom()
        if self.goal_xy_odom is None:
            response.obs = []
            response.ok = False
            return response
        obs, metrics = self.state_extractor.process(scan, odom, self.goal_xy_odom)
        self.min_scan_pub.publish(Float32(data=float(metrics['min_scan'])))
        response.obs = obs.tolist()
        response.ok = True
        return response

    def _on_get_status(self, request, response):
        scan = self.latest_scan
        odom = self.latest_odom
        if scan is None or odom is None:
            response.is_success = False
            response.is_collision = False
            response.is_timeout = False
            response.dg = 0.0
            response.min_scan = 0.0
            response.step = int(self.step)
            return response
        self._update_goal_odom()
        if self.goal_xy_odom is None:
            response.is_success = False
            response.is_collision = False
            response.is_timeout = False
            response.dg = 0.0
            response.min_scan = 0.0
            response.step = int(self.step)
            return response

        _, metrics = self.state_extractor.process(scan, odom, self.goal_xy_odom)
        self.step += 1
        if metrics['dg'] <= self.reward_done.dgt:
            self._goal_reach_count += 1
            if self._goal_reach_count >= self.goal_confirm_steps:
                self._goal_reached_latched = True
        else:
            self._goal_reach_count = 0

        success, collision, timeout = self.reward_done.termination(metrics['dg'], metrics['min_scan'], self.step)
        # Collision debounce + ignore early steps to avoid immediate false positives
        raw_collision = (metrics['min_scan'] <= self.reward_done.dot) or (metrics['min_scan'] <= self.reward_done.wall_threshold)
        if self.step <= self.collision_ignore_steps:
            raw_collision = False
        if raw_collision:
            self._collision_count += 1
        else:
            self._collision_count = 0
        if self.collision_confirm_steps > 1:
            collision = self._collision_count >= self.collision_confirm_steps
        else:
            collision = raw_collision
        if self._goal_reached_latched:
            success = True
            collision = False
            timeout = False

        response.is_success = bool(success)
        response.is_collision = bool(collision)
        response.is_timeout = bool(timeout)
        response.dg = float(metrics['dg'])
        response.min_scan = float(metrics['min_scan'])
        response.step = int(self.step)

        if self.debug_stride > 0 and (self.step % self.debug_stride == 0):
            yaw_odom = quaternion_to_yaw(odom.pose.pose.orientation)
            dg_val = float(metrics['dg'])
            wgt_val = float(metrics['wgt'])
            self.get_logger().info(
                f'step={self.step} goal_odom=({self.goal_xy_odom[0]:.2f},{self.goal_xy_odom[1]:.2f}) '
                f'robot_odom=({odom.pose.pose.position.x:.2f},{odom.pose.pose.position.y:.2f}) '
                f'yaw={yaw_odom:.2f} dg={dg_val:.2f} wgt={wgt_val:.2f}'
            )

        if success:
            self._emit_event('success')
            self._stop_robot()
        elif collision:
            self._emit_event('collision')
            self._stop_robot()
        elif timeout:
            self._emit_event('timeout')
        return response


def main():
    rclpy.init()
    node = EnvNode()
    executor = MultiThreadedExecutor()
    executor.add_node(node)
    try:
        executor.spin()
    except KeyboardInterrupt:
        pass
    finally:
        executor.shutdown()
        try:
            node.gz.destroy()
        except Exception:
            pass
        node.destroy_node()
        if rclpy.ok():
            try:
                rclpy.shutdown()
            except Exception:
                pass


if __name__ == '__main__':
    main()
