#pragma once


#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/type/Vec.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <ros2/opencvplugin/data/OpenCVImageData.h>




namespace ros2::opencvplugin::filter {

/*!
* \class BaseOpenCVFilter
* \brief an abstract class that should be inherited by any filter we wish to implement
*/
class BaseOpenCVFilter : public flow::TaskNode {
public:

    flow::DataLinkIn<OpenCVImageData> d_imageIn;
    flow::DataLinkOut<OpenCVImageData> d_imageOut;

	/*!
	* \fn BaseOpenCVFilter
	* \brief default class constructor
	*/
	BaseOpenCVFilter()
    : d_imageIn(initLink(&d_imageIn,"in", "ImageFiltered"))
    , d_imageOut(initLink(&d_imageOut,"out", "ImageFiltered")) {
        d_imageIn.setOption(flow::LinkOption::REQUIRED);
        d_imageOut.setOption(flow::LinkOption::REQUIRED);

	}

	/*!
	* \fn virtual void update ()
	* \brief function update is called whenever filtering should be applied on the current image
	*/
	virtual void execute () override {
        const cv::Mat & imgFrom = d_imageIn->getValue().asCVMat();
        if (imgFrom.empty()) return;
        apply(imgFrom,d_imageOut->beginEdit().asCVMat());
        d_imageOut->endEdit();
	}

protected:
	/*!
	* \fn virtual void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief pure virtual method for filter application
	* \param[in] imageFrom : type cv::Mat, is the image to filter
	* \param[out] imageDest : type cv::Mat, is the filtered image
	*/
	virtual void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) = 0;
};

}
