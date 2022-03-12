#pragma once
#include <opencvplugin/BaseOpenCVData.h>
#include <opencvplugin/BaseOpenCVFilter.h>

#include <sofa/core/visual/VisualParams.h>
#include <sofa/core/visual/VisualManager.h>

#include <ros2lib/ros/SchedulerData.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {

/*!
 * \class BaseOpenCVStreamer
 * \brief Abstract class for streaming images from different sources
 */
class BaseOpenCVStreamer : public core::visual::VisualManager {
public:
    SOFA_CLASS(BaseOpenCVStreamer,core::visual::VisualManager);

    Data<ros2qt::SchedulerData> d_scheduler;
	Data<ImageData> d_image;
    Data<type::Vec2u> d_resolution;

    DataCallback c_callback;

	/*!
	 * \fn BaseOpenCVStreamer()
	 * \brief Basic constructor
	 */
	BaseOpenCVStreamer()
    : d_scheduler(initData(&d_scheduler, "scheduler", "Scheduler"))
    , d_image(initData(&d_image, "image", "CV image wrapper"))
    , d_resolution(initData(&d_resolution, "resolution", "Image resolution"))  {
        c_callback.addInputs({&d_scheduler});
        c_callback.addCallback([=](){ scheduleEvent(); });
    }

    void scheduleEvent() {
        update();
    }

    /*!
     * \fn init()
     * \brief initialize the streamer
     */
    void init() override {
        update();
    }

	/*!
	 * \fn update()
	 * \brief update function
	 */
    virtual void update() {
//        std::cout << "UPDATE" << std::endl;
        ImageData & imgData = *d_image.beginEdit();

        decodeImage(imgData);

        if (d_resolution.getValue()[0] != imgData.width() ||
            d_resolution.getValue()[1] != imgData.height())
            d_resolution.setValue(type::Vec2u(imgData.width(),imgData.height()));

        d_image.endEdit();
	}

protected:
	virtual void decodeImage(cv::Mat & /*img*/) = 0;

};

}

}

}
