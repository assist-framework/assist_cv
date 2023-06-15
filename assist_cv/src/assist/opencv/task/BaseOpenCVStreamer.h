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
    core::DataLinkOut<Vec2i> d_resolution;

	/*!
	 * \fn BaseOpenCVStreamer()
	 * \brief Basic constructor
	 */
	BaseOpenCVStreamer()
    : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
    , d_image(initLink(&d_image,"image", "Image"))
    , d_resolution(initLink(&d_resolution, "resolution", "Image resolution"))
    {

		installTask(std::bind(&BaseOpenCVStreamer::update,this))
				.addRequirements<core::TaskRequirement_Connected>({&d_image})
				.addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_scheduler});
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
        cv::Mat & imgData = d_image.beginEdit().asCVMat();
        decodeImage(imgData);

        if(d_resolution.isConnected()){
            if (d_resolution.getValue()[0] != imgData.cols ||
                d_resolution.getValue()[1] != imgData.rows)
                d_resolution.setValue(Vec2i(imgData.cols,imgData.rows));
            }
        d_image.endEdit();
	}

protected:
    virtual void decodeImage(cv::Mat & /*img*/) = 0;

};

}
