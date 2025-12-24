// Developer: Mike Degany, mike.degany@gmail.com

#include "ros2bag_extractor/IMU2TXT.hpp"
#include <rclcpp/serialization.hpp>

namespace ros2bag_extractor
{

    IMU2TXT::IMU2TXT(rclcpp::Node::SharedPtr node)
        : node_(node)
    {
        if (!readParameters_())
        {
            RCLCPP_ERROR(node_->get_logger(), "Could not read parameters.");
            rclcpp::shutdown();
        }
    }

    IMU2TXT::~IMU2TXT()
    {
    }

    void IMU2TXT::extract()
    {
        // Create the file in the specified path.
        std::string filename = folder_ + "imu.txt";

        // Open the file to store the data.
        out_.open(filename.c_str(), std::ios::out);

        // Check if the file was opened correctly.
        if (!out_)
        {
            RCLCPP_ERROR(node_->get_logger(), "Problem opening the file: %s!!!", filename.c_str());
            return;
        }

        RCLCPP_INFO(node_->get_logger(), "Topic: %s", topic_.c_str());
        RCLCPP_INFO(node_->get_logger(), "Saving IMU data into: %s", filename.c_str());

        rosbag2_cpp::Reader reader;
        try {
            reader.open(bagName_);
        } catch (const std::exception& e) {
            RCLCPP_ERROR(node_->get_logger(), "Failed to open bag: %s. Error: %s", bagName_.c_str(), e.what());
            out_.close();
            return;
        }

        rosbag2_storage::StorageFilter storage_filter;
        storage_filter.topics.push_back(topic_);
        reader.set_filter(storage_filter);

        const auto& metadata = reader.get_metadata();
        uint64_t bag_duration_ns = metadata.duration.count();
        uint64_t bag_start_time_ns = metadata.starting_time.time_since_epoch().count();

        uint64_t start_filter_ns = 0;
        uint64_t end_filter_ns = UINT64_MAX;

        if (start_time_filter_ >= 0) {
            start_filter_ns = static_cast<uint64_t>(start_time_filter_ * 1e9);
        }
        if (end_time_filter_ >= 0) {
            end_filter_ns = static_cast<uint64_t>(end_time_filter_ * 1e9);
        }

        rclcpp::Serialization<sensor_msgs::msg::Imu> serialization;

        while (reader.has_next() && rclcpp::ok())
        {
            auto bag_message = reader.read_next();
            if (bag_message->topic_name != topic_) continue;

            uint64_t msg_time_ns = bag_message->time_stamp;

            if (msg_time_ns < start_filter_ns) continue;
            if (msg_time_ns > end_filter_ns) break;

            if (bag_duration_ns > 0) {
                float progress = (float)(msg_time_ns - bag_start_time_ns) / (float)bag_duration_ns * 100.0;
                RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000, "Processing IMU message ( %.2f%% )", progress);
            }

            sensor_msgs::msg::Imu::SharedPtr msg = std::make_shared<sensor_msgs::msg::Imu>();
            rclcpp::SerializedMessage serialized_msg(*bag_message->serialized_data);
            serialization.deserialize_message(&serialized_msg, msg.get());

            imuMsgProcess_(msg);
        }

        out_.close();
        RCLCPP_INFO(node_->get_logger(), "Finished!");
    }

    void IMU2TXT::imuMsgProcess_(const sensor_msgs::msg::Imu::SharedPtr msg)
    {
        // Creates a quaternion with the message information.
        tf2::Quaternion q(
            msg->orientation.x,
            msg->orientation.y,
            msg->orientation.z,
            msg->orientation.w);

        // Generate a rotation matrix 3x3 from the quaternion.
        tf2::Matrix3x3 m(q);

        double roll, pitch, yaw;

        m.getRPY(roll, pitch, yaw);

        // Create the container for the string.
        std::ostringstream str;

        str << fmt::format("{:0<10.9f}", rclcpp::Time(msg->header.stamp).seconds()) << " ";

        str << roll << " ";
        str << pitch << " ";
        str << yaw << " ";

        str << msg->angular_velocity.x << " ";
        str << msg->angular_velocity.y << " ";
        str << msg->angular_velocity.z << " ";

        str << msg->linear_acceleration.x << " ";
        str << msg->linear_acceleration.y << " ";
        str << msg->linear_acceleration.z << "\n";

        std::string r = str.str();

        out_.write(r.c_str(), r.length());
    }

    bool IMU2TXT::readParameters_()
    {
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

        if (folder_.empty() || topic_.empty() || bagName_.empty()) {
             RCLCPP_ERROR(node_->get_logger(), "Missing required parameters");
             return false;
        }
        return true;
    }

} // namespace ros2bag_extractor

