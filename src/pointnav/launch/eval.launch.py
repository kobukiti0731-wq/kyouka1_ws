from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction, ExecuteProcess, TimerAction, RegisterEventHandler
from launch.event_handlers import OnProcessExit
from launch.substitutions import LaunchConfiguration, TextSubstitution, PathJoinSubstitution


def _validate_args(context, *args, **kwargs):
    run_id = LaunchConfiguration('run_id').perform(context)
    seed = LaunchConfiguration('seed').perform(context)
    if not run_id:
        raise RuntimeError('run_id is required: use run_id:=<run_id>')
    if not seed:
        raise RuntimeError('seed is required: use seed:=<seed>')
    return []


def generate_launch_description():
    sim_cmd = [
        'bash', '-lc',
        'source /opt/ros/humble/setup.bash && '
        'if [ -f ~/turtlebot3_ws/install/setup.bash ]; then source ~/turtlebot3_ws/install/setup.bash; fi && '
        'source ~/kyouka1_ws/install/setup.bash && '
        'export TURTLEBOT3_MODEL=burger && '
        'ros2 launch kyouka1_nav_rl sim.launch.py gui:=true'
    ]
    sim_process = ExecuteProcess(cmd=sim_cmd, output='screen')

    init_cmd = [
        'bash', '-lc',
        [
            TextSubstitution(text='source /opt/ros/humble/setup.bash && '),
            TextSubstitution(text='if [ -f ~/turtlebot3_ws/install/setup.bash ]; then source ~/turtlebot3_ws/install/setup.bash; fi && '),
            TextSubstitution(text='source ~/kyouka1_ws/install/setup.bash && '),
            TextSubstitution(text='python3 -u /home/user/kyouka1_ws/tools/init_env.py --timeout 10 --retries 10'),
        ],
    ]

    eval_cmd = [
        'bash', '-lc',
        [
            TextSubstitution(text='source /opt/ros/humble/setup.bash && '),
            TextSubstitution(text='source ~/kyouka1_ws/install/setup.bash && '),
            TextSubstitution(text='source ~/kyouka1_ws/.venv/bin/activate && '),
            TextSubstitution(text='python3 -u /home/user/kyouka1_ws/src/rl/eval.py '),
            TextSubstitution(text='--config /home/user/kyouka1_ws/src/rl/configs/ppo.yaml '),
            TextSubstitution(text='--run_id '), LaunchConfiguration('run_id'),
            TextSubstitution(text=' --seed '), LaunchConfiguration('seed'),
        ],
    ]
    tb_cmd = [
        'bash', '-lc',
        [
            TextSubstitution(text='source ~/kyouka1_ws/.venv/bin/activate && '),
            TextSubstitution(text='tensorboard --logdir /home/user/kyouka1_ws/outputs/runs/'),
            LaunchConfiguration('run_id'),
            TextSubstitution(text='/tensorboard --host 0.0.0.0'),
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
