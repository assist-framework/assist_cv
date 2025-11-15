#ifdef NOINPUT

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
#include "opencv2/core.hpp"
#include "opencv2/highgui.hpp"
#include <string>

#include <assist/core/ObjectFactory.h>
#include <assist/core/components/RTScheduler.h>

namespace assist::opencv::LiverMarkerTracker {


class OpenCVLiverMarkerTracker : public BaseOpenCVTracker {
public:

    SignalIn<TaskEvent_Any> d_scheduler;
    core::Params<int> d_cameraId;

    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkIn<OpenCVImageData> d_image_in_track;
    //    core::DataLinkIn<OpenCVImageData> d_image_in_template;

    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkOut<OpenCVImageData> d_image_out_inverted;
    core::DataLinkOut<OpenCVImageData> d_image_out_gradient;
    core::DataLinkOut<OpenCVImageData> d_image_out_matching;
    core::DataLinkOut<OpenCVImageData> d_image_out_template;
    core::DataLinkOut<int> d_number_of_markers;


    core::DataLinkIn<std::vector<Vec2i>> d_manual_markers;
    core::DataLinkOut<std::vector<Vec2i>> d_detected_markers;

    core::Params<int> d_template_size;
    core::Params<int> d_template_matching_size;
    /*!
     * \fn OpenCVCropImage()
     * \brief Basic constructor
     *
     */
    OpenCVLiverMarkerTracker()
        : d_scheduler(initSignal(&d_scheduler, "scheduler", "Scheduler"))
        , d_cameraId(initParams(&d_cameraId, 0, "cameraID", "this"))
        , d_image_in(initLink(&d_image_in,  "imageIn", "Image input"))
        , d_image_in_track(initLink(&d_image_in_track,"imageInTrack", "Image input to track"))
        , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
        , d_image_out_inverted(initLink(&d_image_out_inverted,"imageOutInverted", "Image output inverted"))
        , d_image_out_gradient(initLink(&d_image_out_gradient,"imageOutGradient", "Image output gradient"))
        , d_image_out_matching(initLink(&d_image_out_matching,"imageOutMatching", "Image output Matching"))
        , d_image_out_template(initLink(&d_image_out_template,"imageOutTemplate", "Image output Template"))
        , d_number_of_markers(initLink(&d_number_of_markers, "Number of markers", "Number of markers"))
        , d_manual_markers(initLink(&d_manual_markers, "Manual markers", "Manual markers"))
        , d_detected_markers(initLink(&d_detected_markers, "detected markers", "Detected markers"))
        , d_template_size(initParams(&d_template_size, 20, "template_size", "templatesize"))
        , d_template_matching_size(initParams(&d_template_matching_size, 50, "template_matching_size", "search window"))
    {

        installTask("tracking",std::bind(&OpenCVLiverMarkerTracker::tracking,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in_track,&d_image_out_matching,
                                                                          &d_manual_markers,&d_detected_markers,&d_image_out_gradient}))
                //                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnModification::create({&d_image_in_track}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        installTask("extractor",std::bind(&OpenCVLiverMarkerTracker::templateExtractor,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_image_out_inverted,&d_image_out_gradient,
                                                                          &d_image_out_template, &d_manual_markers}))
                .addInputs(core::TaskInput_OnModification::create({&d_image_in}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        installTask("drawer",std::bind(&OpenCVLiverMarkerTracker::draweMarkersOnImage,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in, &d_manual_markers, &d_image_out}))
                .addInputs(core::TaskInput_OnModification::create({&d_image_in}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        templateMarkersList.clear();
        m_template_size = d_template_size.getValue();
        m_template_matching_size = d_template_matching_size.getValue();
    }


    void drawRectangle(OpenCVImageData & image, std::vector<cv::Point> points, unsigned recSize){
        for (unsigned i = 0; i < points.size(); i++){

            // top left and bottom Right of the square to draw
            cv::Point topLeft(points[i].x -  recSize / 2, points[i].y - recSize / 2);
            cv::Point bottomRight(points[i].x + recSize / 2, points[i].y + recSize / 2);

            // Draw the square
            rectangle(image.asCVMat(),topLeft, bottomRight, cv::Scalar(0,0,255),2,8,0);

//            CV_EXPORTS_W void putText( InputOutputArray img, const String& text, Point org,
//                                     int fontFace, double fontScale, Scalar color,
//                                     int thickness = 1, int lineType = LINE_8,
//                                     bool bottomLeftOrigin = false );
            cv::putText(image.asCVMat(), std::to_string(i),points[i], cv::FONT_HERSHEY_DUPLEX,
                        1.0,
                        CV_RGB(118, 185, 0), //font color
                        2);
        }
    }

      void draweMarkersOnImage(core::TaskEvent *){
//          OpenCVImageData & imageOut = d_image_out.getValue();
          std::vector<cv::Point> markersPoints;
          std::vector<Vec2i> markers = d_manual_markers.getValue();
          for (unsigned i = 0; i < d_manual_markers.getValue().size(); i++)
              markersPoints.push_back(cv::Point(markers[i][0],markers[i][1]));
          OpenCVImageData imageOut = d_image_in.getValue();

          drawRectangle(imageOut,markersPoints,20);

          d_image_out.beginEdit();
          d_image_out.setValue(imageOut);
          d_image_out.endEdit();

      }



    void templateExtractor(core::TaskEvent *){
        if (!d_image_in.getValue().asCVMat().empty()){

            //Clear template list, avoid appending
            templateMarkersList.clear();

            //Invert Xray Image
            OpenCVImageData & imageOutInverted = d_image_out_inverted.beginEdit();
            cv::Mat inverted;

            inverted = 255 - d_image_in.getValue().asCVMat();
            imageOutInverted.asCVMat() = inverted;
            d_image_out_inverted.endEdit();


            //Do gradient on Image
            cv::Mat grad, bwnImage;
            if (!d_image_in.getValue().asCVMat().empty()){
                grad = applyScharr(d_image_in.getValue().asCVMat());
                cv::bitwise_not(grad,bwnImage);
            }
            OpenCVImageData & d_ImageGradient = d_image_out_gradient.beginEdit();
            d_ImageGradient.asCVMat() = bwnImage;
            d_image_out_gradient.endEdit();


            //get Manual makers, put to list of points.
            cv::Mat blackImage = cv::Mat::zeros(d_image_in.getValue().asCVMat().size(), d_image_in.getValue().asCVMat().type());
            std::vector<cv::Point> markersPoints;
            std::vector<Vec2i> markers = d_manual_markers.getValue();
            for (unsigned i = 0; i < d_manual_markers.getValue().size(); i++)
                markersPoints.push_back(cv::Point(markers[i][0],markers[i][1]));


            // Process each keypoint
            for (const auto& keypoint : markersPoints) {
                // Calculate the top-left corner of the rectangle
                int offsetX = std::max(keypoint.x - m_template_size / 2, 0);
                int offsetY = std::max(keypoint.y - m_template_size / 2, 0);

                // Ensure the sub-image doesn't exceed image boundaries
                if ( (offsetX + m_template_size > bwnImage.cols) || (offsetY + m_template_size > bwnImage.rows)) {
                    std::cout << "Sub-image at keypoint (" << keypoint.x << ", " << keypoint.y
                              << ") goes out of bounds and will be skipped." << std::endl
                              << "Image size:" << bwnImage.cols  << "  " << bwnImage.rows
                              << std::endl;
                    continue;
                }

                // Define the rectangle for the ROI
                cv::Rect roi(offsetX, offsetY, m_template_size * 2, m_template_size * 2);

                // Extract the sub-image from the original image
                cv::Mat subImage = bwnImage(roi);

                //copy to template
                templateMarkersList.push_back(subImage);

                // Place the sub-image into the black image
                subImage.copyTo(blackImage(roi));
            }

            OpenCVImageData & d_BlackImage = d_image_out_template.beginEdit();
            d_BlackImage.asCVMat() = blackImage;
            d_image_out_template.endEdit();
            //            d_number_of_markers.setValue(templateMarkersList.size());
        }

    }

    virtual void execute(core::TaskEvent *){

        if (!d_image_in_track.getValue().asCVMat().empty() && !d_image_out_gradient.getValue().empty()){

            cv::Mat firstGrayImage = d_image_out_gradient.getValue().asCVMat();
            //Do gradient on Image
            cv::Mat grad, bwnImage;
            if (!d_image_in_track.getValue().asCVMat().empty()){
                grad = applyScharr(d_image_in_track.getValue().asCVMat());
                cv::bitwise_not(grad,bwnImage);
            }

//            float Threshold = 0.1;// How much percentage the Template should Present in the Range: 0.0 to 1.0
//            float Closeness = 20;// How much close Two Templates can be Range: 0-100


            cv::Mat matchingImageMat;
            bwnImage.copyTo(matchingImageMat);

            std::vector<cv::Point> markersPoints;
            std::vector<Vec2i> markers = d_manual_markers.getValue();
            for (unsigned i = 0; i < d_manual_markers.getValue().size(); i++)
                markersPoints.push_back(cv::Point(markers[i][0],markers[i][1]));

            //            std::cout << "Markers Points Size:" << markersPoints.size() << std::endl;
            //Matching templates with markers on gradiant Image
            std::vector<cv::Point2f> List_Matches;
            //            std::cout << " templateMarkersList.size: " <<  templateMarkersList.size() << std::endl;
            for (size_t j = 4; j < 4 ; j++)
            {

                NMultipleMatching(firstGrayImage, matchingImageMat, List_Matches, markersPoints[j], m_template_size);

            }


            std::vector<Vec2i> & detectedMarkers = d_detected_markers.beginEdit();
            detectedMarkers.clear();

            for (size_t i = 0; i < List_Matches.size(); i++)
            {
                rectangle(matchingImageMat,List_Matches[i],
                          cv::Point(List_Matches[i].x + templateMarkersList[0].cols, List_Matches[i].y + templateMarkersList[0].rows),
                        cv::Scalar(0,0,255), 2);
                detectedMarkers.push_back(Vec2i(List_Matches[i].x,List_Matches[i].y));
            }

            d_number_of_markers.setValue(List_Matches.size());
            d_detected_markers.endEdit();



            //Write to image to show matching
//            OpenCVImageData & matchingImage = d_image_out_matching.beginEdit();
//            matchingImage.asCVMat() = matchingImageMat;
//            d_image_out_matching.endEdit();
        }

    }


    void tracking(core::TaskEvent *){

        if (!d_image_in_track.getValue().asCVMat().empty() && !d_image_out_gradient.getValue().empty()){

            cv::Mat firstGrayImage = d_image_out_gradient.getValue().asCVMat();
            //Do gradient on Image
            cv::Mat grad, bwnImage;
            if (!d_image_in_track.getValue().asCVMat().empty()){
                grad = applyScharr(d_image_in_track.getValue().asCVMat());
                cv::bitwise_not(grad,bwnImage);
            }

            float Threshold = 0.1;// How much percentage the Template should Present in the Range: 0.0 to 1.0
//            float Closeness = 20;// How much close Two Templates can be Range: 0-100


            cv::Mat matchingImageMat;
            bwnImage.copyTo(matchingImageMat);

            std::vector<cv::Point> markersPoints;
            std::vector<Vec2i> markers = d_manual_markers.getValue();
            for (unsigned i = 0; i < d_manual_markers.getValue().size(); i++)
                markersPoints.push_back(cv::Point(markers[i][0],markers[i][1]));

            //            std::cout << "Markers Points Size:" << markersPoints.size() << std::endl;
            //Matching templates with markers on gradiant Image
            std::vector<cv::Point2f> List_Matches;
            //            std::cout << " templateMarkersList.size: " <<  templateMarkersList.size() << std::endl;
            for (size_t j = 3; j < 4 ; j++)
            {

                NMultipleMatching(firstGrayImage, matchingImageMat, List_Matches, markersPoints[j], m_template_size);

            }


            std::vector<Vec2i> & detectedMarkers = d_detected_markers.beginEdit();
            detectedMarkers.clear();

            for (size_t i = 0; i < List_Matches.size(); i++)
            {
                rectangle(matchingImageMat,List_Matches[i],
                          cv::Point(List_Matches[i].x + templateMarkersList[0].cols, List_Matches[i].y + templateMarkersList[0].rows),
                        cv::Scalar(0,0,255), 2);
                detectedMarkers.push_back(Vec2i(List_Matches[i].x,List_Matches[i].y));
            }

            d_number_of_markers.setValue(List_Matches.size());
            d_detected_markers.endEdit();



            //Write to image to show matching
//            OpenCVImageData & matchingImage = d_image_out_matching.beginEdit();
//            matchingImage.asCVMat() = matchingImageMat;
//            d_image_out_matching.endEdit();
        }

    }



    cv::Mat applyScharr(const cv::Mat &gray) {
        if (gray.empty()) {
            std::cout << "Input image is empty" << std::endl;
            return cv::Mat();  // Return an empty Mat on failure
        }

        cv::Mat grad_x, grad_y;
        cv::Mat abs_grad_x, abs_grad_y, grad;

        // Apply Scharr function
        cv::Scharr(gray, grad_x, CV_16S, 1, 0);
        cv::Scharr(gray, grad_y, CV_16S, 0, 1);

        // Converting back to CV_8U
        cv::convertScaleAbs(grad_x, abs_grad_x);
        cv::convertScaleAbs(grad_y, abs_grad_y);

        // Total Gradient (approximate)
        cv::addWeighted(abs_grad_x, 0.5, abs_grad_y, 0.5, 0, grad);

        return grad;
    }


    /*Img_Input: Image of the first frame
     *Img_Frame: Image of the current fame
     */
    void NMultipleMatching(cv::Mat Img_Input, cv::Mat Img_Frame, std::vector<cv::Point2f> &List_Matches,
                      cv::Point template_original_location, int template_match_size)
    {

        if (Old_Frame.empty()){
            //            std::cout << "First Frame" << endl;
            Img_Input.copyTo(Old_Frame);
        }
        else{
            //            std::cout << "Old Frame" << endl;
        }
        int half_size = template_match_size / 2;

        //corner up left
        int x_start = std::max(template_original_location.x - half_size, 0);
        int y_start = std::max(template_original_location.y - half_size, 0);
        //corner bootm right
        int x_end = std::min(template_original_location.x + half_size, Img_Input.cols);
        int y_end = std::min(template_original_location.y + half_size, Img_Input.rows);

        //        std::cout << "(" <<x_start << ", " << y_start << ") - (" << x_end << ", " << y_end << ")" << std::endl;

        int roi_width = std::min(x_end - x_start, template_match_size);
        int roi_height = std::min(y_end - y_start, template_match_size);


        cv::Rect roi(x_start, y_start, roi_width, roi_height);
        cv::Mat Img_ROI = Img_Input(roi);

        // Parameters for goodFeaturesToTrack
        std::vector<cv::Point2f> points;
        cv::goodFeaturesToTrack(Img_Input, points, 30, 0.2, 2, cv::Mat(), 7);

        //        std::cout << "Features points size:" << points.size() << std::endl;
        // Filter the detected points to find one within the bounding box
        cv::Point2f selected_point(-1, -1);
        for (const auto& point : points) {
            if (point.x <= x_end && point.x >= x_start && point.y <= y_end && point.y >= y_start) {
                selected_point = point;
//                std::cout << "First points seleted" << "(" << selected_point.x << "," << selected_point.y << ")" << std::endl;
                break;
            }
            else{
                //std::cout << "Point not seleted " << "(" << point.x << "," << point.y << ")" << std::endl;
            }
        }

        // If a point is found, we start tracking
        if (selected_point.x != -1 && selected_point.y != -1) {
            std::vector<cv::Point2f> p0 = {selected_point};
            cv::Mat mask = cv::Mat::zeros(Img_Frame.size(), Img_Frame.type());

            std::vector<cv::Point2f> p1;
            std::vector<uchar> st;
            std::vector<float> err;

            if (!p0.empty()) {
                // Calculate optical flow
                cv::calcOpticalFlowPyrLK(Old_Frame, Img_Frame, p0, p1, st, err);

                std::vector<cv::Point2f> good_new, good_old;
                for (size_t i = 0; i < p1.size(); i++) {
                    if (st[i] == 1) {
                        good_new.push_back(p1[i]);
                        good_old.push_back(p0[i]);
                    }
                }

                if (!good_new.empty()) {
                    // Draw the tracks
                    for (size_t i = 0; i < good_new.size(); i++) {
                        cv::line(mask, good_new[i], good_old[i], cv::Scalar(0, 255, 0), 2);
                        cv::circle(Img_Frame, good_new[i], 5, cv::Scalar(0, 255, 0), -1);
                    }

                    // Overlay the current frame and mask
                    cv::Mat img = Img_Frame + mask;

                    // Show the frame with tracking
                    OpenCVImageData & imgOut = d_image_out_matching.beginEdit();
                    imgOut.asCVMat() = img;
                    d_image_out_matching.endEdit();
                }
                Old_Frame = Img_Frame.clone();
                p0 = good_new;
            }
        } else {
            std::cout << "No point found inside the ROI." << std::endl;
        }

    }


    bool NMultipleTemplateMatching(cv::Mat Img_Input, cv::Mat Img_Template, std::vector<cv::Point2f> &List_Matches,
                                   cv::Point template_original_location, int template_match_size)
    {
        int half_size = template_match_size / 2;
        int x_start = std::max(template_original_location.x - half_size, 0);
        int y_start = std::max(template_original_location.y - half_size, 0);
        int x_end = std::min(template_original_location.x + half_size, Img_Input.cols);
        int y_end = std::min(template_original_location.y + half_size, Img_Input.rows);

        int roi_width = std::min(x_end - x_start, template_match_size);
        int roi_height = std::min(y_end - y_start, template_match_size);

        if (roi_width < Img_Template.cols || roi_height < Img_Template.rows) {
            //            std::cout << "ROI too small for template." << std::endl;
            return false; // ROI is too small for the template
        }

        cv::Rect roi(x_start, y_start, roi_width, roi_height);
        cv::Mat Img_ROI = Img_Input(roi);

        // Initialize ORB detector
        int nfeatures = 10;
        auto detector = cv::ORB::create(nfeatures);

        std::vector<cv::KeyPoint> keypoints_object, keypoints_scene;
        cv::Mat descriptors_object, descriptors_scene;

        // Detect keypoints and compute descriptors
        detector->detectAndCompute(Img_Template, cv::noArray(), keypoints_object, descriptors_object);
        detector->detectAndCompute(Img_ROI, cv::noArray(), keypoints_scene, descriptors_scene);

        // Output descriptors for debugging
        //        std::cout << "(Template): " << Img_Template <<  std::endl;
        std::cout << "Descriptors Object (Template): " << descriptors_object << std::endl;
        //        std::cout << "Descriptors Scene (ROI): " << descriptors_scene << std::endl;

        // Matching descriptor vectors using BF matcher with Hamming distance
        cv::BFMatcher matcher(cv::NORM_HAMMING);
        std::vector<cv::DMatch> matches;
        matcher.match(descriptors_object, descriptors_scene, matches);
        //        std::cout << "Number of matches: " << matches.size() << std::endl;

        double max_dist = 0;
        double min_dist = 100;

        // Calculation of max and min distances between keypoints
        for (int i = 0; i < descriptors_object.rows; i++) {
            double dist = matches[i].distance;
            if (dist < min_dist) min_dist = dist;
            if (dist > max_dist) max_dist = dist;

            std::cout << "Distance[" << i << "]: " << dist << std::endl;
        }

        std::vector<cv::DMatch> good_matches;

        // Draw only "good" matches (i.e., whose distance is less than 2*min_dist)
        for (int i = 0; i < descriptors_object.rows; i++) {
            if (matches[i].distance < 2 * min_dist) {
                good_matches.push_back(matches[i]);
            }
        }

        // Extract location of good matches
        for (auto& match : good_matches) {
            //-- Get the keypoints from the good matches
            cv::Point2f pt = keypoints_scene[match.trainIdx].pt;
            pt.x += x_start; // Correct for ROI offset
            pt.y += y_start;
            List_Matches.push_back(pt);
        }

        return !List_Matches.empty(); // Return true if matches were found
    }



    bool NMultipleTemplateMatching(cv::Mat Img_Input,
                                   const std::vector<cv::Mat>& Templates,
                                   const std::vector<cv::Point>& template_original_locations,
                                   std::vector<cv::Point2f>& List_Matches,
                                   int template_match_size,float Threshold, float Closeness)
    {
        //        if (Templates.size() != template_original_locations.size()) {
        //              std::cerr << "Error: The number of templates and template locations must match." << std::endl;
        //              return false;
        //          }

        for (size_t i = 0; i < Templates.size(); i++) {
            const auto& Img_Template = Templates[i];
            const auto& template_original_location = template_original_locations[i];

            // Ensure the template can fit within the proposed ROI
            if (template_match_size < Img_Template.cols || template_match_size < Img_Template.rows) {
                return false; // The requested match size is too small
            }

            // Define ROI centered at template_original_location with size template_match_size
            int half_size = template_match_size / 2;
            int x_start = std::max(template_original_location.x - half_size, 0);
            int y_start = std::max(template_original_location.y - half_size, 0);
            int x_end = std::min(template_original_location.x + half_size, Img_Input.cols);
            int y_end = std::min(template_original_location.y + half_size, Img_Input.rows);

            int roi_width = std::min(x_end - x_start, template_match_size);
            int roi_height = std::min(y_end - y_start, template_match_size);

            if (roi_width < Img_Template.cols || roi_height < Img_Template.rows) {
                return false; // ROI is too small for the template
            }

            cv::Rect roi(x_start, y_start, roi_width, roi_height);
            cv::Mat Img_ROI = Img_Input(roi); // Cropped image for focused matching

            cv::Mat Img_Result;
            matchTemplate(Img_ROI, Img_Template, Img_Result, cv::TM_CCOEFF_NORMED);
            threshold(Img_Result, Img_Result, Threshold, 1.0, cv::THRESH_TOZERO);

            double minval, maxval;
            cv::Point minloc, maxloc;
            minMaxLoc(Img_Result, &minval, &maxval, &minloc, &maxloc);

            if (maxval >= Threshold) {
                cv::Point match_location = cv::Point(maxloc.x + x_start, maxloc.y + y_start);
                cv::Point2f match_center(match_location.x + Img_Template.cols / 2.0, match_location.y + Img_Template.rows / 2.0);
                List_Matches.push_back(match_center); // Add center of the match to List_Matches

                // Optionally suppress the area around the found match to avoid rematching
                cv::rectangle(Img_Result,
                              cv::Point(maxloc.x - (Img_Template.cols / 2) * Closeness, maxloc.y - (Img_Template.rows / 2) * Closeness),
                              cv::Point(maxloc.x + (Img_Template.cols / 2) * Closeness, maxloc.y + (Img_Template.rows / 2) * Closeness),
                              cv::Scalar(0), cv::FILLED);
            }
        }
        return true; // Successful completion
    }



    bool NSingleTemplateMatching(cv::Mat Img_Input, cv::Mat Img_Template, std::vector<cv::Point2f> &List_Matches,
                                 cv::Point template_original_location, int template_match_size, double minCorrelationValue)
    {
        // Ensure the template can fit within the proposed ROI
        if (template_match_size < Img_Template.cols || template_match_size < Img_Template.rows) {
            return false; // The requested match size is too small
        }

        // Define ROI centered at template_original_location with size template_match_size
        int half_size = template_match_size / 2;
        int x_start = std::max(template_original_location.x - half_size, 0);
        int y_start = std::max(template_original_location.y - half_size, 0);
        int x_end = std::min(template_original_location.x + half_size, Img_Input.cols);
        int y_end = std::min(template_original_location.y + half_size, Img_Input.rows);

        int roi_width = std::min(x_end - x_start, template_match_size);
        int roi_height = std::min(y_end - y_start, template_match_size);

        if (roi_width < Img_Template.cols || roi_height < Img_Template.rows) {
            return false; // ROI is too small for the template
        }

        cv::Rect roi(x_start, y_start, roi_width, roi_height);
        cv::Mat Img_ROI = Img_Input(roi); // Cropped image for focused matching

        cv::Mat Img_Result;
        matchTemplate(Img_ROI, Img_Template, Img_Result, cv::TM_CCOEFF_NORMED);

        double minval, maxval;
        cv::Point minloc, maxloc;
        minMaxLoc(Img_Result, &minval, &maxval, &minloc, &maxloc);
        std::cout << "minval:" << minval << std::endl;
        std::cout << "maxval:" << maxval << std::endl;

        // Check if the highest correlation value is above the minimum correlation value
        if (maxval >= minCorrelationValue) {
            // Find the best match location
            cv::Point match_location = cv::Point(maxloc.x + x_start, maxloc.y + y_start);
            cv::Point2f match_center(match_location.x + Img_Template.cols / 2.0, match_location.y + Img_Template.rows / 2.0);
            List_Matches.push_back(match_center); // Add center of the best match to List_Matches
            return true; // Successful match found
        }

        return false; // No match found that meets the criteria
    }

private :

    std::vector<cv::Mat> templateMarkersList;
    int m_template_size;
    int m_template_matching_size;
    cv::Mat Old_Frame;
};
}

#endif
