#pragma once


#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/model/TaskPolicy.h>




namespace assist::opencv {

/*!
* \class BaseOpenCVFilter
* \brief an abstract class that should be inherited by any filter we wish to implement
*/
class BaseOpenCVFilter : public core::TaskNode {
public:

    core::DataLinkIn<OpenCVImageData> d_imageIn;
    core::DataLinkOut<OpenCVImageData> d_imageOut;

	/*!
	* \fn BaseOpenCVFilter
	* \brief default class constructor
	*/
	BaseOpenCVFilter()
    : d_imageIn(initLink(&d_imageIn,"in", "ImageFiltered"))
    , d_imageOut(initLink(&d_imageOut,"out", "ImageFiltered"))
	{
        m_localTask = installTask("execute", std::bind(&BaseOpenCVFilter::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_imageIn,&d_imageOut}))
        .addRequirements(core::TaskRequirement_DataValid::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnModification::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;

	}

	/*!
	* \fn virtual void update ()
	* \brief function update is called whenever filtering should be applied on the current image
	*/
    virtual void execute (core::TaskEvent *) {
        const cv::Mat & imgFrom = d_imageIn.getValue().asCVMat();
        if (imgFrom.empty()) return;
        apply(imgFrom,d_imageOut.beginEdit().asCVMat());
        d_imageOut.endEdit();
	}

protected:
	/*!
	* \fn virtual void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief pure virtual method for filter application
	* \param[in] imageFrom : type cv::Mat, is the image to filter
	* \param[out] imageDest : type cv::Mat, is the filtered image
	*/
	virtual void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) = 0;

	LocalTask::SPtr m_localTask;

};

}
