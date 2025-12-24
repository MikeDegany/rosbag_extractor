// Developer: Mike Degany, mike.degany@gmail.com

#include <rclcpp/rclcpp.hpp>
#include "ros2bag_extractor/ComIMG2JPG.hpp"

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("Comimg2jpg");

  ros2bag_extractor::ComIMG2JPG img2jpg(node);
  img2jpg.extract();
  
  rclcpp::shutdown();
  return 0;
}

