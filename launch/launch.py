import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    ld = LaunchDescription()
    ld.add_action(Node(
        package='ros2_cv',
        name='ros2_cv',
        executable='ros2_cv',
        namespace='ros2cv',
        output='screen',
        parameters=[
                    {'my_parameter': 'toto'},
                    #{'maxJoint': 0.1}
                   ]
    ))
    return ld
