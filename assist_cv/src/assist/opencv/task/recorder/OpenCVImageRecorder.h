#pragma once

#include "assist/core/model/TaskNode.h"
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
//#include <sofa/helper/system/FileRepository.h>
#include <assist/utils/data/Button.h>

namespace assist::opencv::recorder {

/*!
 * \class OpenCVImageRecorder
 * \brief Abstract class for streaming images from different sources
 */
class OpenCVImageRecorder : public core::TaskNode {
public:
    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkIn<std::string> d_filename;
    core::DataLinkIn<utils::Button> d_button_save;


    /*!
     * \fn OpenCVImageRecorder()
     * \brief Basic constructor
     */
    OpenCVImageRecorder()
        : d_image_in(initLink(&d_image_in,"image in", "Image in"))
        , d_filename(initLink(&d_filename,"Filename", "Name of your file, example : /home/.../nameofyourimage.jpg"))
        , d_button_save(initLink(&d_button_save,"Save", "Click to save"))
    {
        save_compte = 0;

        installTask("save",std::bind(&OpenCVImageRecorder::save,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_filename,&d_button_save}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_save}))
                ;
    }

    void save(core::TaskEvent *){
        if(save_compte > 0){
            std::string fn = d_filename.getValue();
            OpenCVImageData image = d_image_in.getValue();
            cv::Mat image_mat = image.asCVMat();

            if (image_mat.empty()) {
                std::cerr << "The image is empty and cannot be saved." << std::endl;
                return;
            }

            if (cv::imwrite(fn, image_mat)) {
                std::cerr << "Image saved successfully as " << fn << std::endl;
            } else {
                std::cout << "Failed to save the image." << std::endl;
            }
        }
        else{
            save_compte++;
        }
    }
    /*!
     * \fn update()
     * \brief update function
     */
private :
    unsigned int save_compte;
};
}

