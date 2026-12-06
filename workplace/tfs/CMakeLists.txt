cmake_minimum_required(VERSION 3.8)
project(tfs)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(turtlesim REQUIRED)

set(DEPS
  rclcpp
  tf2
  tf2_ros
  geometry_msgs
  turtlesim
)

# 三个 cpp 各自含 main，各编一个可执行
foreach(exe static_publisher publisher monitor)
  add_executable(${exe} src/${exe}.cpp)
  target_include_directories(${exe} PRIVATE include)
  ament_target_dependencies(${exe} ${DEPS})
  install(TARGETS ${exe} DESTINATION lib/${PROJECT_NAME})
endforeach()

install(DIRECTORY include/ DESTINATION include)
ament_export_include_directories(include)
ament_export_dependencies(${DEPS})

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()