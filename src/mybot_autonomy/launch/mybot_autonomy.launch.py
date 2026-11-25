
from launch import LaunchDescription
from launch_ros.actions import Node
import os
from ament_index_python.packages import get_package_share_directory

from moveit_configs_utils import MoveItConfigsBuilder


def generate_launch_description():

    # Load the existing MoveIt configuration
    moveit_config = (
        MoveItConfigsBuilder(
            "mybot",
            package_name="mybot_moveit_config"
        )
        .to_moveit_configs()
    )

    # # Start MoveIt motion planning node
    # move_group_node = Node(
    #     package="moveit_ros_move_group",
    #     executable="move_group",
    #     name="move_group",
    #     output="screen",
    #     parameters=[
    #         moveit_config.to_dict()
    #     ]
    # )

    servo_config_yaml = os.path.join(
        get_package_share_directory("mybot_moveit_config"),
        "config",
        "servo.yaml"
    )
    # Start your autonomy application
    autonomy_node = Node(
        package="mybot_autonomy",
        executable="autonomy_node",
        output="screen",
        parameters=[
            moveit_config.to_dict(),
            servo_config_yaml,
        ]
    )

    return LaunchDescription([
        # move_group_node,
        autonomy_node
    ])
