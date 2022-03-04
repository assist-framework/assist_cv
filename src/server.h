#include <chrono>
#include <rclcpp/rclcpp.hpp>
#include <chrono>
#include <string>
#include <functional>
#include "opencv2/opencv.hpp"
#include <cv_bridge/cv_bridge.h>
#include <image_transport/image_transport.hpp>
#include <sensor_msgs/msg/image.hpp>

namespace ros2cv {

using namespace std::chrono_literals;

class Server: public rclcpp::Node {
public:
    Server() : Node("server") {
//      this->declare_parameter<bool>("server", true);
//      this->get_parameter("server", m_server);

//      RCLCPP_INFO(this->get_logger(), "Hello %s", parameter_string_.c_str());

        m_cap_thread = new cv::VideoCapture(0, cv::CAP_V4L);

        timer_ = this->create_wall_timer(10ms, std::bind(&Server::grab, this));
    }

    void grab() {
        m_cap_thread->grab();
        m_cap_thread->retrieve(m_image_thread);

        cv::imshow("Window Name", m_image_thread);
        cv::waitKey(1);

//        sensor_msgs::msg::Image msg = cv_bridge::CvImage(std_msgs::Header(), "bgr8", m_image_thread).toImageMsg();
    }

private:
    cv::Mat m_image_thread;
    rclcpp::TimerBase::SharedPtr timer_;
    cv::VideoCapture *m_cap_thread;
};

}

