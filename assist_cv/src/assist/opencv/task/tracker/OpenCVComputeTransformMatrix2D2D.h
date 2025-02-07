#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <chrono>

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>
#include <assist/core/components/RTScheduler.h>

#include <Eigen/Dense>

namespace assist::opencv::LiverMarkerTracker {

class OpenCVComputeTransformMatrix2D2D : public core::TaskNode {
public:

    core::DataLinkIn<std::vector<Vec2i> > d_position_A;
    core::DataLinkIn<std::vector<Vec2i> > d_position_B;
    core::DataLinkOut<std::vector<double>> d_transform;
    core::DataLinkOut<image::ProjectionMatrixData> d_transform_format;
    core::DataLinkOut<std::vector<Vec2i>> d_vector_out;

    /*!
     * \fn OpenCVComputeTransformMatrix2D2D()
     * \brief Basic constructor
     *
     */
    OpenCVComputeTransformMatrix2D2D()
        : d_position_A(initLink(&d_position_A,"Position in A", "2D position of points in referential A"))
        , d_position_B(initLink(&d_position_B,"Position in B", "2D position of points in referential B"))
        , d_transform(initLink(&d_transform,"Transform Matrix A->B", "Outpout of the transform matrix as std::vector format"))
        , d_transform_format(initLink(&d_transform_format,"Transform Matrix", "Outpout of the transform matrix in classic format"))
        , d_vector_out(initLink(&d_vector_out,"Std::Vector Output", "Image Output"))
    {

        installTask("execute",std::bind(&OpenCVComputeTransformMatrix2D2D::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_position_A,&d_position_B}))
        .addInputs(core::TaskInput_OnAnyEvent::create({&d_position_A}))
        .addInputs(core::TaskInput_OnAnyEvent::create({&d_position_B}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }

    void execute(core::TaskEvent *){
        std::vector position_A = d_position_A.getValue();
        std::vector position_B = d_position_B.getValue();

        Eigen::MatrixXd A(3, position_A.size());
        for (size_t i = 0; i < position_A.size(); ++i) {
            A(0, i) = position_A[i][0];
            A(1, i) = position_A[i][1];
            A(2, i) = 1;
        }
        Eigen::MatrixXd B(3, position_A.size());
        for (size_t i = 0; i < position_A.size(); ++i) {
            B(0, i) = position_B[i][0];
            B(1, i)= position_B[i][1];
            B(2, i) = 1;
        }

        Eigen::CompleteOrthogonalDecomposition<Eigen::MatrixXd> cod(A);
        int rank = cod.rank();
        int rows = A.rows();
        int cols = A.cols();
        bool is_pseudo_inversible = (rank == std::min(rows, cols));

        if (is_pseudo_inversible) {
            Eigen::MatrixXd A_pseudo = cod.pseudoInverse();
            Eigen::MatrixXd C =  A * A_pseudo;
            Eigen::MatrixXd transpose = B * A_pseudo;
//            std::cout << "Transformation matrix : " << std::endl << transpose << std::endl;
            std::vector<double> vec(transpose.data(), transpose.data() + transpose.size());
            cv::Mat transformationMatrix;
            cv::eigen2cv(transpose, transformationMatrix);
            if(d_transform.isConnected()){
                d_transform.setValue(vec);
            }
            if(d_vector_out.isConnected()){
                std::vector<Vec2i> vec_marker;
                vec_marker.resize(position_A.size());
                for(size_t i=0;i<position_A.size();i++){
                    double term1_0 = A(0,i) * transpose(0, 0);
                    double term2_0 = A(1,i) * transpose(0, 1);
                    double term3_0 = A(2,i) * transpose(0, 2);
                    double term1_1 = A(0,i) * transpose(1, 0);
                    double term2_1 = A(1,i) * transpose(1, 1);
                    double term3_1 = A(2,i) * transpose(1, 2);

                    vec_marker[i][0] = static_cast<int>(term1_0 + term2_0 + term3_0);
                    vec_marker[i][1] = static_cast<int>(term1_1 + term2_1 + term3_1);
                }
                d_vector_out.setValue(vec_marker);
            }
        }
    }
};
}

