#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>




namespace assist::opencv {

class BaseOpenCVTracker : public core::SimpleTaskNode
                        , public core::TaskRequirement_Connected
                        , public core::TaskRequirement_DataValid
                        , public core::TaskInput_OnModification
                        , public core::TaskInput_OnTaskValidation {
public:

    typedef Vec2i Vector2;

    core::DataLinkOut<std::vector<Vec2i> > d_out;

    BaseOpenCVTracker()
    : d_out(_init("out", "Output 2D positions of the tracker"))
	{
//        d_out.addOption(core::LinkOption::REQUIRED);
	}

    void on_modification(core::TaskEvent_Modification *) override { execute(); }

    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }

    virtual void execute() = 0;
};

}
