#pragma once

#include <assist/core/type/Mat.h>
#include <assist/core/BaseObject.h>
#include <assist/opencv/data/BaseOpenCVData.h>
#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv::utils {

class OpenCVPoseToRigidWrapper : public core::BaseObject {
public:

    Data<unsigned> d_scheduler;

    Data<std::vector<PoseData>> d_input;
    Data<std::vector<Rigid>> d_output;

    DataCallback c_callback;

    OpenCVPoseToRigidWrapper()
        : d_scheduler(initData(&d_scheduler, "scheduler", "Scheduler to run the update method"))
        , d_input(initData(&d_input, "input", "Input PoseData type"))
        , d_output(initData(&d_output, "output", "Output Rigid type")) {
        c_callback.addInputs({&d_scheduler});
        c_callback.addCallback(std::bind(&OpenCVPoseToRigidWrapper::update, this));
    }

    void init() {}

    void update() {
        const std::vector<PoseData>& vecPoseInput = d_input.getValue();

        std::vector<Rigid>& vecRigidOutput = *d_output.beginEdit();
        vecRigidOutput.clear();
        for (const auto& pose : vecPoseInput) {
            vecRigidOutput.push_back(pose.getRigidPose());
        }
        d_output.endEdit();
    }
};

}
