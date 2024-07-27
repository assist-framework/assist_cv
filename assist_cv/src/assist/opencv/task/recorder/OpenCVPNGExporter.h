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



//#pragma once

//#include <opencv2/highgui.hpp>
//#include <opencv2/opencv.hpp>
//#include <assist/core/ObjectFactory.h>

//#include <assist/opencv/data/OpenCVImageData.h>
//#include <assist/core/components/RTScheduler.h>

//#include "assist/core/model/TaskNode.h"

//namespace assist::opencv::recorder {

///*!
// * \class OpenCVPNGExporter
// * \brief exports png image on (t|T).pressed
// */

//class OpenCVPNGExporter : public core::TaskNode {
//public:

//    SignalIn<core::RTEvent> d_scheduler;
//    core::DataLinkIn<std::string> d_filename;
//    //	Data<bool> d_save;
//    core::DataLinkIn<OpenCVImageData> d_image;
//    core::Params<Vec2i> d_size;
//    //    DataCallback c_callback;

//    //    OpenCVPNGExporter()
//    //        : d_filename(initLink( (&d_filename, "filename", "file name"))
//    //                     , d_scheduler(initLink (&d_scheduler, "scheduler", "scheduler"))
//    //                     //	, d_save(initData (&d_save, false, "save", "save"))
//    //                     , d_image(initLink(&d_image,"image in", "Image in"))
//    //                     , d_size(initParams(&d_size, Vec2i(1,1), "size", "imarge size")) {

//    //                     //        c_callback.addInput(&d_scheduler);
//    //                     //        c_callback.addCallback(std::bind(&OpenCVPNGExporter::savePNG,this));

//    //                     installTask("savePNG",std::bind(&OpenCVPNGExporter::savePNG,this,std::placeholders::_1))
//    //                     .addRequirements(core::TaskRequirement_Connected::create({&d_image,&d_filename}))
//    //                     .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
//    //                     ;
//    //}

//    //    OpenCVPNGExporter()
//    //        : d_image(initLink(&d_image,"image in", "Image in"))
//    //        , d_filename(initLink(&d_filename,"Filename", "Name of your file, example : /home/.../nameofyourimage.jpg"))
//    //        , d_scheduler(initLink(&d_scheduler,"scheduler", "scheduler"))
//    //        , d_size(initParams(&d_size, Vec2i(1,1), "size", "imarge size"))
//    //    {

//    //        installTask("savePNG",std::bind(&OpenCVPNGExporter::savePNG,this,std::placeholders::_1))
//    //                .addRequirements(core::TaskRequirement_Connected::create({&d_image,&d_filename}))
//    //                .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
//    //                ;
//    //    }

//    OpenCVPNGExporter()
//        : d_image(initLink(&d_image,"image in", "Image in"))
//        , d_filename(initLink(&d_filename,"Filename", "Name of your file, example : /home/.../nameofyourimage.jpg"))
//        , d_scheduler(initLinkg(&d_scheduler,"scheduler", "scheduler"))
//        , d_size(initParams(&d_size, Vec2i(1,1), "size", "imarge size"))
//    {

//        installTask("savePNG",std::bind(&OpenCVPNGExporter::savePNG,this,std::placeholders::_1))
//                .addRequirements(core::TaskRequirement_Connected::create({&d_image,&d_filename}))
//                .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
//                ;
//    }


//    //    void apply(const cv::Mat & imageFrom,cv::Mat & /*imageDest*/) {
//    //        if (imageFrom.rows == 0 || imageFrom.cols==0) return;
//    //        if(!d_save.getValue()) return;
//    //        std::stringstream ss;
//    //        ss << d_filename.getValue() <<".png";

//    //        if (d_size.getValue()[0] != 0 && d_size.getValue()[1] != 0) {
//    //            cv::Size size(d_size.getValue()[0],d_size.getValue()[1]);
//    //            cv::Mat imgsz;
//    //            cv::resize(imageFrom,imgsz,size);

//    //            cv::imwrite( ss.str(), imgsz );
//    //        } else {
//    //            cv::imwrite( ss.str(), imageFrom);
//    //        }
//    //    }


//    void savePNG()
//    {
//        std::stringstream ss;
//        ss << std::string(d_filename.getValue()) + std::to_string(m_it) <<".png";
//        cv::imwrite( ss.str(), d_image.getValue().asCVMat());
//        std::cout << "Image saved !" << std::endl;
//        m_it++;
//    }



//    //	void update () {
//    //		helper::AdvancedTimer::stepBegin("ApplyFilter");
//    //		const cv::Mat & imgFrom = d_imageIn.getValue();
//    //		if (imgFrom.cols*imgFrom.rows == 0) return;
//    //		apply(imgFrom,*d_imageOut.beginEdit());
//    //		d_imageOut.endEdit();
//    //		helper::AdvancedTimer::stepEnd("ApplyFilter");
//    //	}

//private:
//    unsigned int m_it =0;


//};

//}
