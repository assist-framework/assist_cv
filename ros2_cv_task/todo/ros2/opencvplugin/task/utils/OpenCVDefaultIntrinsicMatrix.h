#pragma once

#include <ros2/flow/BaseObject.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <ros2/flow/data/DataCallback.h>

#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace ros2::opencvplugin::viewer {

class OpenCVDefaultIntrinsicMatrix : public flow::BaseObject {
public:

    Data<IntrinsicMatrixData> d_intrinsicMatrix;
    Data<Vec2u> d_resolution;

    DataCallback c_resolution;
    DataCallback c_intrinsics;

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

        d_resolution.setValue(Vec2u(intrinsics.getX0(), intrinsics.getY0()));
    }
};

}
