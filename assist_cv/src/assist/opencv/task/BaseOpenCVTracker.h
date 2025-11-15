#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>




namespace assist::opencv {

class BaseOpenCVTracker
    : public core::SimpleTaskNode
    , public core::TaskRequirement<core::TaskRequirement_Connected,core::TaskRequirement_DataValid>
    , public core::TaskInput<core::TaskInput_OnModification,core::TaskInput_OnTaskValidation>
{
public:

    typedef Vec2i Vector2;

    core::DataLinkOut<std::vector<Vec2i> > d_out;

    BaseOpenCVTracker()
    : d_out(_init("out", "Output 2D positions of the tracker"))
	{
//        installTask({ &d_out}, std::bind(&BaseOpenCVTracker::execute,this));
//                .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_imageOut});

//        d_out.addOption(core::LinkOption::REQUIRED);
	}

    void on_modification(core::TaskEvent_Modification *) { execute(); }

    void on_validation(core::TaskEvent_TaskValidation *) { execute(); }

    virtual void execute() = 0;
};

}
