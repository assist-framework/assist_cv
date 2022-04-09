#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVDilateMask
* \brief dilates binarized input mask
*/
class OpenCVDilateMask : public BaseOpenCVFilter {
public:
    SOFA_CLASS(OpenCVDilateMask,BaseOpenCVFilter);

    Data<size_t> d_kernel_size;
    core::objectmodel::DataCallback c_kernel_size;

	/*!
    * \fn OpenCVDilateMask ()
	* \brief Constructor
	*/
    OpenCVDilateMask()
    : d_kernel_size(initData(&d_kernel_size, "kernel", "kernel size"))	{
        c_kernel_size.addInput(&d_kernel_size);
        c_kernel_size.addCallback(std::bind(&OpenCVDilateMask::update,this));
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
        cv::dilate( imageFrom, imageDest, element );
	}
};

}

}

}
