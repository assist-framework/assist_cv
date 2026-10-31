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
    static const char* getDescription() {
        return "Shrink bright regions of an image or mask using an elliptical structuring element.";
    }


    core::Params<size_t> p_kernel_size;

    /*!
    * \fn OpenCVErodeMask ()
    * \brief Constructor
    */
    OpenCVErodeMask()
    : p_kernel_size(_init("kernel", "Elliptical structuring-element radius in pixels (diameter = 2*kernel+1)"))	{
        addInputModification({&p_kernel_size});
    }
    ~OpenCVErodeMask() override {
        get_modification_policy().delInput(&p_kernel_size);
    }


    /*!
    * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    * \brief apply filtering on image
    * \param[in] imageFrom : image to filter
    * \param[out] imageDest : filtered image
    */
    void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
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
