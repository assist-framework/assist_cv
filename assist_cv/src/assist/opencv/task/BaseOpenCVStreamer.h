#pragma once
#include <assist/opencv/data/BaseOpenCVData.h>
#include <assist/core/components/RTScheduler.h>
#include "assist/opencv/task/BaseOpenCVFilter.h"

namespace assist::opencv::streamer {

/*!
 * \class BaseOpenCVStreamer
 * \brief Abstract class for streaming images from different sources
 */
class BaseOpenCVStreamer : public core::TaskNode {
public:
    core::DataLinkInOut<core::DataRTScheduler> d_scheduler;
    core::DataLinkOut<OpenCVImageData> d_image;
    core::DataOut<Vec2u> d_resolution;

	/*!
	 * \fn BaseOpenCVStreamer()
	 * \brief Basic constructor
	 */
	BaseOpenCVStreamer()
    : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
    , d_image(initLink(&d_image,"image", "Image"))
    , d_resolution(initLink(&d_resolution, "resolution", "Image resolution"))
    {

        installTask("update",std::bind(&BaseOpenCVStreamer::update,this,std::placeholders::_1))
				.addRequirements<core::TaskRequirement_Connected>({&d_image})
				.addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_scheduler});
    }

    void scheduleEvent() {
        core::TaskEvent::SPtr ev = core::TaskEvent::create<core::TaskEvent>();
        update(ev.get());
    }

    /*!
     * \fn init()
     * \brief initialize the streamer
     */
    void init() override {
        core::TaskEvent::SPtr ev = core::TaskEvent::create<core::TaskEvent>();
        update(ev.get());
    }

	/*!
	 * \fn update()
	 * \brief update function
	 */
    virtual void update(core::TaskEvent *) {
        cv::Mat & imgData = d_image.beginEdit().asCVMat();
        decodeImage(imgData);
        d_image.endEdit();

        if ((int) d_resolution.getValue()[0] != imgData.cols ||
            (int) d_resolution.getValue()[1] != imgData.rows)
            d_resolution.setValue(Vec2i(imgData.cols,imgData.rows));

    }

protected:
    virtual void decodeImage(cv::Mat & /*img*/) = 0;

};

}
