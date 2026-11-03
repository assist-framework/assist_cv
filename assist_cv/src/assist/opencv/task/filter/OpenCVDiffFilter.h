#pragma once

#include <assist/opencv/task/BaseOpenCVStreamer.h>
#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVDiffFilter
* \brief Difference filtering component
*/
class OpenCVDiffFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Compute the absolute pixel-wise difference between an input image and a second image.";
    }


    core::DataLinkIn<OpenCVImageData> d_diff;

	/*!
	* \fn OpenCVDiffFilter ()
	* \brief Constructor
	*/
	OpenCVDiffFilter()
    : d_diff(_init("image2", "Second image to compare; it must have the same dimensions as the input")) {
        addRequirementsConnected({&d_diff});
        addInputModification({&d_diff});
	}
    ~OpenCVDiffFilter() override {
        get_modification_policy().delInput(&d_diff);
    }


	/*!
	* \fn const cv::Mat & rgbImage(const cv::Mat & img,cv::Mat & copy) 
	* \brief Tranforms grey image to rgb
	* \param[in] img : grey scale image
	* \param[out] copy : rgb image
	*/
	const cv::Mat & rgbImage(const cv::Mat & img,cv::Mat & copy) {
		if (img.channels() == 3) return img;

		copyToRGB(img,copy);
		return copy;
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) 
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
        const cv::Mat & diff = d_diff.getValue().asCVMat();

        // Scheduled video inputs can initialize in either order.
        if (diff.empty() || imageFrom.empty())
            return;

		if (diff.cols != imageFrom.cols || diff.rows != imageFrom.rows) {
			std::cerr << "Different size " << diff.cols << " " << imageFrom.cols << " ||| " << diff.rows << " " << imageFrom.rows << std::endl;
			return;
		}

		cv::Mat copy1;
		cv::Mat copy2;

		const cv::Mat & ref1 = rgbImage(diff,copy1);
		const cv::Mat & ref2 = rgbImage(imageFrom,copy2);

		cv::absdiff(ref1, ref2, imageDest);
	}
};

}
