cmake_minimum_required(VERSION 3.8)
project(learning_pkg_c)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(my_interfaces REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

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

add_executable(node_01_helloworld src/node_01_helloworld.cpp)
ament_target_dependencies(node_01_helloworld rclcpp)

add_executable(num_pub src/num_pub.cpp)
ament_target_dependencies(num_pub rclcpp my_interfaces)

add_executable(num_sub src/num_sub.cpp)
ament_target_dependencies(num_sub rclcpp my_interfaces)

add_executable(count_server src/count_server.cpp)
ament_target_dependencies(count_server rclcpp rclcpp_action my_interfaces)

add_executable(count_client src/count_client.cpp)
ament_target_dependencies(count_client rclcpp rclcpp_action my_interfaces)

install(TARGETS
  node_01_helloworld
  num_pub
  num_sub
  count_server
  count_client
  DESTINATION lib/${PROJECT_NAME}
)
ament_package()
