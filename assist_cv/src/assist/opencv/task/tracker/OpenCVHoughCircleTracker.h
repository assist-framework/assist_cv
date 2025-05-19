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
#include <chrono>

#include <assist/opencv/task/BaseOpenCVTracker.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

#include <assist/core/components/RTScheduler.h>

#include <assist/utils/data/Button.h>


namespace assist::opencv::LiverMarkerTracker {


class OpenCVHoughCircleTracker : public BaseOpenCVTracker {
public:
    Params<double> f_distpoint;
    Params<double> f_cany;
    Params<double> f_center;
    Params<double> f_minradius;
    Params<double> f_maxradius;

    DataLinkIn<OpenCVImageData> d_image_in ;
    DataLinkOut<OpenCVImageData> d_imageout;

    OpenCVHoughCircleTracker()
        : f_distpoint(initParams(&f_distpoint, (double) 1.0, "distpoint", "Minimum distance between detected centers"))
        , f_cany(initParams(&f_cany, 200.0, "cany", "Upper threshold for the internal Canny edge detector"))
        , f_center(initParams(&f_center, 100.0, "center", "Threshold for center detection."))
        , f_minradius(initParams(&f_minradius, 1.0, "minradius", "Minimum radio to be detected. If unknown, put 1.0 as default."))
        , f_maxradius(initParams(&f_maxradius, 10.0, "maxradius", "Maximum radius to be detected. If unknown, put 10.0 as default"))
        , d_image_in (initLink(&d_image_in,"image", "image on which circles shoud be tracked"))
        , d_imageout (initLink(&d_imageout,"circimg", "image with hough circles on it"))
    {
        m_localTask = installTask("execute",std::bind(&OpenCVHoughCircleTracker::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_imageout,&d_image_in,&d_out}))
                .addInputs(core::TaskInput_OnModification::create({&d_image_in}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        auto callback = [this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        };

        f_distpoint.addCallback(callback);
        f_cany.addCallback(callback);
        f_center.addCallback(callback);
        f_minradius.addCallback(callback);
        f_maxradius.addCallback(callback);

    }

    void execute (core::TaskEvent *) {
        const cv::Mat imageFrom = d_image_in.getValue().asCVMat();
        std::vector<Vec2i> & vec_out = d_out.beginEdit();
        vec_out.clear();
        track(imageFrom, vec_out);
        d_out.endEdit();
    }

    void track(const cv::Mat & imageFrom, std::vector<Vector2> & out) {
        // find the contours in both the loaded image and the canny filtered image
        if(not imageFrom.empty()){ //In case if you reload a file with this class executing, the first image would be empty and would crash the .flow
            cv::Mat imageDest;
            copyToGray(imageFrom,imageDest);
            cv::GaussianBlur(imageDest, imageDest, cv::Size(9, 9), 2, 2);

            cv::vector<cv::Vec3f> circles;
            // Apply the Hough Transform to find the circles
            cv::HoughCircles(
                        imageDest, circles,
                        cv::HOUGH_GRADIENT, 2,
                        f_distpoint.getValue(),
                        f_cany.getValue(),
                        f_center.getValue(),
                        f_minradius.getValue(),
                        f_maxradius.getValue()
                        );

            for( size_t i = 0; i < circles.size(); i++ ) {
                out.push_back(Vector2(circles[i][0], circles[i][1]));
            }

            //            // draw houghcircles
            cv::Mat & src = d_imageout.beginEdit().asCVMat();
            src = imageDest.clone() ;
            for( size_t i = 0; i < circles.size(); i++ ) {
                cv::Vec3i c = circles[i];
                cv::Point center = cv::Point(c[0], c[1]);
                // circle center
                cv::circle( src, center, 1, cv::Scalar(0,100,100), 3, cv::LINE_AA);
                // circle outline
                int radius = c[2];
                cv::circle( src, center, radius, cv::Scalar(255,0,255), 3, cv::LINE_AA);
            }

            d_imageout.endEdit();
        }
    }
private:
    core::LocalTask::SPtr m_localTask;
};
}

