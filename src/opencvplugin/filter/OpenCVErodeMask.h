#pragma once
#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::filter {

/*!
* \class OpenCVErodeMask
* \brief erodes binarized input mask
*/
class OpenCVErodeMask : public BaseOpenCVFilter {
public:

    Data<size_t> d_kernel_size;
    DataCallback c_kernel_size;

    /*!
    * \fn OpenCVErodeMask ()
    * \brief Constructor
    */
    OpenCVErodeMask()
    : d_kernel_size(initData(&d_kernel_size, "kernel", "kernel size"))	{
        c_kernel_size.addInput(&d_kernel_size);
        c_kernel_size.addCallback(std::bind(&OpenCVErodeMask::update,this));
    }

    /*!
    * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    * \brief apply filtering on image
    * \param[in] imageFrom : image to filter
    * \param[out] imageDest : filtered image
    */
    void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        size_t k_size = d_kernel_size.getValue() ;
        cv::Mat element = cv::getStructuringElement(
            cv::MORPH_ELLIPSE,
            cv::Size( 2*k_size + 1, 2*k_size+1 ),
            cv::Point( k_size, k_size )
        );
        cv::erode( imageFrom, imageDest, element );
    }
};

}
