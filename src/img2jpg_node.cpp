// Developer: Mike Degany, mike.degany@gmail.com

#include <rclcpp/rclcpp.hpp>
#include "ros2bag_extractor/IMG2JPG.hpp"

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("img2jpg");

  ros2bag_extractor::IMG2JPG img2jpg(node);
  img2jpg.extract();
  
  rclcpp::shutdown();
  return 0;
}

