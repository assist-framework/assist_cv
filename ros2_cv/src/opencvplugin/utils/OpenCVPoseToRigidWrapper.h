#pragma once

#include <sofa/type/Mat.h>
#include <sofa/core/objectmodel/BaseObject.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

#if CV_MAJOR_VERSION >= 3
namespace cv {
template <typename T>
using vector = std::vector<T>;
}
#endif

namespace sofa {

namespace opencvplugin {

namespace utils {

class OpenCVPoseToRigidWrapper : public core::objectmodel::BaseObject {
   public:
    SOFA_CLASS(OpenCVPoseToRigidWrapper, core::objectmodel::BaseObject);

    typedef sofa::type::Rigid3dTypes::Coord Rigid;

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

}  // namespace utils

}  // namespace opencvplugin

}  // namespace sofa
