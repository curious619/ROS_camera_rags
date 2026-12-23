cmake_minimum_required(VERSION 3.8)
project(rag_perception)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-O3 -Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(realsense2_camera_msgs REQUIRED)
find_package(robot_msgs REQUIRED)
find_package(OpenCV REQUIRED)
find_package(OpenVINO REQUIRED)

add_library(rag_perception_component SHARED
  src/yolo_component.cpp
)

target_include_directories(rag_perception_component PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(rag_perception_component
  rclcpp
  rclcpp_components
  ament_index_cpp
  std_msgs
  sensor_msgs
  realsense2_camera_msgs
  robot_msgs
)

target_link_libraries(rag_perception_component
  ${OpenCV_LIBRARIES}
  openvino::runtime
)

rclcpp_components_register_node(rag_perception_component
  PLUGIN "rag_perception::YoloComponent"
  EXECUTABLE yolo_node
)

install(TARGETS rag_perception_component
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(DIRECTORY include/
  DESTINATION include
)

install(DIRECTORY config models
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
