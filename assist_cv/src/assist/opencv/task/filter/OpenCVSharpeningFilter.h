#pragma once


#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv::filter {

/*!
* \class OpenCVSharpeningFilter
* \brief Convert to grayscale and optionally sharpen using a 3x3 or 5x5 Laplacian kernel.
*/
class OpenCVSharpeningFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Enhance grayscale image edges using a selectable Laplacian kernel.";
    }


	core::Params<TrackBar > p_kernel;

	/*!
	* \fn OpenCVSharpeningFilter ()
	* \brief Constructor
	*/
	OpenCVSharpeningFilter()
    : p_kernel(_init(TrackBar(1,2,1), "kernel", "0=grayscale without sharpening, 1=3x3 Laplacian, 2=5x5 Laplacian"))
    {
        addInputModification({&p_kernel});    }

    ~OpenCVSharpeningFilter() override { get_modification_policy().delInput(&p_kernel); }

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief 'apply' method implementation of virtual 'apply' method in BaseOpenCVFilter
	* \param[in] imageFrom : type cv::Mat, is the image to filter
	* \param[out] imageDest : type cv::Mat, is the filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
		copyToGray(imageFrom, imageDest);

		if (p_kernel.getValue() == 0) return;

		// ok, now try different kernel
		cv::Mat imgLaplacian,imgResult;
		cv::Mat kernel = (p_kernel.getValue() == 1) ?
		(cv::Mat_<float>(3,3) <<
			1,  1, 1,
			1, -8, 1,
			1,  1, 1) :
		(cv::Mat_<float>(5,5) <<
			1, 1, 1, 1, 1,
			1, 2, 2, 2, 1,
			1, 2, -32, 2, 1,
			1, 2, 2, 2, 1,
			1, 1, 1, 1, 1); // another approximation of second derivate, more stronger


//        int sz = sqrt(d_kernel.size());

//        cv::Mat kernel = cv::Mat_<float>(sz,sz);  // another approximation of second derivate, more stronger
//        for (unsigned j=0;j<sz;j++) {
//            for (unsigned i=0;i<sz;i++) {
//                kernel(j,i) = d_kernel.getValue()[j*sz+i];
//            }
//        }

		// do the laplacian filtering as it is
		// well, we need to convert everything in something more deeper then CV_8U
		// because the kernel has some negative values,
		// and we can expect in general to have a Laplacian image with negative values
		// BUT a 8bits unsigned int (the one we are working with) can contain values from 0 to 255
		// so the possible negative number will be truncated
		cv::filter2D(imageDest, imgLaplacian, CV_32F, kernel);
		imageDest.convertTo(imgResult, CV_32F);
		imageDest = imgResult - imgLaplacian;

		// convert back to 8bits gray scale
		imageDest.convertTo(imageDest, CV_8U);
	}
};

}
