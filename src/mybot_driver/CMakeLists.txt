cmake_minimum_required(VERSION 3.8)
project(mybot_driver)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
# find_package(ros2_pca9685 REQUIRED)

# add_library(mybot_driver SHARED
#   src/servo.cpp
# )

# target_include_directories(mybot_driver PUBLIC
#   $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
#   $<INSTALL_INTERFACE:include>
# )

# ament_target_dependencies(mybot_driver
#   ros2_pca9685
# )
# target_link_libraries(mybot_driver
#   ${ros2_pca9685_LIBRARIES}
# )
# add_executable(servo_test src/servo_test.cpp)

# ament_target_dependencies(servo_test
#   rclcpp
# )
# target_link_libraries(servo_test
#   mybot_driver
# )

# install(TARGETS
#   servo_test
#   DESTINATION lib/${PROJECT_NAME}
# )


# install(
#   TARGETS mybot_driver
#   DESTINATION lib
# )

install(
  DIRECTORY include/
  DESTINATION include
)

ament_export_include_directories(include)
ament_export_libraries(mybot_driver)
# ament_export_dependencies(ros2_pca9685)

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
ament_package()