#include <chrono>
#include <rclcpp/rclcpp.hpp>
#include <chrono>
#include <string>
#include <functional>
#include "opencv2/opencv.hpp"
#include <cv_bridge/cv_bridge.h>
#include <image_transport/image_transport.hpp>
#include <sensor_msgs/msg/image.hpp>
//#include <std_msgs/Header.hpp>
//#include <std_msgs/msg/Header.h>

namespace ros2cv {

using namespace std::chrono_literals;

class Server: public rclcpp::Node {
public:
    Server() : Node("server") {
//      this->declare_parameter<bool>("server", true);
//      this->get_parameter("server", m_server);

//      RCLCPP_INFO(this->get_logger(), "Hello %s", parameter_string_.c_str());

        m_cap_thread = new cv::VideoCapture(0, cv::CAP_V4L);

        p_image = this->create_publisher<sensor_msgs::msg::Image>("image", 1);

        timer_ = this->create_wall_timer(10ms, std::bind(&Server::grab, this));
    }

    void grab() {
        m_cap_thread->grab();
        m_cap_thread->retrieve(m_image_thread);

        cv::imshow("Window Name", m_image_thread);
        cv::waitKey(1);

//        sensor_msgs::msg::Image img_msg; // >> message to be sent
//        std_msgs::msg::Header header; // empty header
//        header.seq = counter; // user defined counter
//        header.stamp = ros::Time::now(); // time

        cv_bridge::CvImage img_bridge = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", m_image_thread);

        sensor_msgs::msg::Image img_msg; // >> message to be sent
        img_bridge.toImageMsg(img_msg);


        p_image->publish(img_msg);
    }

private:
    cv::Mat m_image_thread;
    rclcpp::TimerBase::SharedPtr timer_;
    cv::VideoCapture *m_cap_thread;

    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr p_image;
};

}

