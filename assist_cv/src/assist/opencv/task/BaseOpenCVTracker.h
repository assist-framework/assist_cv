#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>




namespace assist::opencv {

class BaseOpenCVTracker : public core::TaskNode {
public:

    typedef Vec2i Vector2;

    core::DataLinkOut<std::vector<Vec2i> > d_out;

    BaseOpenCVTracker()
    : d_out(initLink(&d_out, "out", "Output 2D positions of the tracker"))
	{
//        installTask({ &d_out}, std::bind(&BaseOpenCVTracker::execute,this));
//                .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_imageOut});

//        d_out.addOption(core::LinkOption::REQUIRED);
	}

    virtual void execute(core::TaskEvent *) = 0;

};

}
