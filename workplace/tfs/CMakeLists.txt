cmake_minimum_required(VERSION 3.8)
project(tfs)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()

# —— IntelliSense 的命根子：生成 compile_commands.json ——
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)

set(DEPS
  rclcpp
  tf2
  tf2_ros
  tf2_geometry_msgs
  geometry_msgs
)

# ============ 实现库 ============
add_library(tfs_core SHARED
  src/static_publisher.cpp
)

target_include_directories(tfs_core PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(tfs_core ${DEPS})

# ============ 可执行文件 ============
add_executable(static_publisher src/static_publisher_main.cpp)
target_link_libraries(static_publisher tfs_core)
install(TARGETS static_publisher DESTINATION lib/${PROJECT_NAME})

# ============ 安装与导出 ============
install(DIRECTORY include/ DESTINATION include)
ament_export_include_directories(include)
ament_export_dependencies(${DEPS})

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()