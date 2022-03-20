#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <sofa/core/objectmodel/DataCallback.h>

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

namespace viewer {

class OpenCVDefaultIntrinsicMatrix : public sofa::core::objectmodel::BaseObject {
   public:
    SOFA_CLASS(OpenCVDefaultIntrinsicMatrix, sofa::core::objectmodel::BaseObject);

    Data<IntrinsicMatrixData> d_intrinsicMatrix;
    Data<type::Vec2u> d_resolution;

    sofa::core::objectmodel::DataCallback c_resolution;
    sofa::core::objectmodel::DataCallback c_intrinsics;

    OpenCVDefaultIntrinsicMatrix()
        : d_intrinsicMatrix(initData(&d_intrinsicMatrix, "intrinsicMatrix", "vector of intrinsic parameters (fx, s, fy, ppx, ppy, distCoeffs"))
        , d_resolution(initData(&d_resolution, "resolution", "Image (used only to access the size)")) {
        c_resolution.addInput(&d_resolution);
        c_resolution.addCallback(std::bind(&OpenCVDefaultIntrinsicMatrix::setDefaultResolution, this));

        c_intrinsics.addInput(&d_intrinsicMatrix);
        c_intrinsics.addCallback(std::bind(&OpenCVDefaultIntrinsicMatrix::setIntrinsicsMatrix, this));
    }

    void setDefaultResolution() {
        if (d_intrinsicMatrix.getValue().isDefined()) return;

        int w = d_resolution.getValue()[0];
        int h = d_resolution.getValue()[1];

        int max_d = std::max(w, h);

        double fx = max_d;
        double s  = 0.0;
        double x0 = w / 2.0;

        double fy = max_d;
        double y0 = h / 2.0;

        IntrinsicMatrixData M(fx, s, x0, fy, y0);
        d_intrinsicMatrix.setValue(M);
    }

    void setIntrinsicsMatrix() {
        const IntrinsicMatrixData& intrinsics = d_intrinsicMatrix.getValue();
        if (intrinsics.isDefined()) return;

        d_resolution.setValue(type::Vec2u(intrinsics.getX0(), intrinsics.getY0()));
    }
};

}  // namespace viewer

}  // namespace opencvplugin

}  // namespace sofa
