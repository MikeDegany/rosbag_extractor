// Developer: Mike Degany, mike.degany@gmail.com

#include <rclcpp/rclcpp.hpp>
#include "ros2bag_extractor/PC2BIN.hpp"

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("pc2bin");

  ros2bag_extractor::PC2BIN pc2bin(node);
  pc2bin.extract();
  
  rclcpp::shutdown();
  return 0;
}

