// Developer: Mike Degany, mike.degany@gmail.com

#include <rclcpp/rclcpp.hpp>
#include "ros2bag_extractor/IMU2TXT.hpp"

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("imu2txt");

  ros2bag_extractor::IMU2TXT imu2txt(node);
  imu2txt.extract();
  
  rclcpp::shutdown();
  return 0;
}

