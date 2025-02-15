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

    //    core::DataLinkIn<utils::Button> d_button_launch;
    core::DataLinkIn<bool> d_button_launch;
    core::DataLinkIn<bool> d_button_validation;
    core::DataLinkIn<bool> d_button_reboot;
    core::DataLinkIn<utils::Button> d_button_next;
    core::DataLinkIn<utils::Button> d_button_deletion;
    core::DataLinkIn<utils::Button> d_button_index;

    core::DataLinkIn<OpenCVImageData> d_image_in;

    core::Params<Vec2d> d_windows_area;
    core::Params<double> d_windows_size;
    core::Params<Vec2d> d_windows_intensity;
    core::Params<std::vector<int>> d_index;


    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkOut<OpenCVImageData> d_image_simple_out;
    core::DataLinkOut<OpenCVImageData> d_image_threshold_out;
    core::DataLinkOut<OpenCVImageData> d_image_controus_out;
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

        , d_button_launch(initLink(&d_button_launch, "Launch Button", "Launch the tracking algorithm"))
        , d_button_validation(initLink(&d_button_validation, "Validation Button", "Validate your marker selection; no new markers can be added."))
        , d_button_reboot(initLink(&d_button_reboot, "Reset", "Reset list of markers"))
        , d_button_next(initLink(&d_button_next, "Next", "Move to the next marker"))
        , d_button_deletion(initLink(&d_button_deletion, "Delete", "Press when you want to delete a marker"))
        , d_button_index(initLink(&d_button_index, "Index", "Change the index of two markers"))

        , d_image_in(initLink(&d_image_in,"imageIn", "Image input"))

        , d_windows_area(initParams(&d_windows_area, "Area", "Min and max of area of the markers that will be targeting"))
        , d_windows_size(initParams(&d_windows_size, "Size", "Max of size of the markers that will be targeting"))
        , d_windows_intensity(initParams(&d_windows_intensity, "Intensity", "Min and max of the intensity for the markers"))
        , d_index(initParams(&d_index, "Index", "Index of the markers that will be sitch"))

        , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
        , d_image_simple_out(initLink(&d_image_simple_out,"imageSimpleOut", "Image output"))
        , d_image_threshold_out(initLink(&d_image_threshold_out,"threshold", "Image output"))
        , d_image_controus_out(initLink(&d_image_controus_out,"contours", "Image contours"))
        , d_number_of_markers(initLink(&d_number_of_markers, "Number of markers", "Number of markers"))

        , d_manual_markers(initLink(&d_manual_markers, "Manual markers", "Manual markers"))


        , initialisation(true)
    {
        //        launching_compte = 0;
        validation_compte = 0;
        next_compte = 0;
        deletion_compte = 0;
        indice_target = 0;
        index_compte = 0;
        reset_compte = 0;
        delete_marker = false;
        launching = false;
        validation = false;
        index = false;
        min = 1.5;  //pixel area of markers?
        max = 12.5;
        max_size = 100;
        lowThreshold = 250;
        highThreshold = 254;
        d_square_size = 5;


        installTask("execute",std::bind(&OpenCVLiverMarkerTracker::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in,&d_image_threshold_out,
                                                                          &d_number_of_markers,&d_image_controus_out,
                                                                          &d_manual_markers}))
                //                .addInputs(core::TaskInput_OnModification::create({&d_image_in,&d_windows_area}))
                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        installTask("launch",std::bind(&OpenCVLiverMarkerTracker::launch,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in,&d_button_launch}))
                //                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_launch}))
                .addInputs(core::TaskInput_OnModification::create({&d_button_launch}))
                ;

        installTask("bas",std::bind(&OpenCVLiverMarkerTracker::validate,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnModification::create({&d_button_validation}))

                ;

        installTask("reset",std::bind(&OpenCVLiverMarkerTracker::reset,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnModification::create({&d_button_reboot}))
                ;

        installTask("next",std::bind(&OpenCVLiverMarkerTracker::next,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_next}))
                ;
        installTask("deletion_marker",std::bind(&OpenCVLiverMarkerTracker::deletion_marker,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_deletion}))
                ;

        installTask("index_invert",std::bind(&OpenCVLiverMarkerTracker::index_invert,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_index}))
                ;
    }

    double findMinimumDistance(const cv::Point& point, const std::vector<cv::Point>& points, int index) {
        if(not points.empty()){
            double min = cv::norm(point - points[0]);
            for(unsigned i=0;i<points.size();i++){
                if(i!=index){
                    double dist = cv::norm(point - points[0]);
                    if(min>dist){
                        min = dist;
                    }
                }
            }
            return min;
        }
        else{
            return 1000;
        }
    }

    std::pair<bool, size_t> findElementIndex(const std::vector<int>& vec, int element) {
        auto it = std::find(vec.begin(), vec.end(), element);

        if (it != vec.end()) {
            return {true, std::distance(vec.begin(), it)};
        } else {
            return {false, static_cast<size_t>(-1)};
        }
    }

    int find_index(std::vector<int> list, int valeur){
        int n = list.size();
        for(int i=0;i<n;i++){
            if(valeur==list[i]){
                return(i);
            }
        }
        return(-1);
    }

    std::vector<int> findIndices(const std::vector<int>& index, int k) {
        std::vector<int> result;
        for (auto it = index.begin(); it != index.end(); ++it) {
            if (*it == k) {
                result.push_back(std::distance(index.begin(), it));
            }
        }
        return result;
    }

    void launch(core::TaskEvent *){
        launching = d_button_launch.getValue();
        if(d_button_launch.getValue())
            std::cout << "Launch of the tracker" << std::endl;
    }

    void validate(core::TaskEvent *){
        validation = d_button_validation.getValue();
        if(validation)
            std::cout << "Validation of the markers" << std::endl;
    }

    void reset(core::TaskEvent *){
        reset_compte = d_button_reboot.getValue();
        if(reset_compte){
            std::cout << "Reset of the markers" << std::endl;
            initialisation = true;
            validation = false;
            index_list.clear();
            centre.clear();
        }
    }

    void next(core::TaskEvent *){

        if(next_compte!=0){
            indice_target++;
        }
        else{
            next_compte++;
        }
    }

    void deletion_marker(core::TaskEvent *){
        if(deletion_compte != 0){
            delete_marker = true;
            std::cout << "Deletion of the Marker" << std::endl;
        }
        else{
            deletion_compte++;
        }
    }

    void index_invert(core::TaskEvent *){
        if(index_compte!=0){
            index = true;
            size_t n = index_list.size();
            std::vector<int> vec = d_index.getValue();
            if(n == vec.size()){
                std::cout << "Index list before swap : " << index_list <<std::endl;
                index_list = vec;
                std::cout << "Index list after swap : " << index_list <<std::endl;
            }
        }
        else{
            index_compte++;
        }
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

        if(launching)
        {
            std::cout << "Launching"  << std::endl;
            int compte_indice = 0;
            int j = 0;
            Vec2d windows = d_windows_area.getValue();
            if((windows[0]!=0) or (windows[1]!=0)){
                min = windows[0];
                max = windows[1];
            }

            if(d_windows_size.getValue()!= 0){
                max_size = d_windows_size.getValue();
            }

            Vec2d windows_intensity = d_windows_intensity.getValue();
            if((windows_intensity[0]!=0) or (windows_intensity[1]!=0)){
                if (windows_intensity[1]<255){
                    lowThreshold = windows_intensity[0];
                    highThreshold = windows_intensity[1];
                }
                else{
                    lowThreshold = windows_intensity[0];
                    highThreshold = 254;
                }
            }

            if(indice_target>(centre.size()-1)){
                indice_target = 0;
            }
            else{
                if(delete_marker){
                    if(centre.size()>1){
                        centre.erase(centre.begin() + indice_target);
                        index_list.pop_back();
                        delete_marker = false;
                    }
                }
            }
            OpenCVImageData image = d_image_in.getValue();
            cv::Mat & image_mat_brg = d_image_out.beginEdit().asCVMat();
            image.asCVMat().copyTo(image_mat_brg);
            cv::Mat & edges = d_image_threshold_out.beginEdit().asCVMat();
            cv::Canny(image_mat_brg, edges, lowThreshold, highThreshold);
            cv::vector<int> contours_indice;
            if(not edges.empty()){
                if(initialisation){
                    initialisation = false;
                    cv::cvtColor(image_mat_brg, image_mat_brg, cv::COLOR_GRAY2BGR);
                    OpenCVImageData image_out_threshold = d_image_threshold_out.beginEdit();
                    image_out_threshold.asCVMat() = edges;
                    d_image_threshold_out.setValue(image_out_threshold);
                    d_image_threshold_out.endEdit();


                    std::vector<std::vector<cv::Point>> contours;
                    std::vector<cv::Vec4i> hierarchy;
                    cv::findContours(edges, contours, hierarchy, cv::RETR_CCOMP, cv::CHAIN_APPROX_SIMPLE );
                    cv::Mat contourImage = cv::Mat::zeros(edges.size(), CV_8UC3);
                    for (size_t i = 0; i < contours.size(); i++) {
                        cv::Rect r= cv::boundingRect(contours[i]);
                        if(hierarchy[i][2]<0){
                            double area = cv::contourArea(contours[i]);
                            if ((area<max) and (area>min)){
                                double area_2 = (r.width) * (r.height);
                                if(area_2 < max_size){
                                    rectangle(image_mat_brg,cv::Point(r.x-10,r.y-10), cv::Point(r.x+r.width+10,r.y+r.height+10), cv::Scalar(0,0,255),2,8,0);
                                    std::ostringstream ss;
                                    index_list.push_back(j);
                                    ss << j;
                                    cv::putText(image_mat_brg, ss.str(), cv::Point(r.x + r.width / 2, r.y - 10),cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(0, 255, 0), 2);
                                    cv::Moments moments = cv::moments(contours[i]);
                                    cv::Point centroid(moments.m10 / moments.m00, moments.m01 / moments.m00);
                                    auto it = std::find(centre.begin(), centre.end(), centroid);
                                    if(it == centre.end()){
                                        centre.push_back(centroid);
                                        j++;
                                    }
                                }
                            }
                        }
                    }
                    std::cout << "Nombre de contour : " << contours.size() << std::endl;
                    std::cout << "Nombre de markers : " << centre.size() << std::endl;
                }
                else{
                    cv::cvtColor(image_mat_brg, image_mat_brg, cv::COLOR_GRAY2BGR);
                    std::vector<std::vector<cv::Point>> contours;
                    std::vector<cv::Vec4i> hierarchy;
                    cv::findContours(edges, contours, hierarchy, cv::RETR_CCOMP, cv::CHAIN_APPROX_SIMPLE );

                    if(d_image_simple_out.isConnected()){
                        cv::Mat & simple = d_image_simple_out.beginEdit().asCVMat();
                        image.asCVMat().copyTo(simple);
                        for(size_t k = 0;k<contours.size();k++){
                            cv::Moments moments = cv::moments(contours[k]);
                            cv::Point centroid(moments.m10 / moments.m00, moments.m01 / moments.m00);

                            rectangle(simple,cv::Point(centroid.x-10,centroid.y-10), cv::Point(centroid.x+10,centroid.y+10), cv::Scalar(255,0,0),2,8,0);
                        }
                        d_image_simple_out.endEdit();
                    }


                    cv::Mat contourImage = cv::Mat::zeros(edges.size(), CV_8UC3);
                    std::vector<double> list_marker_distance;
                    std::vector<int> list_marker_index;
                    list_marker_distance.resize(centre.size());
                    list_marker_index.resize(centre.size());

                    std::vector<int> index;
                    std::vector<cv::Point> list_centroid;


                    for(size_t i = 0;i<centre.size();i++){
                        min = 100;
                        int indice = -1;
                        for(size_t k = 0;k<contours.size();k++){
                            cv::Moments moments = cv::moments(contours[k]);
                            cv::Point centroid(moments.m10 / moments.m00, moments.m01 / moments.m00);
                            double distance = cv::norm(centroid - centre[i]);
                            if (distance < min){
                                if(not findElementIndex(index,k).first){
                                    if(findMinimumDistance(centroid,centre,i)>100 or index.empty()){
                                        indice = k;
                                        min = distance;
                                    }
                                }
                            }
                        }
                        if (indice != -1){
                            index.push_back(indice);
                            contours_indice.push_back(indice);
                            cv::Moments moments = cv::moments(contours[indice]);
                            cv::Point centroid(moments.m10 / moments.m00, moments.m01 / moments.m00);
                            list_centroid.push_back(centroid);
                            centre[i] = centroid;
                            cv::Rect r= cv::boundingRect(contours[indice]);
                            if(i == indice_target){
                                rectangle(image_mat_brg,cv::Point(r.x-10,r.y-10), cv::Point(r.x+r.width+10,r.y+r.height+10), cv::Scalar(255,0,0),2,8,0);
                                std::ostringstream ss;
                                auto k = std::distance(index_list.begin(),std::find(index_list.begin(), index_list.end(), i));
                                ss << k;
                                cv::putText(image_mat_brg, ss.str(), cv::Point(r.x + r.width / 2, r.y - 10),cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(0, 255, 0), 2);
                            }

                            else{
                                rectangle(image_mat_brg,cv::Point(r.x-10,r.y-10), cv::Point(r.x+r.width+10,r.y+r.height+10), cv::Scalar(0,0,255),2,8,0);
                                std::ostringstream ss;
                                auto k = std::distance(index_list.begin(),std::find(index_list.begin(), index_list.end(), i));
                                ss << k;
                                cv::putText(image_mat_brg, ss.str(), cv::Point(r.x + r.width / 2, r.y - 10),cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(0, 255, 0), 2);
                            }

                        }
                    }

                    if (not validation){
                        for (size_t i = 0; i < contours.size(); i++) {
                            if (std::find(contours_indice.begin(), contours_indice.end(), i) == contours_indice.end()) {}
                            else{
                                compte_indice++;
                                cv::Rect r= cv::boundingRect(contours[i]);
                                if(hierarchy[i][2]<0){
                                    double area = cv::contourArea(contours[i]);
                                    if ((area<max) and (area>min)){
                                        double area_2 = (r.width) * (r.height);
                                        if(area_2 < max_size){
                                            rectangle(image_mat_brg,cv::Point(r.x-10,r.y-10), cv::Point(r.x+r.width+10,r.y+r.height+10), cv::Scalar(0,0,255),2,8,0);
                                            std::ostringstream ss;
                                            ss << centre.size() + compte_indice;
                                            cv::Moments moments = cv::moments(contours[i]);
                                            cv::Point centroid(moments.m10 / moments.m00, moments.m01 / moments.m00);
                                            cv::putText(image_mat_brg, ss.str(), cv::Point(r.x + r.width / 2, r.y - 10),cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(0, 255, 0), 2);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

            }

            d_image_out.endEdit();

            //Set number of markers
            d_number_of_markers.beginEdit();
            d_number_of_markers.setValue(centre.size());
            d_number_of_markers.endEdit();


            //Set coordinates of marker
            std::vector<Vec2i> & Position_Points = d_out.beginEdit();
            Position_Points.clear();
            Position_Points.resize(index_list.size());

            for (size_t m = 0; m<centre.size(); m++) {
                Vec2i point_vec(centre[index_list[m]].x, centre[index_list[m]].y);
                Position_Points[m] = point_vec;
            }

            d_out.endEdit();


        }

        else{


            //get Manual makers, put to list of points.
            std::vector<cv::Point> markersPoints;
            std::vector<Vec2i> markers = d_manual_markers.getValue();
            for (unsigned i = 0; i < d_manual_markers.getValue().size(); i++)
                markersPoints.push_back(cv::Point(markers[i][0],markers[i][1]));


            OpenCVImageData & imageSimpleOut = d_image_simple_out.beginEdit();
            imageSimpleOut.asCVMat() = d_image_in.getValue().asCVMat();
//            drawRectangle(imageSimpleOut,markersPoints,10);

            d_image_simple_out.endEdit();

            cv::Mat blackImage = cv::Mat::zeros(d_image_in.getValue().asCVMat().size(), d_image_in.getValue().asCVMat().type());


            // Process each keypoint
            for (const auto& keypoint : markersPoints) {
                // Calculate the top-left corner of the rectangle
                int offsetX = std::max(keypoint.x - 20, 0);
                int offsetY = std::max(keypoint.y - 20, 0);

                // Ensure the sub-image doesn't exceed image boundaries
                if (offsetX + 40 > d_image_in.getValue().asCVMat().cols || offsetY + 40 > d_image_in.getValue().asCVMat().rows) {
                    std::cout << "Sub-image at keypoint (" << keypoint.x << ", " << keypoint.y
                              << ") goes out of bounds and will be skipped." << std::endl;
                    continue;
                }

                // Define the rectangle for the ROI
                cv::Rect roi(offsetX, offsetY, 40, 40);

                // Extract the sub-image from the original image
                cv::Mat subImage = d_image_in.getValue().asCVMat()(roi);

                // Place the sub-image into the black image
                subImage.copyTo(blackImage(roi));
            }

            // Display the black image with sub-images
            OpenCVImageData & d_BlackImage = d_image_controus_out.beginEdit();
            d_BlackImage.asCVMat() = blackImage;
            d_image_controus_out.endEdit();


            // Now track only those extracted

            //            std::cout << "Not Lauching, what the fuck this mean? " << std::endl;
            //            double min = 0.5;
            //            double max = 12.5;
            //            double max_size = 100;
            //            double lowThreshold = 100;
            //            double highThreshold = 254;

            //            Vec2d windows = d_windows_area.getValue();
            //            if((windows[0]!=0) or (windows[1]!=0)){
            //                min = windows[0];
            //                max = windows[1];
            //            }
            //            if(d_windows_size.getValue()!= 0){
            //                max_size = d_windows_size.getValue();
            //            }

            //            Vec2d windows_intensity = d_windows_intensity.getValue();
            //            if((windows_intensity[0]!=0) or (windows_intensity[1]!=0)){
            //                if (windows[1]<255){
            //                    lowThreshold = windows_intensity[0];
            //                    highThreshold = windows_intensity[1];
            //                }
            //                else{
            //                    lowThreshold = windows_intensity[0];
            //                    highThreshold = 254;
            //                }
            //            }

            //            OpenCVImageData image = d_image_in.getValue();
            //            cv::Mat & image_mat = d_image_out.beginEdit().asCVMat();
            //            image.asCVMat().copyTo(image_mat);

            //            //Edge detection?
            //            cv::Mat edges;
            //            cv::Canny(image_mat, edges, lowThreshold, highThreshold);

            //            OpenCVImageData & image_out_threshold = d_image_threshold_out.beginEdit();
            //            //set image_out_threshold to image of edges?
            //            image_out_threshold.asCVMat() = edges;
            //            d_image_threshold_out.endEdit();


            //            std::vector<std::vector<cv::Point>> contours;
            //            std::vector<cv::Vec4i> hierarchy;

            //            unsigned iRecCount = 0;
            //            cv::findContours(edges, contours, hierarchy, cv::RETR_CCOMP, cv::CHAIN_APPROX_SIMPLE );
            //            cv::Mat contourImage = cv::Mat::zeros(edges.size(), CV_8UC3);



            //            for (size_t i = 0; i < contours.size(); i++) {
            //                cv::Rect r= cv::boundingRect(contours[i]);
            ////                if(hierarchy[i][2]<0){
            //                    double area = cv::contourArea(contours[i]);
            //                    if ((area<max) and (area>min)){
            //                        double area_2 = (r.width) * (r.height);
            //                        if(area_2 < max_size){
            //                            iRecCount++;
            //                            rectangle(image_mat,cv::Point(r.x-d_square_size,r.y-d_square_size), cv::Point(r.x+r.width+d_square_size,r.y+r.height+d_square_size), cv::Scalar(0,0,255),2,8,0);
            //                        }
            //                    }
            ////                }
            //            }
            //            std::cout << "Rectangle size:" << iRecCount << std::endl;
            //            OpenCVImageData & imageContours = d_image_controus_out.beginEdit();
            //            //set image_out_threshold to image of edges?
            //            imageContours.asCVMat() = contourImage;
            //            d_image_controus_out.endEdit();
        }
    }
private :
    //    int launching_compte;
    int validation_compte;
    int next_compte;
    int deletion_compte;
    size_t indice_target;
    size_t index_compte;
    int reset_compte;
    bool delete_marker;
    bool initialisation;
    bool launching;
    bool validation;
    bool index;
    double min;
    double max;
    double max_size;
    double lowThreshold;
    double highThreshold;
    std::vector<cv::Point> centre;
    std::vector<int> index_list;

    int d_square_size;

};
}

