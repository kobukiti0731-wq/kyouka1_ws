import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, SetEnvironmentVariable
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, EnvironmentVariable, TextSubstitution
from launch_ros.actions import Node


def generate_launch_description():
    pkg_share = get_package_share_directory('kyouka1_nav_rl')
    world_path = os.path.join(pkg_share, 'worlds', 'arena_10x10.world')
    tb3_share = get_package_share_directory('turtlebot3_gazebo')
    tb3_models_dir = os.path.join(tb3_share, 'models')
    robot_sdf = os.path.join(tb3_models_dir, 'turtlebot3_burger', 'model.sdf')
    env_config = os.path.join(pkg_share, 'config', 'env.yaml')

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
            TextSubstitution(text=tb3_models_dir),
        ],
    )
    set_gazebo_plugin_path = SetEnvironmentVariable(
        'GAZEBO_PLUGIN_PATH',
        [
            EnvironmentVariable('GAZEBO_PLUGIN_PATH', default_value=''),
            TextSubstitution(text=':'),
            TextSubstitution(text='/opt/ros/humble/lib'),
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
