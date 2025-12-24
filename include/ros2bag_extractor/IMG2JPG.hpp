// Developer: Mike Degany, mike.degany@gmail.com

#pragma once

#include "ros2bag_extractor/Utils.hpp"

// ROS 2
#include <rclcpp/rclcpp.hpp>
#include <rcutils/time.h>

// Bag reading
#include <rosbag2_cpp/reader.hpp>
#include <rosbag2_storage/storage_options.hpp>

// Image messages
#include <sensor_msgs/msg/image.hpp>

// OpenCV & cv_bridge
#include <opencv2/imgcodecs.hpp>
#include <cv_bridge/cv_bridge.h>

// STD
#include <string>

namespace ros2bag_extractor
{

/*!
*  Main class for the image bag extractor.
*/
class IMG2JPG
{

public:
    /*!
     * Constructor.
     * @param node The ROS 2 node.
     */
    IMG2JPG(rclcpp::Node::SharedPtr node);

    /*!
     * Destructor;
     */
    virtual ~IMG2JPG();

    /*!
     * Extract all data.
     */
    void extract();

private:
    /*!
     * Reads and verifies the ROS parameters.
     * @return true if succesful.
     */
    bool readParameters_();

    /*!
     * Process image message
     */
    void imgMsgProcess_(const sensor_msgs::msg::Image::SharedPtr msg);

    //! ROS node.
    rclcpp::Node::SharedPtr node_;

    //! Folder name for the saved images
    std::string folder_;

    //! Image topic name
    std::string topic_;

    //! Bag name
    std::string bagName_;

    //! Start time for the bag query.
    double start_time_filter_;

    //! End time for the bag query.
    double end_time_filter_;
    
    //! Part of the folder name used for the file name.
    std::string device_;

    //! Extension of the file to save the data.
    const std::string EXTENSION_ = ".jpg";
};

} // namespace ros2bag_extractor

