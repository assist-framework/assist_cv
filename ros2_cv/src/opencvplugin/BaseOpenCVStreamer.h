#pragma once
#include <opencvplugin/BaseOpenCVData.h>
#include <opencvplugin/BaseOpenCVFilter.h>

namespace ros2::opencvplugin::streamer {

/*!
 * \class BaseOpenCVStreamer
 * \brief Abstract class for streaming images from different sources
 */
class BaseOpenCVStreamer : public flow::BaseObject {
public:
    Data<unsigned> d_scheduler;
    Data<image::ImageData> d_image;
    Data<Vec2i> d_resolution;

    DataCallback c_callback;

	/*!
	 * \fn BaseOpenCVStreamer()
	 * \brief Basic constructor
	 */
	BaseOpenCVStreamer()
    : d_scheduler(initData(&d_scheduler, "scheduler", "Scheduler"))
    , d_image(initData(&d_image, "image", "CV image wrapper"))
    , d_resolution(initData(&d_resolution, "resolution", "Image resolution"))  {
        d_scheduler.setOption(flow::DataOption::IN);
        d_image.setOption(flow::DataOption::OUT);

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
        cv::Mat & imgData = d_image.beginEdit()->get<cv::Mat>();
        decodeImage(imgData);

        if (d_resolution.getValue()[0] != imgData.cols ||
            d_resolution.getValue()[1] != imgData.rows)
            d_resolution.setValue(Vec2i(imgData.cols,imgData.rows));

        d_image.endEdit();
	}

protected:
    virtual void decodeImage(cv::Mat & /*img*/) = 0;

};

}
