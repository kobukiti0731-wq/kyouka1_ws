from setuptools import setup

package_name = 'pointnav'

setup(
    name=package_name,
    version='0.0.1',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        ('share/' + package_name + '/launch', ['launch/train.launch.py', 'launch/eval.launch.py']),
        ('share/' + package_name + '/configs', ['configs/default.yaml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='user',
    maintainer_email='user@example.com',
    description='PointNav PPO training/eval entrypoints',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'pointnav_train = pointnav.train:main',
            'pointnav_eval = pointnav.eval:main',
        ],
    },
)
