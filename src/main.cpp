#include <chrono>
#include <rclcpp/rclcpp.hpp>
#include <chrono>
#include <string>
#include <functional>
#include <server.h>

using namespace std::chrono_literals;

class ParametersClass: public rclcpp::Node
{
  public:
    ParametersClass() : Node("parameter_node") {
      this->declare_parameter<bool>("server", true);
      this->get_parameter("server", m_server);

//      RCLCPP_INFO(this->get_logger(), "Hello %s", parameter_string_.c_str());
    }

public:
    bool m_server;
};


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    std::shared_ptr<ParametersClass> params = std::make_shared<ParametersClass>();
    std::cout << params->m_server << std::endl;

    if (params->m_server) {
        auto node = std::make_shared<ros2cv::Server>();
        rclcpp::spin(node);
//        rclcpp::spin();
    } else {
        std::cerr << "THE CLIENT IS NOT IMPLEMENTED" << std::endl;
    }
//    rclcpp::NodeOptions options;
    rclcpp::shutdown();
    return 0;
}

