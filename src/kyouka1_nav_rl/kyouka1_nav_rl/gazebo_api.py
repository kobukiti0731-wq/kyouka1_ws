import math
import time
from typing import Optional

import rclpy
from geometry_msgs.msg import Pose, Twist
from gazebo_msgs.msg import ModelState, EntityState
from gazebo_msgs.srv import SpawnEntity, DeleteEntity, SetModelState, SetEntityState, SpawnModel, DeleteModel
from std_srvs.srv import Empty


class GazeboApi:
    def __init__(self, node):
        self.node = node
        self.client_node = rclpy.create_node('kyouka1_gazebo_client')
        self.service_wait_timeout = 5.0
        self.service_wait_retries = 5
        self.spawn_entity_cli = self.client_node.create_client(SpawnEntity, '/spawn_entity')
        self.spawn_entity_gz_cli = self.client_node.create_client(SpawnEntity, '/gazebo/spawn_entity')
        self.delete_entity_cli = self.client_node.create_client(DeleteEntity, '/delete_entity')
        self.delete_entity_gz_cli = self.client_node.create_client(DeleteEntity, '/gazebo/delete_entity')
        self.set_entity_cli = self.client_node.create_client(SetEntityState, '/set_entity_state')
        self.set_model_cli = self.client_node.create_client(SetModelState, '/gazebo/set_model_state')
        self.pause_cli = self.client_node.create_client(Empty, '/pause_physics')
        self.pause_gz_cli = self.client_node.create_client(Empty, '/gazebo/pause_physics')
        self.unpause_cli = self.client_node.create_client(Empty, '/unpause_physics')
        self.unpause_gz_cli = self.client_node.create_client(Empty, '/gazebo/unpause_physics')

    def _wait(self, client, name: str, timeout_sec: float = None) -> bool:
        timeout_sec = self.service_wait_timeout if timeout_sec is None else timeout_sec
        if client.service_is_ready():
            return True
        for _ in range(self.service_wait_retries):
            if client.wait_for_service(timeout_sec=timeout_sec):
                return True
            time.sleep(0.2)
        self.node.get_logger().error(f'Service {name} not available')
        return False

    def _call(self, client, req, name: str, timeout_sec: float = 5.0):
        if not self._wait(client, name, timeout_sec=timeout_sec):
            return None
        future = client.call_async(req)
        rclpy.spin_until_future_complete(self.client_node, future, timeout_sec=timeout_sec)
        if future.result() is None:
            self.node.get_logger().error(f'Service {name} call failed')
            return None
        return future.result()

    def destroy(self):
        try:
            self.client_node.destroy_node()
        except Exception:
            pass


    def _call_any(self, options, req, timeout_sec: float = 5.0):
        for client, name in options:
            resp = self._call(client, req, name, timeout_sec=timeout_sec)
            if resp is not None:
                return resp
        return None
    def pause_physics(self) -> bool:
        req = Empty.Request()
        return self._call_any(
            [(self.pause_cli, '/pause_physics'), (self.pause_gz_cli, '/gazebo/pause_physics')],
            req,
            timeout_sec=5.0,
        ) is not None

    def unpause_physics(self) -> bool:
        req = Empty.Request()
        return self._call_any(
            [(self.unpause_cli, '/unpause_physics'), (self.unpause_gz_cli, '/gazebo/unpause_physics')],
            req,
            timeout_sec=5.0,
        ) is not None

    def spawn_entity(self, name: str, xml: str, pose: Pose) -> bool:
        req = SpawnEntity.Request()
        req.name = name
        req.xml = xml
        req.robot_namespace = ''
        req.initial_pose = pose
        req.reference_frame = 'world'
        resp = self._call_any(
            [(self.spawn_entity_cli, '/spawn_entity'), (self.spawn_entity_gz_cli, '/gazebo/spawn_entity')],
            req,
            timeout_sec=5.0,
        )
        if resp is None:
            return False
        if hasattr(resp, 'success') and not resp.success:
            self.node.get_logger().warn(f'SpawnEntity failed for {name}: {resp.status_message}')
            return False
        return True

    def spawn_model(self, name: str, xml: str, pose: Pose) -> bool:
        return False

    def delete_entity(self, name: str) -> bool:
        req = DeleteEntity.Request()
        req.name = name
        resp = self._call_any(
            [(self.delete_entity_cli, '/delete_entity'), (self.delete_entity_gz_cli, '/gazebo/delete_entity')],
            req,
            timeout_sec=5.0,
        )
        if resp is None:
            return False
        return True

    def delete_model(self, name: str) -> bool:
        return False

    def set_model_state(self, name: str, pose: Pose, twist: Optional[Twist] = None) -> bool:
        # Prefer /set_entity_state if available
        req_entity = SetEntityState.Request()
        est = EntityState()
        est.name = name
        est.pose = pose
        est.reference_frame = 'world'
        if twist is not None:
            est.twist = twist
        req_entity.state = est
        resp_entity = self._call_any([(self.set_entity_cli, '/set_entity_state')], req_entity, timeout_sec=10.0)
        if resp_entity is not None:
            if hasattr(resp_entity, 'success') and not resp_entity.success:
                msg = getattr(resp_entity, 'status_message', '')
                self.node.get_logger().warn(f'SetEntityState failed for {name}: {msg}')
            else:
                return True

        req_model = SetModelState.Request()
        model_state = ModelState()
        model_state.model_name = name
        model_state.pose = pose
        if twist is not None:
            model_state.twist = twist
        model_state.reference_frame = 'world'
        req_model.model_state = model_state
        resp_model = self._call_any([(self.set_model_cli, '/gazebo/set_model_state')], req_model, timeout_sec=10.0)
        if resp_model is not None:
            if hasattr(resp_model, 'success') and not resp_model.success:
                msg = getattr(resp_model, 'status_message', '')
                self.node.get_logger().warn(f'SetModelState failed for {name}: {msg}')
            else:
                return True

        return False

    def ensure_model(self, name: str, xml: str, pose: Pose, twist: Optional[Twist] = None) -> bool:
        if self.set_model_state(name, pose, twist=twist):
            return True

        if self.spawn_entity(name, xml, pose):
            return True
        self.delete_entity(name)

        if self.spawn_entity(name, xml, pose):
            return True
        return False


def pose_from_xy_yaw(x: float, y: float, yaw: float, z: float = 0.0) -> Pose:
    pose = Pose()
    pose.position.x = float(x)
    pose.position.y = float(y)
    pose.position.z = float(z)
    half = yaw * 0.5
    pose.orientation.z = math.sin(half)
    pose.orientation.w = math.cos(half)
    return pose
