#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace ros2::opencvplugin::tracker {

class BaseOpenCVTracker : public flow::BaseObject {
public:

    typedef Vec2i Vector2;

    Data<std::vector<Vec2i> > d_out;

    BaseOpenCVTracker()
    : d_out(initData(&d_out, "out", "Output 2D positions of the tracker")){}

    virtual void update() = 0;

};

}
