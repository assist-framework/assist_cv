#pragma once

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

class Client: public rclcpp::Node {
public:
    Client() : Node("client") {
        s_image = this->create_subscription<sensor_msgs::msg::Image>("image", 1,
        std::bind(&Client::receive,this,std::placeholders::_1));
    }

    void receive(sensor_msgs::msg::Image::SharedPtr msg) {
        std::cout << "RECEIVE" << std::endl;
        cv_bridge::CvImageConstPtr cv_ptr;
        cv_ptr = cv_bridge::toCvShare(msg, "bgr8");

//        sofa::opencvplugin::ImageData img(cv_ptr);


//        m_cap_thread-cv_ptr = cv_bridge::toCvShare(msg, std::string(d_encoding.getValue()));>grab();
//        m_cap_thread->retrieve(m_image_thread);

        cv::imshow("Window Name", cv_ptr->image);
        cv::waitKey(1);

//        cv_bridge::CvImage img_bridge = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", m_image_thread);

//        sensor_msgs::msg::Image img_msg; // >> message to be sent
//        img_bridge.toImageMsg(img_msg);

//        p_image->publish(img_msg);
    }

//private:
//    cv::Mat m_image_thread;
//    rclcpp::TimerBase::SharedPtr timer_;
//    cv::VideoCapture *m_cap_thread;

    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr s_image;
};

}

