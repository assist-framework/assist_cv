#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <opencv2/calib3d.hpp>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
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
    static const char* getDescription() {
        return "Read an image file into an existing linked OpenCVImageData output, optionally swapping BGR and RGB channels.";
    }

    core::Params<bool> d_BGRtoRGB;
    core::DataLinkIn<Filename> d_filename;

    OpenCVImageLoader()
        : d_BGRtoRGB(_init(false, "BGRtoRGB", "Convert BGR image to RGB"))
        , d_filename(_init("Filename", "Name of the file to load"))
    {
        addRequirementsConnected({&d_filename});
        addInputModification({&d_filename, &d_BGRtoRGB});
    }

    //-----------------------------------------------------------------
    // Exécuté à chaque modification
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification *) override {
        // Ici le traitement à faire en cas de modification
    }

    //-----------------------------------------------------------------
    // Validation = même comportement
    //-----------------------------------------------------------------
    void on_validation(core::TaskEvent_TaskValidation *) override {
        // Ici le traitement à faire lors de la validation de la tâche
    }

    void decodeImage(cv::Mat & img) override {
        Filename fn = d_filename.getValue();
        if(d_BGRtoRGB.getValue()) {
            cv::Mat imgRGB;
            img = cv::imread(fn);
            if(!img.empty()){
                cv::cvtColor(img, imgRGB, cv::COLOR_BGR2RGB);
                img = imgRGB;
            }
        } else {
            img = cv::imread(fn);
        }
    }

//private:
//    bool brgtorgb = true;
};

} // namespace assist::opencv::loader
