cmake_minimum_required(VERSION 3.8)
project(target_mapper)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-O3 -Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(robot_msgs REQUIRED)
find_package(Eigen3 REQUIRED)

add_library(target_mapper_component SHARED
  src/mapper_component.cpp
)

target_include_directories(target_mapper_component PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(target_mapper_component
  rclcpp
  rclcpp_components
  std_msgs
  std_srvs
  geometry_msgs
  visualization_msgs
  tf2
  tf2_ros
  robot_msgs
)

target_link_libraries(target_mapper_component Eigen3::Eigen)

rclcpp_components_register_node(target_mapper_component
  PLUGIN "target_mapper::MapperComponent"
  EXECUTABLE mapper_node
)

install(TARGETS target_mapper_component
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(DIRECTORY include/
  DESTINATION include
)

install(DIRECTORY config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
