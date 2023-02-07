#pragma once

#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/type/Vec.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>




namespace ros2::opencvplugin::tracker {

class BaseOpenCVTracker : public flow::TaskNode {
public:

    typedef Vec2i Vector2;

    flow::DataLinkOut<std::vector<Vec2i> > d_out;

    BaseOpenCVTracker()
    : d_out(initLink(&d_out, "out", "Output 2D positions of the tracker"))
	{
		d_out.addOption(flow::LinkOption::REQUIRED);
	}

    virtual void execute() = 0;

};

}
