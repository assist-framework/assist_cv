#pragma once

#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/components/RTScheduler.h>

#include <assist/core/type/FileName.h>

namespace fs = std::filesystem;

namespace assist::opencv::recorder {


/*!
 * \class OpenCVPNGExporter
 * \brief Abstract class for streaming images from different sources
 */
class OpenCVPNGExporter : public core::TaskNode {
public:

    SignalIn<TaskEvent_Any> d_scheduler;
    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkIn<std::string> d_filename;
    core::Params<bool> d_save;
    core::Params<Vec2u> d_resolution;

    /*!
     * \fn OpenCVPNGExporter()
     * \brief Basic constructor
     */
    OpenCVPNGExporter()
        : d_scheduler(initSignal(&d_scheduler,"scheduler", "scheduler"))
        , d_image_in(initLink(&d_image_in,"image in", "Image in"))
        , d_filename(initLink(&d_filename,"Filename", "Name of your file, example : /home/.../nameofyourimage.jpg"))
        , d_save(initParams(&d_save,false,"Save", "True : Save, False : don't save"))
        , d_resolution(initParams(&d_resolution, Vec2u(0,0), "resolution", "imarge resolution"))
    {

        installTask("save",std::bind(&OpenCVPNGExporter::save,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_filename}))
                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                ;
    }

    void save(core::TaskEvent *){
        if(d_save.getValue()){
            Vec2u resolution = d_resolution.getValue();
            if(resolution[0]!=0 and resolution[1]!=0){
                std::stringstream ss;
                ss << std::string(d_filename.getValue()) + std::to_string(m_it) <<".png";
                cv::Mat resize_image;
                cv::resize(d_image_in.getValue().asCVMat(),resize_image,cv::Size(resolution[0], resolution[1]));
                cv::cvtColor(resize_image, resize_image, cv::COLOR_BGR2RGB);
                cv::imwrite( ss.str(), resize_image);
                std::cout << "Image " << m_it << " is saved with the following dimension : " << cv::Size(resolution[0], resolution[1]) << std::endl;
                m_it++;
            }
            else{
                std::stringstream ss;
                ss << std::string(d_filename.getValue()) + std::to_string(m_it) <<".png";
                cv::Mat imgRGB;
                cv::cvtColor(d_image_in.getValue().asCVMat(), imgRGB, cv::COLOR_BGR2RGB);
                cv::imwrite( ss.str(),imgRGB);
                std::cout << "Image " << m_it << " is saved ! " << std::endl;
                m_it++;
            }
        }
    }
    /*!
     * \fn update()
     * \brief update function
     */
private :
    int m_it = 0;
};
}
