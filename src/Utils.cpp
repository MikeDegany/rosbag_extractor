// Developer: Mike Degany, mike.degany@gmail.com

#include "ros2bag_extractor/Utils.hpp"

#include <sstream>

namespace ros2bag_extractor
{

    namespace utils
    {

        std::string get_file_name(const std::string folder, const std::string /*device*/, const double timestamp, const std::string extension)
        {
            // Note: device param commented out to suppress unused variable warning if not used, 
            // matching original logic where it was commented out in usage inside the function.
            // Original: filename = device + "-" + timestamp_str + filename; -> commented out
            
            std::string timestamp_str = fmt::format("{:0<10.9f}", timestamp);
            std::string filename = extension;
            // filename = device + "-" + timestamp_str + filename;
            filename = timestamp_str + filename;

            // filename = "./" + folder + filename;
            filename = folder + filename;

            return filename;
        }

        std::string get_device(const std::string folder)
        {
            std::string delimiter = "/";
            // Check if delimiter exists to avoid out of range
            size_t pos = folder.find(delimiter, 0);
            if (pos == std::string::npos) {
                return "unknown"; 
            }
            // Basic safety check for substring
            if (folder.size() < 8) {
                 return "unknown"; 
            }

            // Original logic: folder.substr(pos + 1, folder.size() - 8);
            // This assumes specific folder structure length. I'll keep it but be careful.
            // If folder is "Camera/image_left/", size is 18.
            // find / at 6. 
            // substr(7, 18 - 8 = 10). "image_left" length is 10. Correct.
            // It assumes the folder ends with "/" (1 char) and maybe some other assumptions?
            // Actually "Camera/image_left/" -> 18 chars.
            // The magic number 8 implies removing something.
            // Maybe "Camera/" is 7 chars. +1 = 8.
            // Wait, "Camera/image_left/"
            // find first / -> "Camera/" -> index 6.
            // pos + 1 = 7.
            // folder.size() - 8. 
            // If folder is "LiDAR/bin/", size is 10.
            // find / at 5.
            // substr(6, 10-8=2). "bi". "bin" is 3. 
            // The original logic seems to depend heavily on the input path format.
            // "Camera/image_left/" -> "image_left"
            // "LiDAR/bin/" -> "bin" ??
            // Let's stick to the original code logic to reproduce behavior, but I'll add a try-catch or check.
            
            try {
                std::string device = folder.substr(folder.find(delimiter, 0) + 1, folder.size() - 8);
                return device;
            } catch (...) {
                return "unknown";
            }
        }

        std::vector<std::string> split_strings(std::string const &str, char const &delimiter)
        {
            std::stringstream ss(str);
            std::string item;
            std::vector<std::string> output;
            while (std::getline(ss, item, delimiter))
            {
                // std::cout << "Introduced item: " << item.c_str() << std::endl;
                output.push_back(item);
            }
            return output;
        }

    } // namespace utils

} // namespace ros2bag_extractor

