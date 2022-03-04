#include <chrono>
#include <rclcpp/rclcpp.hpp>
#include <chrono>
#include <string>
#include <functional>

using namespace std::chrono_literals;

class ParametersClass: public rclcpp::Node
{
  public:
    ParametersClass() : Node("parameter_node") {
      this->declare_parameter<std::string>("my_parameter", "world");
      this->get_parameter("my_parameter", parameter_string_);

//      RCLCPP_INFO(this->get_logger(), "Hello %s", parameter_string_.c_str());
    }

public:
    std::string parameter_string_;
};


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto params = std::make_shared<ParametersClass>();
    std::cout << params->parameter_string_ << std::endl;

    rclcpp::NodeOptions options;
//    auto node = std::make_shared<robot::Geomagic_driver>(options);
//    rclcpp::spin(node);
//    rclcpp::spin();
    rclcpp::shutdown();
    return 0;
}

