// Developer: Mike Degany, mike.degany@gmail.com

#include "ros2bag_extractor/IMG2JPG.hpp"
#include <rclcpp/serialization.hpp>

namespace ros2bag_extractor
{

    IMG2JPG::IMG2JPG(rclcpp::Node::SharedPtr node)
        : node_(node)
    {

        if (!readParameters_())
        {
            RCLCPP_ERROR(node_->get_logger(), "Could not read parameters.");
            rclcpp::shutdown();
        }
    }

    IMG2JPG::~IMG2JPG()
    {
    }

    void IMG2JPG::extract()
    {
        RCLCPP_INFO(node_->get_logger(), "Successfully launched node.");
        RCLCPP_INFO(node_->get_logger(), "Topic: %s", topic_.c_str());

        // Get the device name for the file name.
        device_ = utils::get_device(folder_);

        rosbag2_cpp::Reader reader;
        try {
            reader.open(bagName_);
        } catch (const std::exception& e) {
            RCLCPP_ERROR(node_->get_logger(), "Failed to open bag: %s. Error: %s", bagName_.c_str(), e.what());
            return;
        }

        // Filter by topic
        rosbag2_storage::StorageFilter storage_filter;
        storage_filter.topics.push_back(topic_);
        reader.set_filter(storage_filter);

        // Get metadata for progress
        const auto& metadata = reader.get_metadata();
        uint64_t bag_duration_ns = metadata.duration.count();
        uint64_t bag_start_time_ns = metadata.starting_time.time_since_epoch().count();

        // Time filter conversion (double seconds -> uint64 nanoseconds)
        uint64_t start_filter_ns = 0;
        uint64_t end_filter_ns = UINT64_MAX;

        if (start_time_filter_ >= 0) {
            start_filter_ns = static_cast<uint64_t>(start_time_filter_ * 1e9);
            RCLCPP_INFO(node_->get_logger(), "Start time filter set: %.2f", start_time_filter_);
        }
        if (end_time_filter_ >= 0) {
            end_filter_ns = static_cast<uint64_t>(end_time_filter_ * 1e9);
            RCLCPP_INFO(node_->get_logger(), "End time filter set: %.2f", end_time_filter_);
        }

        rclcpp::Serialization<sensor_msgs::msg::Image> serialization;

        while (reader.has_next() && rclcpp::ok())
        {
            auto bag_message = reader.read_next();
            
            if (bag_message->topic_name != topic_) continue;

            uint64_t msg_time_ns = bag_message->time_stamp;

            // Apply time filter
            if (msg_time_ns < start_filter_ns) continue;
            if (msg_time_ns > end_filter_ns) break; // Assuming sequential read

            // Progress
            if (bag_duration_ns > 0) {
                float progress = (float)(msg_time_ns - bag_start_time_ns) / (float)bag_duration_ns * 100.0;
                RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000, "Processing image message ( %.2f%% )", progress);
            }

            sensor_msgs::msg::Image::SharedPtr msg = std::make_shared<sensor_msgs::msg::Image>();
            
            // Deserialize
            rclcpp::SerializedMessage serialized_msg(*bag_message->serialized_data);
            serialization.deserialize_message(&serialized_msg, msg.get());

            imgMsgProcess_(msg);
        }

        RCLCPP_INFO(node_->get_logger(), "Finished!");
    }

    void IMG2JPG::imgMsgProcess_(const sensor_msgs::msg::Image::SharedPtr msg)
    {
        // Convert timestamp to double seconds for filename
        double timestamp = rclcpp::Time(msg->header.stamp).seconds();

        std::string filename = utils::get_file_name(folder_, device_, timestamp, EXTENSION_);

        RCLCPP_DEBUG(node_->get_logger(), "Saving image into: %s", filename.c_str());

        try {
            cv_bridge::CvImagePtr img = cv_bridge::toCvCopy(msg, msg->encoding);
            // OpenCV imwrite
            if (!cv::imwrite(filename, img->image)) {
                 RCLCPP_WARN(node_->get_logger(), "Failed to write image to %s", filename.c_str());
            }
        } catch (cv_bridge::Exception& e) {
            RCLCPP_ERROR(node_->get_logger(), "cv_bridge exception: %s", e.what());
        }
    }

    bool IMG2JPG::readParameters_()
    {
        // Declare and get parameters
        node_->declare_parameter<std::string>("folder", "");
        node_->declare_parameter<std::string>("topic", "");
        node_->declare_parameter<std::string>("bag", "");
        node_->declare_parameter<double>("start_time", -1.0);
        node_->declare_parameter<double>("end_time", -1.0);

        if (!node_->get_parameter("folder", folder_)) return false;
        if (!node_->get_parameter("topic", topic_)) return false;
        if (!node_->get_parameter("bag", bagName_)) return false;

        node_->get_parameter("start_time", start_time_filter_);
        node_->get_parameter("end_time", end_time_filter_);

        // Check required
        if (folder_.empty() || topic_.empty() || bagName_.empty()) {
            RCLCPP_ERROR(node_->get_logger(), "Missing required parameters (folder, topic, bag)");
            return false;
        }

        return true;
    }

} // namespace ros2bag_extractor

