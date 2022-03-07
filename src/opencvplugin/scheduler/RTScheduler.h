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

	/*!
	* \fn OpenCVScheduler()
	* \brief Scheduler constructor
	*/
    RTScheduler()
    : d_scheduler(initData(&d_scheduler, "scheduler", "Scheduler notifier for streamers"))
    , d_fps(initData(&d_fps, 25.0, "fps", "Number of update per second")) {
        this->f_listening.setValue(true);
		m_freqit=0.0;

	}

    virtual ~RTScheduler() {
//        m_run_thread = false;
//        m_thread.join();

    }

    void init() {
//        m_run_thread = true;
//        m_thread     = std::thread(std::bind(&RTScheduler::parallel_thread, this));

//        if ((ntime-m_time)*0.000001>=1.0/d_fps.getValue()) {
//            d_scheduler.setValue(SchedulerData(SchedulerData::GRAB_EVENT));
//            d_scheduler.setValue(SchedulerData(SchedulerData::UPDATE_EVENT));
//            m_time = ntime;
//		}

        QTimer::connect(&m_timer,  &QTimer::timeout, [=]() {
            d_scheduler.setValue(SchedulerData(SchedulerData::GRAB_EVENT));
            d_scheduler.setValue(SchedulerData(SchedulerData::UPDATE_EVENT));
        });
        m_timer.start(1);
	}

protected:
	double m_freqit;
//    std::thread m_thread;
//    bool m_run_thread;
    QTimer m_timer;
};

}
