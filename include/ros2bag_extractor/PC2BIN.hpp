// Developer: Mike Degany, mike.degany@gmail.com

#pragma once

#include "ros2bag_extractor/Utils.hpp"

// ROS 2
#include <rclcpp/rclcpp.hpp>

// Bag reading
#include <rosbag2_cpp/reader.hpp>
#include <rosbag2_storage/storage_options.hpp>

// PointCloud2
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <sensor_msgs/point_cloud2_iterator.hpp>

// STD
#include <string>
#include <vector>

namespace ros2bag_extractor
{

/*!
*  Main class for the node to handle the ROS interfacing.
*/
class PC2BIN
{

public:
    /*!
     * Constructor.
     * @param node The ROS 2 node.
     */
    PC2BIN(rclcpp::Node::SharedPtr node);

    /*!
     * Destructor;
     */
    virtual ~PC2BIN();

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
     * Process PointCloud2 message
     */
    void pcMsgProcess_(const sensor_msgs::msg::PointCloud2::SharedPtr msg);

    //! ROS node.
    rclcpp::Node::SharedPtr node_;

    //! Folder name for the saved point clouds
    std::string folder_;

    //! Velodyne topic name
    std::string topic_;

    //! lidar type
    std::string lidar_type_;

    //! Bag name
    std::string bagName_;

    double start_time_filter_;
    double end_time_filter_;

    //! Part of the folder name used for the file name.
    std::string device_;
    
    //! Extension of the file to save the data.
    const std::string EXTENSION_ = ".bin";
};

} // namespace ros2bag_extractor

