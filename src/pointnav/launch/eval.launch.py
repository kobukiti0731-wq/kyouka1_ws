import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction, ExecuteProcess, TimerAction, RegisterEventHandler
from launch.event_handlers import OnProcessExit
from launch.substitutions import LaunchConfiguration, TextSubstitution


def _validate_args(context, *args, **kwargs):
    run_id = LaunchConfiguration('run_id').perform(context)
    seed = LaunchConfiguration('seed').perform(context)
    if not run_id:
        raise RuntimeError('run_id is required: use run_id:=<run_id>')
    if not seed:
        raise RuntimeError('seed is required: use seed:=<seed>')
    return []


def _discover_workspace_root() -> str:
    env_ws = os.environ.get('KYOUKA1_WS')
    if env_ws and os.path.isfile(os.path.join(env_ws, 'src', 'rl', 'eval.py')):
        return os.path.abspath(env_ws)

    cur = os.path.abspath(get_package_share_directory('pointnav'))
    while True:
        if os.path.isfile(os.path.join(cur, 'src', 'rl', 'eval.py')):
            return cur
        parent = os.path.dirname(cur)
        if parent == cur:
            break
        cur = parent

    return os.path.expanduser('~/kyouka1_ws')


def _bash_setup_snippet(workspace_root: str) -> str:
    ws = workspace_root.replace('"', '\\"')
    return (
        f'KYOUKA1_WS="${{KYOUKA1_WS:-{ws}}}" && '
        'ROS_DISTRO="${ROS_DISTRO:-foxy}" && '
        'KYOUKA1_SOURCE_TB3_WS="${KYOUKA1_SOURCE_TB3_WS:-0}" && '
        'set +u && '
        'source "/opt/ros/${ROS_DISTRO}/setup.bash" && '
        'if [ "${KYOUKA1_SOURCE_TB3_WS}" = "1" ] && [ -f "${HOME}/turtlebot3_ws/install/setup.bash" ]; then source "${HOME}/turtlebot3_ws/install/setup.bash"; fi && '
        'if [ -f "${KYOUKA1_WS}/install/setup.bash" ]; then source "${KYOUKA1_WS}/install/setup.bash"; fi && '
    )


def generate_launch_description():
    workspace_root = _discover_workspace_root()
    bash_setup = _bash_setup_snippet(workspace_root)
    ws = workspace_root.replace('"', '\\"')

    sim_cmd = [
        'bash', '-lc',
        bash_setup +
        'export TURTLEBOT3_MODEL="${TURTLEBOT3_MODEL:-burger}" && '
        'ros2 launch kyouka1_nav_rl sim.launch.py gui:=true'
    ]
    sim_process = ExecuteProcess(cmd=sim_cmd, output='screen')

    init_cmd = [
        'bash', '-lc',
        [
            TextSubstitution(text=bash_setup),
            TextSubstitution(text='python3 -u "${KYOUKA1_WS}/tools/init_env.py" --timeout 10 --retries 10'),
        ],
    ]

    eval_cmd = [
        'bash', '-lc',
        [
            TextSubstitution(text=bash_setup),
            TextSubstitution(text='source "${KYOUKA1_WS}/.venv/bin/activate" && '),
            TextSubstitution(text='python3 -u "${KYOUKA1_WS}/src/rl/eval.py" '),
            TextSubstitution(text='--config "${KYOUKA1_WS}/src/rl/configs/ppo.yaml" '),
            TextSubstitution(text='--run_id '), LaunchConfiguration('run_id'),
            TextSubstitution(text=' --seed '), LaunchConfiguration('seed'),
        ],
    ]
    tb_cmd = [
        'bash', '-lc',
        [
            TextSubstitution(text=f'KYOUKA1_WS="${{KYOUKA1_WS:-{ws}}}" && '),
            TextSubstitution(text='source "${KYOUKA1_WS}/.venv/bin/activate" && '),
            TextSubstitution(text='tensorboard --logdir "${KYOUKA1_WS}/outputs/runs/'),
            LaunchConfiguration('run_id'),
            TextSubstitution(text='/tensorboard" --host 0.0.0.0'),
        ],
    ]

    init_process = ExecuteProcess(cmd=init_cmd, output='screen')
    eval_process = ExecuteProcess(cmd=eval_cmd, output='screen', additional_env={'PYTHONUNBUFFERED': '1'})
    tb_process = ExecuteProcess(cmd=tb_cmd, output='screen')

    delayed_init = TimerAction(period=5.0, actions=[init_process])
    start_eval_on_init = RegisterEventHandler(
        OnProcessExit(
            target_action=init_process,
            on_exit=[eval_process, tb_process],
        )
    )

    return LaunchDescription([
        DeclareLaunchArgument('run_id', default_value=''),
        DeclareLaunchArgument('seed', default_value=''),
        OpaqueFunction(function=_validate_args),
        sim_process,
        delayed_init,
        start_eval_on_init,
    ])
