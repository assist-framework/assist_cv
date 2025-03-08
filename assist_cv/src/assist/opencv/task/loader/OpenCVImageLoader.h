#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/components/RTScheduler.h>
#include <chrono>

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

#include <assist/core/type/FileName.h>

#include "assist/opencv/task/BaseOpenCVLoader.h"

namespace assist::opencv::loader {


/*!
 * \class OpenCVImageLoader
 * \brief Abstract class for streaming images from different sources
 */

class OpenCVImageLoader : public BaseOpenCVLoader {
public:

    core::Params<bool> d_BGRtoRGB;
    core::DataLinkIn<Filename> d_filename;

    /*!
     * \fn OpenCVImageLoader()
     * \brief Basic constructor
     */
    OpenCVImageLoader()
        : d_BGRtoRGB(initParams(&d_BGRtoRGB,false,"BGRtoRGB", "BGR to RGB"))
        , d_filename(initLink(&d_filename,"Filename", "Name of your file"))
    {
        brgtorgb = true;

        core::LocalTask::TaskConstructor(m_localTask)
                .addRequirements(core::TaskRequirement_Connected::create({&d_image,&d_filename}))
                .addInputs(core::TaskInput_OnModification::create({&d_filename}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        auto callback = [this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        };

        d_BGRtoRGB.addCallback(callback);

    }

    /*!
     * \fn update()
     * \brief update function
     */
    void decodeImage(cv::Mat & img) override {
        Filename fn = d_filename.getValue();
        if(d_BGRtoRGB.getValue()){
            cv::Mat imgRGB;
            img = cv::imread(fn);
            if(not img.empty()){
                cv::cvtColor(img, imgRGB, cv::COLOR_BGR2RGB);
                img = imgRGB;
            }
        }
        else{
            img = cv::imread(fn);
        }
    }

private :
    bool brgtorgb;
};
}

