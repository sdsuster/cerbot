cmake_minimum_required(VERSION 3.8)
project(mybot_autonomy)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()



# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)
find_package(rclcpp REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)
find_package(moveit_servo REQUIRED)
find_package(control_msgs REQUIRED)
find_package(control_toolbox REQUIRED)
find_package(moveit_msgs REQUIRED)
find_package(shared_interfaces REQUIRED)

add_library(mybot_autonomy 
  src/behaviour/idle.cpp 
  src/behaviour/manager.cpp
  src/behaviour/arm_tracking.cpp
  src/controller/camera.cpp
)
add_executable(autonomy_node 
  src/autonomy_node.cpp
)

ament_target_dependencies(mybot_autonomy 
  rclcpp 
  moveit_ros_planning_interface 
  moveit_servo
  shared_interfaces 
  control_toolbox
  control_msgs
  moveit_msgs)
ament_target_dependencies(autonomy_node 
  rclcpp 
  moveit_ros_planning_interface 
  moveit_servo
  shared_interfaces)

target_link_libraries(autonomy_node mybot_autonomy)


target_include_directories(mybot_autonomy PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

install(
  DIRECTORY include/
  DESTINATION include
)

install(
  DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

install(
  TARGETS mybot_autonomy
  EXPORT export_${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)


install(TARGETS
  autonomy_node
  DESTINATION lib/${PROJECT_NAME}
)
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
