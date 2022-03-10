#pragma once

#include <opencvplugin/SchedulerData.h>
#include <thread>
#include <QTimer>

namespace sofa::opencvplugin {

/*!
* \class OpenCVRTScheduler
* \brief Real time scheduler component
*/
class RTScheduler : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_CLASS(RTScheduler,sofa::core::objectmodel::BaseObject);

    Data<SchedulerData> d_scheduler;
	Data<double> d_fps;
    DataCallback c_fps;

	/*!
	* \fn OpenCVScheduler()
	* \brief Scheduler constructor
	*/
    RTScheduler()
    : d_scheduler(initData(&d_scheduler, "scheduler", "Scheduler notifier for streamers"))
    , d_fps(initData(&d_fps, 25.0, "fps", "Number of update per second")) {
		m_freqit=0.0;
        c_fps.addInput(&d_fps);
        c_fps.addCallback(std::bind(&RTScheduler::chronoStart,this));
	}

//    virtual ~RTScheduler() {
////        m_run_thread = false;
////        m_thread.join();

//    }

    void init() {
        QTimer::connect(&m_timer,  &QTimer::timeout, [=]() {
            d_scheduler.setValue(SchedulerData(SchedulerData::GRAB_EVENT));
            d_scheduler.setValue(SchedulerData(SchedulerData::UPDATE_EVENT));
        });

        chronoStart();
    }

    void chronoStart() {
        m_timer.start(d_fps.getValue());
	}

protected:
	double m_freqit;
    QTimer m_timer;
};

}
