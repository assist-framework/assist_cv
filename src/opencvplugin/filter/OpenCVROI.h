#pragma once
#include <opencvplugin/BaseOpenCVFilter.h>
#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVROI
* \brief Canny image filtering component
*/
class OpenCVROI : public BaseOpenCVFilter {
public:
    SOFA_CLASS(OpenCVROI,BaseOpenCVFilter);
    Data<sofa::type::vector<int>> d_ROI;
    DataCallback c_ROI ;

    Data<uchar> d_threshold ;
    /*!
    * \fn OpenCVROI ()
    * \brief Constructor
    */
    OpenCVROI()
        :  d_ROI(initData(&d_ROI, "ROI", "Rectangle For ROI"))
        ,  d_threshold(initData(&d_threshold, "threshold", "Threshold"))
    {
        {
            c_ROI.addInputs({&d_ROI}) ;
            c_ROI.addCallback(std::bind(&OpenCVROI::update, this));
        }
    }

    /*!
    * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    * \brief apply filtering on image
    * \param[in] imageFrom : image to filter
    * \param[out] imageDest : filtered image
    */
    void apply(const cv::Mat & imageFrom, cv::Mat & imageDest) {

        imageDest = imageFrom(cv::Range(d_ROI.getValue()[0], d_ROI.getValue()[2]), cv::Range(d_ROI.getValue()[1], d_ROI.getValue()[3]));


    }
};

}

}

}
