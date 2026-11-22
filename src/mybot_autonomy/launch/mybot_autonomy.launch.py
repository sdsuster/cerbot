
from launch import LaunchDescription
from launch_ros.actions import Node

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

    # Start your autonomy application
    autonomy_node = Node(
        package="mybot_autonomy",
        executable="autonomy_node",
        name="autonomy_node",
        output="screen",
        parameters=[
            moveit_config.to_dict()
        ]
    )

    return LaunchDescription([
        # move_group_node,
        autonomy_node
    ])
