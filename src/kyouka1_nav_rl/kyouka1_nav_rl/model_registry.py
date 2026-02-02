from typing import Dict, Set

from gazebo_msgs.msg import ModelStates


class ModelRegistry:
    def __init__(self, node):
        self._names: Set[str] = set()
        self._poses: Dict[str, object] = {}
        self._sub = node.create_subscription(ModelStates, '/model_states', self._on_states, 10)

    def _on_states(self, msg: ModelStates):
        self._names = set(msg.name)
        self._poses = {name: pose for name, pose in zip(msg.name, msg.pose)}

    def has(self, name: str) -> bool:
        return name in self._names

    def names(self) -> Set[str]:
        return set(self._names)

    def get_pose(self, name: str):
        return self._poses.get(name)
