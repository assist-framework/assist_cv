#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/Mat.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <Eigen/Dense>
#include <vector>
#include <opencv2/core/eigen.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv::LiverMarkerTracker {

class OpenCVComputeTransformMatrix2D2D : public core::SimpleTaskNode
                                       , public core::TaskRequirement_Connected
                                       , public core::TaskInput_OnModification
                                       , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Compute an affine mapping between two sets of corresponding 2D image coordinates.";
    }

    core::DataLinkIn<std::vector<Vec2i>> d_position_A;
    core::DataLinkIn<std::vector<Vec2i>> d_position_B;
    core::DataLinkOut<std::vector<double>> d_transform;
    core::DataLinkOut<image::ProjectionMatrixData> d_transform_format;
    core::DataLinkOut<std::vector<Vec2i>> d_vector_out;

    OpenCVComputeTransformMatrix2D2D()
        : d_position_A(_init("Position in A", "Source 2D points in coordinate system A"))
        , d_position_B(_init("Position in B", "Corresponding 2D points in coordinate system B"))
        , d_transform(_init("Transform Matrix A->B", "Affine transform from A to B as vector"))
        , d_transform_format(_init("Transform Matrix", "Affine transform in classic matrix format"))
        , d_vector_out(_init("Std::Vector Output", "Transformed 2D points"))
    {
        addRequirementsConnected({&d_position_A, &d_position_B});
        addInputModification({&d_position_A, &d_position_B});
    }

protected:
    //-----------------------------------------------------------------
    // Exécuté à chaque signal ou validation
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification*) override {
        execute_transform();
    }

    void on_validation(core::TaskEvent_TaskValidation *) override {
        execute_transform();
    }

private:
    void execute_transform() {
        const auto &position_A = d_position_A.getValue();
        const auto &position_B = d_position_B.getValue();

        if (position_A.size() != position_B.size() || position_A.empty())
            return;

        Eigen::MatrixXd A(3, position_A.size());
        Eigen::MatrixXd B(3, position_A.size());
        for (size_t i = 0; i < position_A.size(); ++i) {
            A(0, i) = position_A[i][0]; A(1, i) = position_A[i][1]; A(2, i) = 1;
            B(0, i) = position_B[i][0]; B(1, i) = position_B[i][1]; B(2, i) = 1;
        }

        Eigen::CompleteOrthogonalDecomposition<Eigen::MatrixXd> cod(A);
        if (cod.rank() == std::min(A.rows(), A.cols())) {
            Eigen::MatrixXd A_pseudo = cod.pseudoInverse();
            Eigen::MatrixXd transpose = B * A_pseudo;

            if (d_transform.isConnected()) {
                std::vector<double> vec(transpose.data(), transpose.data() + transpose.size());
                d_transform.setValue(vec);
            }

            if (d_vector_out.isConnected()) {
                std::vector<Vec2i> vec_marker(position_A.size());
                for (size_t i = 0; i < position_A.size(); ++i) {
                    vec_marker[i][0] = static_cast<int>(A(0,i)*transpose(0,0) + A(1,i)*transpose(0,1) + A(2,i)*transpose(0,2));
                    vec_marker[i][1] = static_cast<int>(A(0,i)*transpose(1,0) + A(1,i)*transpose(1,1) + A(2,i)*transpose(1,2));
                }
                d_vector_out.setValue(vec_marker);
            }

            if (d_transform_format.isConnected()) {
                cv::Mat transformationMatrix;
                cv::eigen2cv(transpose, transformationMatrix);
                image::ProjectionMatrixData &projection_matrix = d_transform_format.beginEdit();
                Mat3x4d matrix;
                for (int r = 0; r < 3; ++r)
                    for (int c = 0; c < 4; ++c)
                        matrix(r, c) = transformationMatrix.at<double>(r, c);
                projection_matrix = matrix;
                d_transform_format.endEdit();
            }
        }
    }
};

} // namespace assist::opencv::LiverMarkerTracker
