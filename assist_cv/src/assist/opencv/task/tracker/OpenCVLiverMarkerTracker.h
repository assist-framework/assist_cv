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


class OpenCVLiverMarkerTracker : public BaseOpenCVTracker {
public:

    SignalIn<TaskEvent_Any> d_scheduler;
    core::Params<int> d_cameraId;

    core::DataLinkIn<OpenCVImageData> d_image_in;

    core::Params<Vec2d> d_windows_area;
    core::Params<double> d_windows_size;
    core::Params<Vec2d> d_windows_intensity;
    core::Params<std::vector<int>> d_index;


    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkOut<OpenCVImageData> d_image_out_inverted;
    core::DataLinkOut<OpenCVImageData> d_image_out_gradient;
    core::DataLinkOut<OpenCVImageData> d_image_out_matching;
    core::DataLinkOut<OpenCVImageData> d_image_out_template;
    core::DataLinkOut<int> d_number_of_markers;


    core::DataLinkIn<std::vector<Vec2i>> d_manual_markers;


    /*!
     * \fn OpenCVCropImage()
     * \brief Basic constructor
     *
     */
    OpenCVLiverMarkerTracker()
        : d_scheduler(initSignal(&d_scheduler, "scheduler", "Scheduler"))
        , d_cameraId(initParams(&d_cameraId, 0, "cameraID", "this"))
        , d_image_in(initLink(&d_image_in,"imageIn", "Image input"))
        , d_windows_area(initParams(&d_windows_area, "Area", "Min and max of area of the markers that will be targeting"))
        , d_windows_size(initParams(&d_windows_size, "Size", "Max of size of the markers that will be targeting"))
        , d_windows_intensity(initParams(&d_windows_intensity, "Intensity", "Min and max of the intensity for the markers"))
        , d_index(initParams(&d_index, "Index", "Index of the markers that will be sitch"))
        , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
        , d_image_out_inverted(initLink(&d_image_out_inverted,"imageOutInverted", "Image output inverted"))
        , d_image_out_gradient(initLink(&d_image_out_gradient,"imageOutGradient", "Image output gradient"))
        , d_image_out_matching(initLink(&d_image_out_matching,"imageOutMatching", "Image output Matching"))
        , d_image_out_template(initLink(&d_image_out_template,"imageOutTemplate", "Image output Template"))
        , d_number_of_markers(initLink(&d_number_of_markers, "Number of markers", "Number of markers"))
        , d_manual_markers(initLink(&d_manual_markers, "Manual markers", "Manual markers"))
    {

        installTask("execute",std::bind(&OpenCVLiverMarkerTracker::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_image_out_inverted,&d_image_out_gradient,
                                                                          &d_image_out_matching,&d_image_out_template}))
                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
    }


    void drawRectangle(OpenCVImageData & image, std::vector<cv::Point> points, unsigned recSize){
        for (unsigned i = 0; i < points.size(); i++){

            // top left and bottom Right of the square to draw
            cv::Point topLeft(points[i].x -  recSize / 2, points[i].y - recSize / 2);
            cv::Point bottomRight(points[i].x + recSize / 2, points[i].y + recSize / 2);

            // Draw the square
            rectangle(image.asCVMat(),topLeft, bottomRight, cv::Scalar(0,0,255),2,8,0);
        }
    }


    void execute(core::TaskEvent *){

        if (!d_image_in.getValue().asCVMat().empty()){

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


            std::vector<cv::Mat> templateMarkersList;

            // Process each keypoint
            for (const auto& keypoint : markersPoints) {
                // Calculate the top-left corner of the rectangle
                int offsetX = std::max(keypoint.x - 15, 0);
                int offsetY = std::max(keypoint.y - 15, 0);

                // Ensure the sub-image doesn't exceed image boundaries
                if ( (offsetX + 30 > bwnImage.cols) || (offsetY + 30  > bwnImage.rows)) {
                    std::cout << "Sub-image at keypoint (" << keypoint.x << ", " << keypoint.y
                              << ") goes out of bounds and will be skipped." << std::endl
                              << "Image size:" << bwnImage.cols  << "  " << bwnImage.rows
                              << std::endl;
                    continue;
                }

                // Define the rectangle for the ROI
                cv::Rect roi(offsetX, offsetY, 30, 30);

                // Extract the sub-image from the original image
                cv::Mat subImage = bwnImage(roi);

                //copy to template
                templateMarkersList.push_back(subImage);

                // Place the sub-image into the black image
                subImage.copyTo(blackImage(roi));
            }

            // Display the black image with sub-images
            OpenCVImageData & d_BlackImage = d_image_out_template.beginEdit();
            d_BlackImage.asCVMat() = blackImage;
            d_image_out_template.endEdit();


            float Threshold = 0.5;// How much percentage the Template should Present in the Range: 0.0 to 1.0
            float Closeness = 50;// How much close Two Templates can be Range: 0-100


            cv::Mat matchingImageMat;
            bwnImage.copyTo(matchingImageMat);


            //Matching templates with markers on gradiant Image
            for (size_t j = 0; j < templateMarkersList.size(); j++)
            {
                std::vector<cv::Point2f> List_Matches;
                NMultipleTemplateMatching(bwnImage,templateMarkersList[j],Threshold,Closeness, List_Matches);

                for (size_t i = 0; i < List_Matches.size(); i++)
                {
                    rectangle(matchingImageMat,List_Matches[i],
                          cv::Point(List_Matches[i].x + templateMarkersList[0].cols, List_Matches[i].y + templateMarkersList[0].rows),
                          cv::Scalar(0,0,255), 2);
                }
            }

            //Write to image to show matching
            OpenCVImageData & matchingImage = d_image_out_matching.beginEdit();
            matchingImage.asCVMat() = matchingImageMat;
            d_image_out_matching.endEdit();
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

    bool NMultipleTemplateMatching(cv::Mat Img_Input,cv:: Mat Img_Template,float Threshold,float Closeness, std::vector<cv::Point2f> &List_Matches)
    {
        cv::Mat Img_Result;
        cv::Size Size_Template= Img_Template.size();
        cv::Size Size_TemplateCloseRadius((Size_Template.width/2)* Closeness,(Size_Template.height/2)* Closeness);

        matchTemplate(Img_Input, Img_Template, Img_Result,  cv::TM_CCOEFF_NORMED);
        threshold(Img_Result, Img_Result, Threshold, 1.0, cv::THRESH_TOZERO);
        while (true)
        {
            double minval, maxval ;
            cv::Point minloc, maxloc;
            minMaxLoc(Img_Result, &minval, &maxval, &minloc, &maxloc);

            if (maxval >= Threshold)
            {
                List_Matches.push_back(maxloc);
                rectangle(Img_Result,cv::Point2f(maxloc.x-Size_TemplateCloseRadius.width,maxloc.y-Size_TemplateCloseRadius.height),
                          cv::Point2f(maxloc.x+Size_TemplateCloseRadius.width,maxloc.y+Size_TemplateCloseRadius.height),cv::Scalar(0),-1);
            }
            else
                break;
        }
        return true;
    }


private :

    std::vector<cv::Point> centre;
    std::vector<int> index_list;

};
}

