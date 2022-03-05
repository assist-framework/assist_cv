#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>
#include <sofa/core/objectmodel/KeypressedEvent.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>
#include <sofa/core/objectmodel/KeypressedEvent.h>
#include <sofa/core/objectmodel/DataFileName.h>
#include <QDir>

namespace sofa {

namespace opencvplugin {

namespace exporter {

using sofa::core::objectmodel::DataFileName ;

/*!
 * \class OpenCVPNGExporter
 * \brief exports png image on (t|T).pressed
 */
class OpenCVPNGExporter : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_CLASS(OpenCVPNGExporter, sofa::core::objectmodel::BaseObject) ;

    DataFileName d_filename;
    Data<SchedulerData> d_scheduler;
	Data<bool> d_save;
    Data<ImageData> d_image;
	Data<type::Vec2i> d_size;
    DataCallback c_callback;

	OpenCVPNGExporter()
	: d_filename(initData (&d_filename, "filename", "file name"))
    , d_scheduler(initData (&d_scheduler, "scheduler", "scheduler"))
	, d_save(initData (&d_save, false, "save", "save"))
    , d_image(initData (&d_image, "image", "image"))
    , d_size(initData (&d_size, type::Vec2i(1,1), "size", "imarge size")) {

        c_callback.addInput(&d_scheduler);
        c_callback.addCallback(std::bind(&OpenCVPNGExporter::savePNG,this));
    }

	void apply(const cv::Mat & imageFrom,cv::Mat & /*imageDest*/) {
		if (imageFrom.rows == 0 || imageFrom.cols==0) return;
		if(!d_save.getValue()) return;
        std::stringstream ss;
		ss << d_filename.getValue() <<".png";

		if (d_size.getValue()[0] != 0 && d_size.getValue()[1] != 0) {
			cv::Size size(d_size.getValue()[0],d_size.getValue()[1]);
			cv::Mat imgsz;
			cv::resize(imageFrom,imgsz,size);

			cv::imwrite( ss.str(), imgsz );
		} else {
			cv::imwrite( ss.str(), imageFrom);
		}
	}


    void savePNG()
    {
        std::stringstream ss;
        ss << std::string(d_filename.getValue()) + std::to_string(m_it) <<".png";
        cv::imwrite( ss.str(), d_image.getValue().getImage());
        std::cout << "Image saved !" << std::endl;
        m_it++;
    }



//	void update () {
//		helper::AdvancedTimer::stepBegin("ApplyFilter");
//		const cv::Mat & imgFrom = d_imageIn.getValue();
//		if (imgFrom.cols*imgFrom.rows == 0) return;
//		apply(imgFrom,*d_imageOut.beginEdit());
//		d_imageOut.endEdit();
//		helper::AdvancedTimer::stepEnd("ApplyFilter");
//	}


void handleEvent(sofa::core::objectmodel::Event *event)
{
	if (sofa::core::objectmodel::KeypressedEvent* ev = dynamic_cast<sofa::core::objectmodel::KeypressedEvent*>(event)) {
		if ((ev->getKey() == 't') || (ev->getKey() == 'T')){
            d_save.setValue(true);
		}
	}
}

private:
    unsigned int m_it =0;


};

}

}

}
