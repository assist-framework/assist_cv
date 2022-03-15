#pragma once

#include <chrono>
#include <rclcpp/rclcpp.hpp>
#include <chrono>
#include <string>
#include <functional>
#include <opencv2/opencv.hpp>
#include <cv_bridge/cv_bridge.h>
#include <image_transport/image_transport.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <sofa/core/objectmodel/BaseObject.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <ros2lib/Node.h>

namespace sofa::ros2cv {

//using namespace std::chrono_literals;

class Ros2ImagePubliser : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_CLASS(Ros2ImagePubliser,sofa::core::objectmodel::BaseObject);

    Data<opencvplugin::ImageData> d_image;
    sofa::core::objectmodel::DataCallback c_image;
    sofa::core::objectmodel::DataCallback c_name;

    Ros2ImagePubliser()
    : d_image(initData(&d_image, "image", "Image"))
    , m_publisher(NULL)
    {
        c_name.addInput(&d_name);
        c_name.addCallback(std::bind(&Ros2ImagePubliser::createPublisher,this));


        c_image.addInput(&d_image);
        c_image.addCallback(std::bind(&Ros2ImagePubliser::transmit,this));
    }


    virtual ~Ros2ImagePubliser() {
//        m_run_thread = false;
//        m_thread.join();
        if (m_publisher != NULL) m_publisher.reset();
        m_publisher=NULL;
    }

//    void init(){
//        m_publisher = ros2::getNode()->create_publisher<sensor_msgs::msg::Image>(d_name.getValue(), 1);
//    }


//    class RosServer: public rclcpp::Node {
//    public:
//        RosServer(std::string name) : Node(name) {
//            m_publisher = this->create_publisher<sensor_msgs::msg::Image>(name, 1);
//        }


////        void init() {
//    //      this->declare_parameter<bool>("server", true);
//    //      this->get_parameter("server", m_server);

//    //      RCLCPP_INFO(this->get_logger(), "Hello %s", parameter_string_.c_str());

////            m_cap_thread = new cv::VideoCapture(0, cv::CAP_V4L);

////            p_image = this->create_publisher<sensor_msgs::msg::Image>("image", 1);

////            timer_ = this->create_wall_timer(10ms, std::bind(&Server::grab, this));
////        }

//        void transmit(const cv::Mat & img) {
////            m_cap_thread->grab();
////            m_cap_thread->retrieve(m_image_thread);

////            cv::imshow("Window Name", img);
////            cv::waitKey(1);

////            std::cout << "channels=" << img.channels() << std::endl;

//            cv::Mat image;
////            cv::cvtColor(img, image, cv::COLOR_GRAY2BGRA);

//            sofa::opencvplugin::copyToRGB(img,image);

//            cv_bridge::CvImage img_bridge = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", image);

//            sensor_msgs::msg::Image img_msg; // >> message to be sent
//            img_bridge.toImageMsg(img_msg);

//            m_publisher->publish(img_msg);
//        }

//    private:
////        cv::Mat m_image_thread;
////        rclcpp::TimerBase::SharedPtr timer_;
////        cv::VideoCapture *m_cap_thread;

//        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr m_publisher;
//    };



    void init() {
        createPublisher();
    }

    void createPublisher() {
//        if (m_server!=NULL) {
//            m_running=false;
//            m_thread.join();
//            m_server=NULL;
//        }

//        m_server = std::make_shared<RosServer>(d_name.getValue());
//        m_running = true;

//        m_thread = std::thread([=] () {
////            rclcpp::spin(m_server);
//            while(m_running) {
//                rclcpp::spin_some(m_server);
//            }
//        });

        if (m_publisher != NULL) m_publisher.reset();
        m_publisher = ros2lib::getRos2Node()->create_publisher<sensor_msgs::msg::Image>(std::string(ros2lib::getRos2Node()->get_name()) + "/" + d_name.getValue(), 1);
    }

    void transmit () {
//        if (m_server==NULL) return;
        if (d_image.getValue().getImage().empty()) return;

//        m_server->transmit(d_image.getValue());

        if (m_publisher == NULL) return;

        cv::Mat img;
        sofa::opencvplugin::copyToRGB(d_image.getValue().getImage(),img);

        cv_bridge::CvImage img_bridge = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", img);

        sensor_msgs::msg::Image img_msg; // >> message to be sent
        img_bridge.toImageMsg(img_msg);

        m_publisher->publish(img_msg);
    }

private:
//    std::shared_ptr<RosServer> m_server;
//    std::thread m_thread;
//    bool m_running;


    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr m_publisher;
};

}
