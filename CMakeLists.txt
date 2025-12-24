cmake_minimum_required(VERSION 3.8)
project(ros2bag_extractor)

# Developer: Mike Degany, mike.degany@gmail.com

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rosbag2_cpp REQUIRED)
find_package(rosbag2_storage REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(OpenCV REQUIRED)

# Check for fmt
find_package(fmt REQUIRED)

include_directories(
  include
  ${OpenCV_INCLUDE_DIRS}
)

# Utils library
add_library(${PROJECT_NAME}_utils
  src/Utils.cpp
)
target_link_libraries(${PROJECT_NAME}_utils
  fmt::fmt
)
ament_target_dependencies(${PROJECT_NAME}_utils
  rclcpp
)

# Executables

# img2jpg
add_executable(img2jpg
  src/img2jpg_node.cpp
  src/IMG2JPG.cpp
)
target_link_libraries(img2jpg
  ${PROJECT_NAME}_utils
  ${OpenCV_LIBS}
)
ament_target_dependencies(img2jpg
  rclcpp
  sensor_msgs
  rosbag2_cpp
  rosbag2_storage
  cv_bridge
)

# Comimg2jpg
add_executable(Comimg2jpg
  src/Comimg2jpg_node.cpp
  src/ComIMG2JPG.cpp
)
target_link_libraries(Comimg2jpg
  ${PROJECT_NAME}_utils
  ${OpenCV_LIBS}
)
ament_target_dependencies(Comimg2jpg
  rclcpp
  sensor_msgs
  rosbag2_cpp
  rosbag2_storage
  cv_bridge
)

# imu2txt
add_executable(imu2txt
  src/imu2txt_node.cpp
  src/IMU2TXT.cpp
)
target_link_libraries(imu2txt
  ${PROJECT_NAME}_utils
)
ament_target_dependencies(imu2txt
  rclcpp
  sensor_msgs
  rosbag2_cpp
  rosbag2_storage
  tf2
  tf2_ros
  tf2_geometry_msgs
)

# pc2bin
add_executable(pc2bin
  src/pc2bin_node.cpp
  src/PC2BIN.cpp
)
target_link_libraries(pc2bin
  ${PROJECT_NAME}_utils
)
ament_target_dependencies(pc2bin
  rclcpp
  sensor_msgs
  rosbag2_cpp
  rosbag2_storage
)

# Install
install(
  DIRECTORY include/
  DESTINATION include
)

install(
  TARGETS 
    ${PROJECT_NAME}_utils
    img2jpg
    Comimg2jpg
    imu2txt
    pc2bin
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

# Install scripts
install(
  PROGRAMS scripts/createDirectories.sh
  DESTINATION lib/${PROJECT_NAME}
)

# Install launch files
install(
  DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
