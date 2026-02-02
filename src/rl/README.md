# RL Training (PPO)

## Setup
```
cd ~/kyouka1_ws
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
source ~/kyouka1_ws/.venv/bin/activate
python3 ~/kyouka1_ws/src/rl/eval.py --config ~/kyouka1_ws/src/rl/configs/ppo.yaml --model ~/kyouka1_ws/src/rl/models/ppo_final.zip --episodes 20
```

## TensorBoard
```
source ~/kyouka1_ws/.venv/bin/activate
tensorboard --logdir ~/kyouka1_ws/src/rl/logs
```
