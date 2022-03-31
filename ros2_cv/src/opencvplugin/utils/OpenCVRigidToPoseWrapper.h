#pragma once

#include <ros2/flow/type/Mat.h>
#include <ros2/flow/BaseObject.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace ros2::opencvplugin::utils {

class OpenCVRigidToPoseWrapper : public flow::BaseObject {
public:

    Data<unsigned> d_scheduler;

    Data<std::vector<Rigid>> d_input;
    Data<std::vector<PoseData>> d_output;

    DataCallback c_callback;

    OpenCVRigidToPoseWrapper()
    : d_scheduler(initData(&d_scheduler, "scheduler", "Scheduler to run the update method"))
    , d_input(initData(&d_input, "input", "Input Rigid type"))
    , d_output(initData(&d_output, "output", "Output PoseData type")) {
        c_callback.addInputs({&d_scheduler});
        c_callback.addCallback(std::bind(&OpenCVRigidToPoseWrapper::update, this));
    }

    void init() {}

    void update() {
        const std::vector<Rigid>& vecRigidInput = d_input.getValue();

        std::vector<PoseData>& vecPoseOutput = *d_output.beginEdit();
        vecPoseOutput.clear();
        for (const auto& rigid : vecRigidInput) {
            vecPoseOutput.emplace_back(rigid);
        }
        d_output.endEdit();
    }
};

}
