#include <opencvplugin/BaseOpenCVData.h>
#include <sofa/core/ObjectFactory.h>
#include <ros2lib/Ros2Factory.inl>
#include <cv_bridge/cv_bridge.h>
#include <image_transport/image_transport.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <opencv2/opencv.hpp>

namespace sofa::ros2 {


template<>
void toSofa(opencvplugin::ImageData & img,const sensor_msgs::msg::Image & msg) {
    cv_bridge::CvImagePtr cv_ptr;
    try {
        cv_ptr = cv_bridge::toCvCopy(msg);
    } catch (cv_bridge::Exception& e) {
        msg_error("ROS2Plugin") << "cv_bridge exception: " << e.what();
    }
    img.getImage() = cv_ptr->image;
}

template<>
void fromSofa(const opencvplugin::ImageData & img, sensor_msgs::msg::Image & msg) {
    if (img.getImage().empty()) return;

    cv::Mat imgRGB;
    sofa::opencvplugin::copyToRGB(img.getImage(),imgRGB);

    cv_bridge::CvImage img_bridge = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", imgRGB);

    img_bridge.toImageMsg(msg);
}


int regClassImage = ros2::FactoryRos2::RegisterClass()
.add<opencvplugin::ImageData,sensor_msgs::msg::Image>();

}
