# Copyright 2021 Stogl Robotics Consulting UG (haftungsbeschränkt)
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
import platform

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition, UnlessCondition
from launch.substitutions import Command, LaunchConfiguration, PathSubstitution

from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
# Automatically detect hardware platform
architecture = platform.machine()

use_mock_hardware = "false" if architecture == "aarch64" else "true"

def generate_launch_description():
    return LaunchDescription(
        [
            DeclareLaunchArgument(
                "description_package",
                default_value="mybot_description",
                description=(
                    "Description package with robot URDF/xacro files. Usually the argument "
                    "is not set, it enables use of a custom description."
                ),
            ),
            DeclareLaunchArgument(
                "remap_odometry_tf",
                default_value="false",
                description="Remap odometry TF from the steering controller to the TF tree.",
            ),
            DeclareLaunchArgument(
                "description_file",
                default_value="mybot.urdf.xacro",
                description="URDF/XACRO description file with the robot.",
            ),
            DeclareLaunchArgument(
                "gui",
                default_value="true",
                description=(
                    "Start Rviz2 and Joint State Publisher gui automatically "
                    "with this launch file."
                ),
            ),
            DeclareLaunchArgument(
                "prefix",
                default_value='""',
                description=(
                    "Prefix of the joint names, useful for "
                    "multi-robot setup. If changed than also joint names in the controllers' configuration "
                    "have to be updated."
                ),
            ),
            
            # Control node
            Node(
                package="controller_manager",
                executable="ros2_control_node",
                parameters=[
                    PathSubstitution(FindPackageShare("mybot_description"))
                    / "config"
                    / "mybot_controllers.yaml"
                ],
                remappings=[
                    ("~/robot_description", "/robot_description"),
                ],
                output="both",
            ),
            # Node(
            #     package="joint_state_publisher_gui",
            #     executable="joint_state_publisher_gui",
            #     condition=IfCondition(LaunchConfiguration("gui")),
            # ),
            Node(
                package="robot_state_publisher",
                executable="robot_state_publisher",
                output="both",
                parameters=[
                    {
                        "robot_description": Command(
                            [
                                "xacro",
                                " ",
                                PathSubstitution(FindPackageShare("mybot_description"))
                                / "urdf"
                                / LaunchConfiguration("description_file"),
                                " ",
                                "prefix:=",
                                LaunchConfiguration("prefix"),
                                " ",
                                "use_mock_hardware:=",
                                use_mock_hardware,
                            ]
                        )
                    }
                ],
            ),
            # Node(
            #     package="joint_state_publisher",
            #     executable="joint_state_publisher",
            #     name="joint_state_publisher",
            #     output="both",
            # ),
            Node(
                package="rviz2",
                executable="rviz2",
                name="rviz2",
                # output="log",
                arguments=[
                    "-d",
                    PathSubstitution(FindPackageShare(LaunchConfiguration("description_package")))
                    / "rviz"
                    / "urdf.rviz",
                ],
                condition=IfCondition(LaunchConfiguration("gui")),
            ),
            Node(
                package="controller_manager",
                executable="spawner",
                name="controller_spawner_remap",
                arguments=[
                    "joint_state_broadcaster",
                    "ackermann_steering_controller",
                    "camera_arm_controller",
                    "--param-file",
                    PathSubstitution(FindPackageShare("mybot_description"))
                    / "config"
                    / "mybot_controllers.yaml",
                    "--controller-ros-args",
                    "--ros-args --remap /ackermann_steering_controller/tf_odometry:=/tf",
                ],
                condition=IfCondition(LaunchConfiguration("remap_odometry_tf")),
            ),
            Node(
                package="controller_manager",
                executable="spawner",
                name="controller_spawner",
                arguments=[
                    "joint_state_broadcaster",
                    "ackermann_steering_controller",
                    "camera_arm_controller",
                    "--param-file",
                    PathSubstitution(FindPackageShare("mybot_description"))
                    / "config"
                    / "mybot_controllers.yaml",
                ],
                condition=UnlessCondition(LaunchConfiguration("remap_odometry_tf")),
            ),
        ]
    )