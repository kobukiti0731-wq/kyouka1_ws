# RL Training (PPO)

## Setup
```
cd /path/to/kyouka1_ws
./tools/setup_venv.sh
```

## Run Gazebo + Env
```
./tools/run_sim.sh
```

## Train
```
./tools/run_train.sh
```

## Evaluate
```
source /path/to/kyouka1_ws/.venv/bin/activate
python3 /path/to/kyouka1_ws/src/rl/eval.py --config /path/to/kyouka1_ws/src/rl/configs/ppo.yaml --model /path/to/kyouka1_ws/src/rl/models/ppo_final.zip --episodes 20
```

## TensorBoard
```
source /path/to/kyouka1_ws/.venv/bin/activate
tensorboard --logdir /path/to/kyouka1_ws/outputs/runs
```
