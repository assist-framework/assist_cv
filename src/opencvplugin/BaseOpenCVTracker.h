#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>

namespace sofa {

namespace opencvplugin {

namespace tracker {

class BaseOpenCVTracker : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_ABSTRACT_CLASS(BaseOpenCVTracker,sofa::core::objectmodel::BaseObject);

    Data<sofa::type::vector<type::Vector2> > d_out;

    BaseOpenCVTracker()
    : d_out(initData(&d_out, "out", "Output 2D positions of the tracker")){}

    virtual void update() = 0;



};

}

}

}
