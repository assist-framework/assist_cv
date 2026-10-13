#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv::LiverMarkerTracker {

/*!
 * \class OpenCVPrintMarkers
 * \brief Draws real and tracker marker points on an input image and outputs the annotated image.
 */
class OpenCVPrintMarkers : public core::SimpleTaskNode
                         , public core::TaskRequirement_Connected
                         , public core::TaskInput_OnModification
                         , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Overlay the positions of reference and tracked markers on an image for visual inspection.";
    }

    core::DataLinkIn<std::vector<Vec2i>> d_real_markers;
    core::DataLinkIn<std::vector<Vec2i>> d_tracker_markers;
    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkOut<OpenCVImageData> d_image_out;

    OpenCVPrintMarkers()
        : d_real_markers(_init("RealMarkers", "Reference marker positions in image pixel coordinates"))
        , d_tracker_markers(_init("TrackerMarkers", "Tracked marker positions in image pixel coordinates"))
        , d_image_in(_init("imageIn", "Input image from tracker"))
        , d_image_out(_init("imageOut", "Output image with drawn markers"))
    {
        addRequirementsConnected({&d_image_in, &d_image_out, &d_real_markers, &d_tracker_markers});
    }

    //-----------------------------------------------------------------
    // Exécuté à chaque modification des inputs
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification *) override {
        execute();
    }

    //-----------------------------------------------------------------
    // Validation = même comportement
    //-----------------------------------------------------------------
    void on_validation(core::TaskEvent_TaskValidation *) override {
        execute();
    }

private:
    void execute() {
        OpenCVImageData & image_out = d_image_out.beginEdit();
        cv::Mat mat_in = d_image_in.getValue().asCVMat();
        cv::Mat copy_mat;
        mat_in.copyTo(copy_mat);

        const auto & real_markers = d_real_markers.getValue();
        const auto & tracker_markers = d_tracker_markers.getValue();

        for (size_t i = 0; i < real_markers.size(); i++) {
            auto point = real_markers[i];
            drawStar(copy_mat, cv::Point(point[0], point[1]), 20, cv::Scalar(0, 0, 255), i);
        }
        for (size_t i = 0; i < tracker_markers.size(); i++) {
            auto point = tracker_markers[i];
            drawStar(copy_mat, cv::Point(point[0], point[1]), 20, cv::Scalar(255, 0, 0), i);
        }

        image_out.asCVMat() = copy_mat;
        d_image_out.endEdit();
    }

    void drawStar(cv::Mat & image, cv::Point center, int size, cv::Scalar color, int starNumber) {
        std::vector<cv::Point> points;
        for (int i = 0; i < 10; ++i) {
            double angle = i * CV_PI / 5.0;
            double radius = (i % 2 == 0) ? size : size / 2.5;
            points.push_back(center + cv::Point(cv::Point2f(radius * cos(angle), radius * sin(angle))));
        }
        for (int i = 0; i < 10; ++i) {
            cv::line(image, points[i], points[(i + 2) % 10], color, 2);
        }
        cv::putText(image, std::to_string(starNumber), center + cv::Point(50, 0), cv::FONT_HERSHEY_SIMPLEX, 1.0, color, 2);
    }
};

} // namespace assist::opencv::LiverMarkerTracker
