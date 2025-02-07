#pragma once

#include <assist/core/type/Mat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>


#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/core/model/TaskPolicy.h>

namespace assist::opencv::calibration {

class OpenCV2D3DCalibrator : public core::TaskNode {
public:

	core::DataLinkIn<std::vector<Vector3> > d_markers3d;
	core::DataLinkIn<std::vector<Vec2i> > d_markers2d;
	core::DataLinkIn<image::IntrinsicMatrixData> d_intrinsicMatrix;
	core::DataLinkOut<image::ExtrinsicMatrixData> d_extrinsicMatrix;

    OpenCV2D3DCalibrator()
    : d_markers3d(initLink(&d_markers3d, "markers3D", "list of 3D points to match to 2D points"))
    , d_markers2d(initLink(&d_markers2d, "markers2D", "list of 2D points to match to 3D points"))
    , d_intrinsicMatrix(initLink(&d_intrinsicMatrix, "intrinsicMatrix", "camera matrix calibration"))
    , d_extrinsicMatrix(initLink(&d_extrinsicMatrix, "extrinsicMatrix", "view matrix"))
    {
        installTask("execute", std::bind(&OpenCV2D3DCalibrator::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_intrinsicMatrix,&d_markers2d,&d_markers3d}))
        .addInputs(core::TaskInput_OnModification::create({&d_markers3d,&d_markers2d,&d_intrinsicMatrix}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }



    void execute(core::TaskEvent *)
    {
        const std::vector<Vector3>& p3d = d_markers3d.getValue();
        const std::vector<Vec2i>& p2d = d_markers2d.getValue();

        if (p3d.empty()) return;
        if (p2d.empty()) return;

        if (p3d.size() != p2d.size() || p2d.size() < 6)
        {
            std::cerr << "Cannot calibrate with different size of 2D/3D points" << std::endl;
            return;
        }

        //        if (d_calibrationLinear.getValue()) calibrationLinear(p3d,p2d);
        //        else
        calibrationOpenCV(p3d, p2d);
    }

    void calibrationOpenCV(const std::vector<Vector3>& p3d, const std::vector<Vec2i>& p2d)
    {
        cv::vector<cv::Point3d> pos3d;
        cv::vector<cv::Point2d> pos2d;

        if (p3d.size() != p2d.size())
        {
            return;
        }

        unsigned nbpts = (unsigned)std::min(p3d.size(), p2d.size());
        if (nbpts == 0) return;

        if (d_intrinsicMatrix.getValue().getX0() == 0 || d_intrinsicMatrix.getValue().getY0() == 0) return;

        for (unsigned i = 0; i < nbpts; i++)
        {
            cv::Point3d outputPos3d(p3d[i][0], p3d[i][1], p3d[i][2]);
            pos3d.push_back(outputPos3d);
        }

        for (unsigned i = 0; i < nbpts; i++)
        {
            cv::Point2d outputPos2d(p2d[i][0], p2d[i][1]);
            pos2d.push_back(outputPos2d);
        }

        // model matrix based on img size
        cv::Mat cvCameraMatrix(3, 3, CV_64F);

        cvCameraMatrix = sofa2cv(d_intrinsicMatrix.getValue().getCameraMatrix());

        //        std::cout<< "pos3d :: " << pos3d << std::endl;
        //        std::cout<< "pos2d :: " << pos2d << std::endl;
        //        std::cout<< "cvCameraMatrix :: " << cvCameraMatrix << std::endl;

        cv::Mat rvec, tvec;
        //        cv::Mat rvec(4,4,CV_64F),tvec(1,3,CV_64F);
        //        cv::solvePnP(pos3d, pos2d, camMatrix, cv::Mat(1,4,CV_64F,0.0), rvec, tvec, false, CV_EPNP ); // use if opencv2

        cv::solvePnP(pos3d, pos2d, cvCameraMatrix, cv::Mat(1, 4, CV_64F, 0.0), rvec, tvec, false, cv::SOLVEPNP_EPNP);
        //        std::cout<< "rvec :: " << rvec << std::endl;
        //        std::cout<< "tvec :: " << tvec << std::endl;

        PoseData camera_pose(rvec, tvec);


        d_extrinsicMatrix.setValue(extrinsicsCV2GL(cvCameraMatrix, rvec, tvec));
    }

    //    bool calibrationLinear(const std::vector<Vector3> & /*p3d*/,const std::vector<Vector2> & /*p2d*/) {
    //        Mat3x4d & M
    //        cv::vector<cv::Point3d> pos3d;
    //        cv::vector<cv::Point2d> pos2d;
    //        remapVectors(p3d,p2d,pos3d,pos2d);
    //        unsigned nbpts = (unsigned) pos3d.size();
    //        if (nbpts == 0) return false;

    //        Eigen::MatrixXd B = Eigen::MatrixXd::Zero(2*nbpts,9);
    //        Eigen::MatrixXd C = Eigen::MatrixXd::Zero(2*nbpts,3);

    //        for (unsigned p=0;p<nbpts;p++) {
    //            B(p,0) = -pos3d[p].x;
    //            B(p,1) = -pos3d[p].y;
    //            B(p,2) = -pos3d[p].z;

    //            B(nbpts+p,3) = -pos3d[p].x;
    //            B(nbpts+p,4) = -pos3d[p].y;
    //            B(nbpts+p,5) = -pos3d[p].z;

    //            B(p,6) = -1;
    //            B(nbpts+p,7) = -1;

    //            B(p,8) = pos2d[p].x;
    //            B(nbpts+p,8) = pos2d[p].y;

    //            C(p,0) = pos2d[p].x * pos3d[p].x;
    //            C(p,1) = pos2d[p].x * pos3d[p].y;
    //            C(p,2) = pos2d[p].x * pos3d[p].z;

    //            C(nbpts+p,0) = pos2d[p].y * pos3d[p].x;
    //            C(nbpts+p,1) = pos2d[p].y * pos3d[p].y;
    //            C(nbpts+p,2) = pos2d[p].y * pos3d[p].z;
    //        }

    //        Eigen::MatrixXd BtBi = (B.transpose() * B).inverse();
    //        Eigen::MatrixXd BtC  = B.transpose() * C;
    //        Eigen::MatrixXd D = (C.transpose() * C) - (BtC.transpose() * BtBi * BtC);

    //        Eigen::EigenSolver<Eigen::Matrix3d> solver(D);
    //        Eigen::Matrix3d v = solver.pseudoEigenvectors();
    //        Eigen::Matrix3d e = solver.pseudoEigenvalueMatrix();

    //        //sort according to the eigen values
    //        Vec3i order;
    //        if (e(1,1)<e(2,2)) {
    //            if (e(0,0)<e(1,1)) order = Vec3i(0,1,2);
    //            else if (e(0,0)<e(2,2)) order = Vec3i(1,0,2);
    //            else order = Vec3i(1,2,0);
    //        } else {
    //            if (e(0,0)<e(2,2)) order = Vec3i(0,2,1);
    //            else if (e(0,0)<e(1,1)) order = Vec3i(2,0,1);
    //            else order = Vec3i(2,1,0);
    //        }

    //        Eigen::VectorXd x3(3);
    //        x3(0) = -v(0,order[0]);
    //        x3(1) = -v(1,order[0]);
    //        x3(2) = -v(2,order[0]);

    //        Eigen::MatrixXd A = BtBi * BtC;
    //        Eigen::VectorXd x9=-A * x3;

    //        M = Mat3x4d (
    //            RGBAColor(x9(0), x9(1), x9(2), x9(6)),
    //            RGBAColor(x9(3), x9(4), x9(5), x9(7)),
    //            RGBAColor(x3(0), x3(1), x3(2), x9(8))
    //        ) ;

    //        return true;
    //    }

};  // OpenCVProjectiveCalibrator

}
