from setuptools import setup

package_name = 'kyouka1_nav_rl'

setup(
    name=package_name,
    version='0.0.1',
    packages=[package_name],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='user',
    maintainer_email='user@example.com',
    description='RL navigation environment for TurtleBot3 Burger in Gazebo Classic',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'env_node = kyouka1_nav_rl.env_node:main',
        ],
    },
)
