#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <ros2/flow/ObjectFactory.h>

#include <opencvplugin/utils/OpenCVMouseEvents.h>

namespace ros2::opencvplugin::filter {

/*!
* \class OpenCVGrabCut
* \brief opencv grabcut wrapper as a sofa component
*/
class OpenCVGrabCut : public BaseOpenCVFilter {
public:

    Data<Vec4i> d_rectangle ;
    cv::Rect rectangle ;

    /*!
    * \fn OpenCVGrabCut ()
	* \brief Constructor
	*/
    OpenCVGrabCut()
    : d_rectangle (initData(&d_rectangle, "rectangle", "ROI containing a segmented object. (x, y, width, height)"))
    {}

    void rectangleselector (const Vec4i & roi) {
        if (roi[0] == 0 && roi[1] == 0 && roi[2] == 0 && roi[3] == 0) {
            static bool once = false ;
            if (once) { return ; }
            cv::namedWindow("rect") ;
            rectangle = opencvplugin::utils::mouseevents::rectangleDrawer(
                "rect", d_imageIn.getValue<cv::Mat>()) ;
            once = true ;
        } else {
            rectangle = cv::Rect(roi[0],roi[1],roi[2],roi[3]) ;
        }
    }

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
    void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        cv::Mat bgModel,fgModel, mask, maskimg, rgbImg ;
        copyToRGB(imageFrom,rgbImg);
        Vec4i roi = d_rectangle.getValue() ;
        rectangleselector(roi);
        cv::grabCut(
                rgbImg,              // input image
            mask,                   // segmentation result
            rectangle,              // rectangle containing foreground
            bgModel,fgModel,        // models
            1,                      // number of iterations
            cv::GC_INIT_WITH_RECT); // use rectangle
        // Get the pixels marked as likely foreground

        cv::compare(mask,cv::GC_PR_FGD,maskimg,cv::CMP_EQ);
        // Generate output image
        cv::Mat imageDest0 ;
        imageFrom.copyTo(imageDest0,maskimg); // imageDest is the output
        imageDest = imageDest0.clone() ;
        // Draw crop rectangle
        //cv::rectangle(imageDest, rectangle, cv::Scalar(0, 255, 0));
    }
};

}
