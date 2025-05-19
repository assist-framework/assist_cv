#pragma once
#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVErodeMask
* \brief erodes binarized input mask
*/
class OpenCVErodeMask : public BaseOpenCVFilter {
public:

    core::Params<size_t> p_kernel_size;

    /*!
    * \fn OpenCVErodeMask ()
    * \brief Constructor
    */
    OpenCVErodeMask()
    : p_kernel_size(initParams(&p_kernel_size, "kernel", "kernel size"))	{
        p_kernel_size.addCallback([this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        });

    }

    /*!
    * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    * \brief apply filtering on image
    * \param[in] imageFrom : image to filter
    * \param[out] imageDest : filtered image
    */
    void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        size_t k_size = p_kernel_size.getValue() ;
        cv::Mat element = cv::getStructuringElement(
            cv::MORPH_ELLIPSE,
            cv::Size( 2*k_size + 1, 2*k_size+1 ),
            cv::Point( k_size, k_size )
        );
        cv::erode( imageFrom, imageDest, element );
    }
};

}
