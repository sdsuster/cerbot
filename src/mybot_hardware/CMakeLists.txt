cmake_minimum_required(VERSION 3.8)
project(mybot_hardware)
add_compile_options(-Wno-unused-value -Wno-unused-parameter)
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(rclcpp REQUIRED)
find_package(pluginlib REQUIRED)
# find_package(mybot_driver REQUIRED)
find_package(ros2_pca9685 REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
add_library(
  mybot_hardware
  SHARED
  src/driving_hardware_interface.cpp
)
ament_target_dependencies(mybot_hardware
  hardware_interface
  rclcpp
  pluginlib
  rclcpp_lifecycle
  # mybot_driver
  ros2_pca9685
)
target_include_directories(mybot_hardware PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  # $<BUILD_INTERFACE:${mybot_driver_INCLUDE_DIRS}>
  $<BUILD_INTERFACE:${ros2_pca9685_INCLUDE_DIRS}>
  $<INSTALL_INTERFACE:include>
)

#export hardware plugin
pluginlib_export_plugin_description_file(hardware_interface driving_hardware_interface.xml)

#install
install(
  DIRECTORY include
  DESTINATION include
)
# install(
#   DIRECTORY description/launch description/ros2_control description/urdf
#   DESTINATION share/ros2_control_demo_example_11
# )
# install(
#   DIRECTORY bringup/launch bringup/config
#   DESTINATION share/ros2_control_demo_example_11
# )
install(TARGETS mybot_hardware
  EXPORT mybot_mybot_hardware
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# if(BUILD_TESTING)
#   find_package(ament_lint_auto REQUIRED)
#   # the following line skips the linter which checks for copyrights
#   # comment the line when a copyright and license is added to all source files
#   set(ament_cmake_copyright_FOUND TRUE)
#   # the following line skips cpplint (only works in a git repo)
#   # comment the line when this package is in a git repo and when
#   # a copyright and license is added to all source files
#   set(ament_cmake_cpplint_FOUND TRUE)
#   ament_lint_auto_find_test_dependencies()
# endif()

ament_export_include_directories(include)
ament_package()
