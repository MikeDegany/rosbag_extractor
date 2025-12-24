// Developer: Mike Degany, mike.degany@gmail.com

#include "ros2bag_extractor/PC2BIN.hpp"
#include <rclcpp/serialization.hpp>
#include <cmath> // for isnan

namespace ros2bag_extractor
{

    PC2BIN::PC2BIN(rclcpp::Node::SharedPtr node)
        : node_(node)
    {

        if (!readParameters_())
        {
            RCLCPP_ERROR(node_->get_logger(), "Could not read parameters.");
            rclcpp::shutdown();
        }
    }

    PC2BIN::~PC2BIN()
    {
    }

    void PC2BIN::extract()
    {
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

        rclcpp::Serialization<sensor_msgs::msg::PointCloud2> serialization;

        while (reader.has_next() && rclcpp::ok())
        {
            auto bag_message = reader.read_next();
            if (bag_message->topic_name != topic_) continue;

            uint64_t msg_time_ns = bag_message->time_stamp;

            if (msg_time_ns < start_filter_ns) continue;
            if (msg_time_ns > end_filter_ns) break;

            if (bag_duration_ns > 0) {
                float progress = (float)(msg_time_ns - bag_start_time_ns) / (float)bag_duration_ns * 100.0;
                RCLCPP_INFO_THROTTLE(node_->get_logger(), *node_->get_clock(), 1000, "Processing PC message ( %.2f%% )", progress);
            }

            sensor_msgs::msg::PointCloud2::SharedPtr msg = std::make_shared<sensor_msgs::msg::PointCloud2>();
            rclcpp::SerializedMessage serialized_msg(*bag_message->serialized_data);
            serialization.deserialize_message(&serialized_msg, msg.get());

            pcMsgProcess_(msg);
        }

        RCLCPP_INFO(node_->get_logger(), "Finished!");
    }

    void PC2BIN::pcMsgProcess_(const sensor_msgs::msg::PointCloud2::SharedPtr msg)
    {
        double timestamp = rclcpp::Time(msg->header.stamp).seconds();

        std::string filename = utils::get_file_name(folder_, device_, timestamp, EXTENSION_);

        RCLCPP_DEBUG(node_->get_logger(), "Saving PointCloud into: %s", filename.c_str());

        std::ofstream out;
        out.open(filename.c_str(), std::ios::binary);

        if (!out)
        {
            RCLCPP_ERROR(node_->get_logger(), "Problem opening the file: %s!!!", filename.c_str());
            return;
        }

        sensor_msgs::PointCloud2ConstIterator<float> iter_x(*msg, "x");
        sensor_msgs::PointCloud2ConstIterator<float> iter_y(*msg, "y");
        sensor_msgs::PointCloud2ConstIterator<float> iter_z(*msg, "z");

        if (lidar_type_ == "Velodyne") {
            // Check fields existence? Assuming valid messages for now.
            sensor_msgs::PointCloud2ConstIterator<float> iter_intensity(*msg, "intensity");
            sensor_msgs::PointCloud2ConstIterator<uint16_t> iter_ring(*msg, "ring");
            sensor_msgs::PointCloud2ConstIterator<float> iter_time(*msg, "time");
            
            for (; iter_x != iter_x.end(); ++iter_x, ++iter_y, ++iter_z, ++iter_intensity, ++iter_ring, ++iter_time) {
                if (!std::isnan(*iter_x) && !std::isnan(*iter_y) && !std::isnan(*iter_z)) {
                    out.write(reinterpret_cast<const char*>(&(*iter_x)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_y)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_z)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_intensity)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_ring)), sizeof(uint16_t));
                    out.write(reinterpret_cast<const char*>(&(*iter_time)), sizeof(float));
                }
            }
        } else if (lidar_type_ == "Ouster") {
            sensor_msgs::PointCloud2ConstIterator<float> iter_intensity(*msg, "intensity");  
            sensor_msgs::PointCloud2ConstIterator<uint32_t> iter_t(*msg, "t");
            sensor_msgs::PointCloud2ConstIterator<uint16_t> iter_reflectivity(*msg, "reflectivity");
            sensor_msgs::PointCloud2ConstIterator<uint16_t> iter_ring(*msg, "ring");
            sensor_msgs::PointCloud2ConstIterator<uint16_t> iter_ambient(*msg, "ambient");
            sensor_msgs::PointCloud2ConstIterator<uint32_t> iter_range(*msg, "range");
            
            for (; iter_x != iter_x.end(); ++iter_x, ++iter_y, ++iter_z, ++iter_intensity, ++iter_t, ++iter_reflectivity, ++iter_ring, ++iter_ambient, ++iter_range) {
                if (!std::isnan(*iter_x) && !std::isnan(*iter_y) && !std::isnan(*iter_z)) {
                    out.write(reinterpret_cast<const char*>(&(*iter_x)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_y)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_z)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_intensity)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_t)), sizeof(uint32_t));
                    out.write(reinterpret_cast<const char*>(&(*iter_reflectivity)), sizeof(uint16_t));
                    out.write(reinterpret_cast<const char*>(&(*iter_ring)), sizeof(uint16_t));
                    out.write(reinterpret_cast<const char*>(&(*iter_ambient)), sizeof(uint16_t));
                    out.write(reinterpret_cast<const char*>(&(*iter_range)), sizeof(uint32_t));
                }
            }
        } else if (lidar_type_ == "Livox") {
             sensor_msgs::PointCloud2ConstIterator<float> iter_intensity(*msg, "intensity");  
            sensor_msgs::PointCloud2ConstIterator<uint8_t> iter_tag(*msg, "tag");
            sensor_msgs::PointCloud2ConstIterator<uint8_t> iter_line(*msg, "line");
            
            for (; iter_x != iter_x.end(); ++iter_x, ++iter_y, ++iter_z, ++iter_intensity, ++iter_tag, ++iter_line) {
                if (!std::isnan(*iter_x) && !std::isnan(*iter_y) && !std::isnan(*iter_z)) {
                    out.write(reinterpret_cast<const char*>(&(*iter_x)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_y)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_z)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_intensity)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_tag)), sizeof(uint8_t));
                    out.write(reinterpret_cast<const char*>(&(*iter_line)), sizeof(uint8_t));
                }
            }
        } else if (lidar_type_ == "Hesai") {
            sensor_msgs::PointCloud2ConstIterator<float> iter_intensity(*msg, "intensity");
            sensor_msgs::PointCloud2ConstIterator<double> iter_timestamp(*msg, "timestamp"); 
            sensor_msgs::PointCloud2ConstIterator<uint16_t> iter_ring(*msg, "ring");
            
            for (; iter_x != iter_x.end(); ++iter_x, ++iter_y, ++iter_z, ++iter_intensity, ++iter_timestamp, ++iter_ring) {
                 if (!std::isnan(*iter_x) && !std::isnan(*iter_y) && !std::isnan(*iter_z)) {
                    out.write(reinterpret_cast<const char*>(&(*iter_x)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_y)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_z)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_intensity)), sizeof(float));
                    out.write(reinterpret_cast<const char*>(&(*iter_ring)), sizeof(uint16_t));
                    out.write(reinterpret_cast<const char*>(&(*iter_timestamp)), sizeof(double));
                 }
            }
        } else {
            RCLCPP_ERROR(node_->get_logger(), "Unsupported LiDAR type: %s", lidar_type_.c_str());
        }
        out.close();
    }

    bool PC2BIN::readParameters_()
    {
        node_->declare_parameter<std::string>("folder", "");
        node_->declare_parameter<std::string>("topic", "");
        node_->declare_parameter<std::string>("lidar_type", "");
        node_->declare_parameter<std::string>("bag", "");
        node_->declare_parameter<double>("start_time", -1.0);
        node_->declare_parameter<double>("end_time", -1.0);

        if (!node_->get_parameter("folder", folder_)) return false;
        if (!node_->get_parameter("topic", topic_)) return false;
        if (!node_->get_parameter("lidar_type", lidar_type_)) return false;
        if (!node_->get_parameter("bag", bagName_)) return false;

        node_->get_parameter("start_time", start_time_filter_);
        node_->get_parameter("end_time", end_time_filter_);
        
        if (folder_.empty() || topic_.empty() || lidar_type_.empty() || bagName_.empty()) {
            RCLCPP_ERROR(node_->get_logger(), "Missing required parameters");
            return false;
        }

        return true;
    }

} // namespace ros2bag_extractor

