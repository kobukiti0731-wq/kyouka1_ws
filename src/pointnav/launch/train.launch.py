from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction, ExecuteProcess
from launch.substitutions import LaunchConfiguration
from launch_ros.substitutions import FindPackageShare
from launch.substitutions import PathJoinSubstitution


def _validate_args(context, *args, **kwargs):
    run_id = LaunchConfiguration('run_id').perform(context)
    seed = LaunchConfiguration('seed').perform(context)
    if not run_id:
        raise RuntimeError('run_id is required: use run_id:=<run_id>')
    if not seed:
        raise RuntimeError('seed is required: use seed:=<seed>')
    return []


def generate_launch_description():
    config_path = PathJoinSubstitution([
        FindPackageShare('pointnav'), 'configs', 'default.yaml'
    ])

    cmd = [
        'python3', '-u', '-m', 'pointnav.train',
        '--config', config_path,
        '--run_id', LaunchConfiguration('run_id'),
        '--seed', LaunchConfiguration('seed'),
    ]

    return LaunchDescription([
        DeclareLaunchArgument('run_id', default_value=''),
        DeclareLaunchArgument('seed', default_value=''),
        OpaqueFunction(function=_validate_args),
        ExecuteProcess(cmd=cmd, output='screen', additional_env={'PYTHONUNBUFFERED': '1'}),
    ])
