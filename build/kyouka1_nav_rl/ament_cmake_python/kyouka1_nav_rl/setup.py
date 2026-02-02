from setuptools import find_packages
from setuptools import setup

setup(
    name='kyouka1_nav_rl',
    version='0.0.1',
    packages=find_packages(
        include=('kyouka1_nav_rl', 'kyouka1_nav_rl.*')),
)
