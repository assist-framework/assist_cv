#pragma once


#include <assist/core/model/nodes/TaskNode.h>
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

    DataLinkIn<OpenCVImageData> d_imageIn;
    DataLinkOut<OpenCVImageData> d_imageOut;
    LocalTask m_localTask;

	/*!
	* \fn BaseOpenCVFilter
	* \brief default class constructor
	*/
	BaseOpenCVFilter()
    : d_imageIn(_init("in", "ImageFiltered"))
    , d_imageOut(_init("out", "ImageFiltered"))
    , m_localTask(_init(&BaseOpenCVFilter::execute,"execute","Execute filter"))
	{
        m_localTask
        .addRequirements(core::TaskRequirement_Connected::create({&d_imageIn, &d_imageOut}))
        .addRequirements(core::TaskRequirement_DataValid::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnModification::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;

	}

	/*!
	* \fn virtual void update ()
	* \brief function update is called whenever filtering should be applied on the current image
	*/
    void execute (core::TaskEvent *) {
        const image::BaseImageData & image = d_imageIn.getValue();

        if (image.empty()) return;

        if (const OpenCVImageData * cv_image = dynamic_cast<const OpenCVImageData*>(&image)) {
            apply(cv_image->asCVMat(),d_imageOut.beginEdit().asCVMat());
            d_imageOut.endEdit();
        } else {
            m_local_copy.copyFrom(image);
            apply(m_local_copy.asCVMat(),d_imageOut.beginEdit().asCVMat());
            d_imageOut.endEdit();
        }
	}

protected:
	/*!
	* \fn virtual void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief pure virtual method for filter application
	* \param[in] imageFrom : type cv::Mat, is the image to filter
	* \param[out] imageDest : type cv::Mat, is the filtered image
	*/
	virtual void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) = 0;

    OpenCVImageData m_local_copy;

};

}
