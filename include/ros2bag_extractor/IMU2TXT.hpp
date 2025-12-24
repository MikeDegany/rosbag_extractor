// Developer: Mike Degany, mike.degany@gmail.com

#pragma once

#include "ros2bag_extractor/Utils.hpp"

// ROS 2
#include <rclcpp/rclcpp.hpp>

// Bag reading
#include <rosbag2_cpp/reader.hpp>
#include <rosbag2_storage/storage_options.hpp>

// IMU specific includes
#include <sensor_msgs/msg/imu.hpp>

// TF2
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

// STD
#include <string>
#include <iostream>

namespace ros2bag_extractor
{

/*!
*  Main class for the IMU bag extractor.
*/
class IMU2TXT
{

public:
    /*!
     * Constructor.
     * @param node The ROS 2 node.
     */
    IMU2TXT(rclcpp::Node::SharedPtr node);

    /*!
     * Destructor;
     */
    virtual ~IMU2TXT();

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
     * Method to process the message obtained from the message instance.
     * @param msg the message to process.
     */
    void imuMsgProcess_(const sensor_msgs::msg::Imu::SharedPtr msg);

    //! ROS node.
    rclcpp::Node::SharedPtr node_;

    //! Folder name for the saved IMU data
    std::string folder_;

    //! File to save the IMU data
    std::ofstream out_;

    //! IMU topic name
    std::string topic_;

    //! Bag name
    std::string bagName_;

    double start_time_filter_;
    double end_time_filter_;

    //! Extension of the file to save the data.
    const std::string EXTENSION_ = ".txt";
};

} // namespace ros2bag_extractor

