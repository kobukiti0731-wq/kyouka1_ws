import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, SetEnvironmentVariable
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, EnvironmentVariable, TextSubstitution
from launch_ros.actions import Node


def _resolve_robot_model(pkg_share: str):
    mode = os.environ.get('KYOUKA1_ROBOT_SOURCE', 'auto').lower()
    if mode not in ('auto', 'tb3', 'bundled'):
        mode = 'auto'
    bundled_models_dir = os.path.join(pkg_share, 'models')
    bundled_robot_sdf = os.path.join(bundled_models_dir, 'turtlebot3_burger', 'model.sdf')

    if mode in ('auto', 'tb3'):
        try:
            tb3_share = get_package_share_directory('turtlebot3_gazebo')
            tb3_models_dir = os.path.join(tb3_share, 'models')
            tb3_robot_sdf = os.path.join(tb3_models_dir, 'turtlebot3_burger', 'model.sdf')
            if os.path.exists(tb3_robot_sdf):
                return tb3_robot_sdf, tb3_models_dir
        except Exception:
            if mode == 'tb3':
                raise RuntimeError('turtlebot3_gazebo not found; install it or set KYOUKA1_ROBOT_SOURCE=bundled')

    if mode == 'tb3':
        raise RuntimeError('turtlebot3_gazebo model.sdf not found; install it or set KYOUKA1_ROBOT_SOURCE=bundled')

    return bundled_robot_sdf, bundled_models_dir


def _resolve_ros_lib_path() -> str:
    ros_distro = os.environ.get('ROS_DISTRO', 'foxy')
    return os.path.join('/opt/ros', ros_distro, 'lib')


def generate_launch_description():
    pkg_share = get_package_share_directory('kyouka1_nav_rl')
    world_path = os.path.join(pkg_share, 'worlds', 'arena_10x10.world')
    robot_sdf, robot_models_dir = _resolve_robot_model(pkg_share)
    env_config = os.path.join(pkg_share, 'config', 'env.yaml')
    pkg_models_dir = os.path.join(pkg_share, 'models')
    ros_lib_path = _resolve_ros_lib_path()

    gui_arg = DeclareLaunchArgument('gui', default_value='true')
    world_arg = DeclareLaunchArgument('world', default_value=world_path)
    env_config_arg = DeclareLaunchArgument('env_config', default_value=env_config)

    gazebo_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(get_package_share_directory('gazebo_ros'), 'launch', 'gazebo.launch.py')
        ),
        launch_arguments={
            'world': LaunchConfiguration('world'),
            'gui': LaunchConfiguration('gui'),
        }.items(),
    )

    spawn_robot = Node(
        package='gazebo_ros',
        executable='spawn_entity.py',
        arguments=['-entity', 'turtlebot3_burger', '-file', robot_sdf, '-x', '0', '-y', '0', '-z', '0.0'],
        output='screen',
    )

    env_node = Node(
        package='kyouka1_nav_rl',
        executable='env_node',
        parameters=[{'config': LaunchConfiguration('env_config')}],
        output='screen',
    )

    set_tb3_model = SetEnvironmentVariable('TURTLEBOT3_MODEL', 'burger')
    set_gazebo_model_path = SetEnvironmentVariable(
        'GAZEBO_MODEL_PATH',
        [
            EnvironmentVariable('GAZEBO_MODEL_PATH', default_value=''),
            TextSubstitution(text=':'),
            TextSubstitution(text=pkg_models_dir),
            TextSubstitution(text=':'),
            TextSubstitution(text=robot_models_dir),
        ],
    )
    set_gazebo_plugin_path = SetEnvironmentVariable(
        'GAZEBO_PLUGIN_PATH',
        [
            EnvironmentVariable('GAZEBO_PLUGIN_PATH', default_value=''),
            TextSubstitution(text=':'),
            TextSubstitution(text=ros_lib_path),
        ],
    )

    return LaunchDescription([
        gui_arg,
        world_arg,
        env_config_arg,
        set_tb3_model,
        set_gazebo_model_path,
        set_gazebo_plugin_path,
        gazebo_launch,
        spawn_robot,
        env_node,
    ])
