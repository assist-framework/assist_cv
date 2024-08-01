#pragma once

#include "assist/core/model/TaskNode.h"
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <chrono>

#include "assist/core/model/TaskNode.h"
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

    core::DataLinkIn<utils::Button> d_button_launch;
    core::DataLinkIn<utils::Button> d_button_validation;
    core::DataLinkIn<utils::Button> d_button_reboot;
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
    core::DataLinkOut<int> d_number_of_markers;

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
        , d_number_of_markers(initLink(&d_number_of_markers, "Number of markers", "Number of markers"))

        //        , centerX(0)
        //        , centerY(0)
        //        , compte(0)
        , initialisation(true)
    {
        launching_compte = 0;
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
        min = 7.5;
        max = 12.5;
        max_size = 100;
        lowThreshold = 250;
        highThreshold = 254;

        installTask("execute",std::bind(&OpenCVLiverMarkerTracker::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        installTask("launch",std::bind(&OpenCVLiverMarkerTracker::launch,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_launch}))
                ;

        installTask("bas",std::bind(&OpenCVLiverMarkerTracker::validate,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_validation}))
                ;

        installTask("reset",std::bind(&OpenCVLiverMarkerTracker::reset,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_reboot}))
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
            for(size_t i=0;i<points.size();i++){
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
        if(launching_compte!=0){
            std::cout << "Launch of the tracker" << std::endl;
            launching = true;
        }
        else{
            launching_compte++;
        }
    }

    void validate(core::TaskEvent *){
        if(validation_compte!=0){
            std::cout << "Validation of the markers" << std::endl;
            validation = true;
        }
        else{
            validation_compte++;
        }
    }

    void reset(core::TaskEvent *){
        if(reset_compte != 0){
            std::cout << "Reset of the markers" << std::endl;
            initialisation = true;
            validation = false;
            index_list.clear();
            centre.clear();
        }
        else{
            reset_compte++;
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

    void execute(core::TaskEvent *){
        std::vector<Vec2i> Position_Points;
        if(launching)
        {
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
            OpenCVImageData image_out = d_image_out.beginEdit();
            OpenCVImageData image = d_image_in.getValue();
            cv::Mat image_mat;
            image.asCVMat().copyTo(image_mat);
            cv::Mat edges;
            cv::Mat image_mat_brg;
            cv::Canny(image_mat, edges, lowThreshold, highThreshold);
            cv::vector<int> contours_indice;
            if (d_image_threshold_out.isConnected()){
                if(not edges.empty()){
                    if(initialisation){
                        //                        int m = 50;
                        //                        std::cout << "Debut initialisation : " << std::endl;
                        //                        while(m!=0){
                        //                            m = m - 1;
                        //                            std::cout << "Iteration : " << 50-m << std::endl;
                        initialisation = false;
                        cv::cvtColor(image_mat, image_mat_brg, cv::COLOR_GRAY2BGR);
                        if (d_image_threshold_out.isConnected()){
                            OpenCVImageData image_out_threshold = d_image_threshold_out.beginEdit();
                            image_out_threshold.asCVMat() = edges;
                            d_image_threshold_out.setValue(image_out_threshold);
                            d_image_threshold_out.endEdit();
                        }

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
                        //                        }
                    }
                    else{
                        cv::cvtColor(image_mat, image_mat_brg, cv::COLOR_GRAY2BGR);
                        if (d_image_threshold_out.isConnected()){
                            OpenCVImageData image_out_threshold = d_image_threshold_out.beginEdit();
                            image_out_threshold.asCVMat() = edges;
                            d_image_threshold_out.setValue(image_out_threshold);
                            d_image_threshold_out.endEdit();
                        }
                        std::vector<std::vector<cv::Point>> contours;
                        std::vector<cv::Vec4i> hierarchy;
                        cv::findContours(edges, contours, hierarchy, cv::RETR_CCOMP, cv::CHAIN_APPROX_SIMPLE );

                        // Nouveau
                        if(d_image_simple_out.isConnected()){
                            cv::Mat simple;
                            image.asCVMat().copyTo(simple);
                            for(size_t k = 0;k<contours.size();k++){
                                cv::Moments moments = cv::moments(contours[k]);
                                cv::Point centroid(moments.m10 / moments.m00, moments.m01 / moments.m00);

                                rectangle(simple,cv::Point(centroid.x-10,centroid.y-10), cv::Point(centroid.x+10,centroid.y+10), cv::Scalar(255,0,0),2,8,0);

                            }
                            d_image_simple_out.beginEdit();
                            OpenCVImageData simplesimple;
                            simplesimple.asCVMat() = simple;
                            d_image_simple_out.setValue(simplesimple);

                        }
                        // Fin Nouveau
                        cv::Mat contourImage = cv::Mat::zeros(edges.size(), CV_8UC3);
                        //Nouveau
                        std::vector<double> list_marker_distance;
                        std::vector<int> list_marker_index;
                        list_marker_distance.resize(centre.size());
                        list_marker_index.resize(centre.size());
                        //                        std::vector<std::vector<cv::Point>> contours_inter = contours;
                        //                        int ind = 5;
                        //                        while(ind>5){
                        //                            for(size_t i = 0;i<centre.size();i++){
                        //                                min = 100;
                        //                                int indice = -1;
                        //                                for(size_t k = 0;k<contours.size();k++){
                        //                                    cv::Moments moments = cv::moments(contours[k]);
                        //                                    cv::Point centroid(moments.m10 / moments.m00, moments.m01 / moments.m00);
                        //                                    double distance = cv::norm(centroid - centre[i]);
                        //                                    if (distance < min){
                        //                                        indice = k;
                        //                                        min = distance;
                        //                                    }
                        //                                }
                        //                                if(min!=100){
                        //                                    list_marker_distance[i] = min;
                        //                                    list_marker_index[i] = min;
                        //                                }
                        //                                else{
                        //                                    list_marker_index[i] = -1;
                        //                                }
                        //                            }
                        //                            for(size_t i = 0;i<centre.size();i++){
                        //                                if(list_marker_index[i] != -1){
                        //                                    std::vector test = list_marker_index;
                        //                                    test.erase(test.begin()+i);
                        //                                    std::vector index = findIndices(list_marker_index,list_marker_index[i]);
                        //                                    if(index.empty()){
                        //                                        cv::Moments moments = cv::moments(contours[list_marker_index[i]]);
                        //                                        cv::Point centroid(moments.m10 / moments.m00, moments.m01 / moments.m00);
                        //                                        centre[i] = centroid;
                        //                                        contours.erase(contours.begin()+i);
                        //                                    }
                        //                                    else{
                        //                                        double maximum = list_marker_distance[i];
                        //                                        int k = i;
                        //                                        for(int j=0;j<index.size();j++){
                        //                                            if(maximum < list_marker_distance[index[j]]){
                        //                                                maximum = list_marker_distance[index[j]];
                        //                                                list_marker_index[k] = -1;
                        //                                                k = index[j];
                        //                                            }
                        //                                        }
                        //                                    }
                        //                                }
                        //                            }
                        //                        }
                        //                        for(size_t i = 0;i<centre.size();i++){
                        //                            if(list_marker_index[i] != -1){
                        //                                cv::Rect r= cv::boundingRect(contours[i]);
                        //                                if(i == indice_target){
                        //                                    rectangle(image_mat_brg,cv::Point(r.x-10,r.y-10), cv::Point(r.x+r.width+10,r.y+r.height+10), cv::Scalar(255,0,0),2,8,0);
                        //                                    std::ostringstream ss;
                        //                                    auto k = std::distance(index_list.begin(),std::find(index_list.begin(), index_list.end(), i));
                        //                                    ss << k;
                        //                                    cv::putText(image_mat_brg, ss.str(), cv::Point(r.x + r.width / 2, r.y - 10),cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(0, 255, 0), 2);
                        //                                }
                        //                                else{
                        //                                    rectangle(image_mat_brg,cv::Point(r.x-10,r.y-10), cv::Point(r.x+r.width+10,r.y+r.height+10), cv::Scalar(0,0,255),2,8,0);
                        //                                    std::ostringstream ss;
                        //                                    auto k = std::distance(index_list.begin(),std::find(index_list.begin(), index_list.end(), i));
                        //                                    ss << k;
                        //                                    cv::putText(image_mat_brg, ss.str(), cv::Point(r.x + r.width / 2, r.y - 10),cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(0, 255, 0), 2);
                        //                                }
                        //                            }
                        //                        }
                        //Fin Nouveau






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
                                            std::cout << findMinimumDistance(centroid,centre,i) << std::endl;
                                            //                                    std::vector find_k = findIndices(index,k);
                                            //                                    auto it = std::find(centre.begin(), centre.end(), centroid);
                                            //                                    if(it == centre.end()){
                                            indice = k;
                                            //                                        index.push_back(k);
                                            min = distance;
                                            //                                    }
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
            }

            image_out.asCVMat() = image_mat_brg;
            d_image_out.setValue(image_out);
            d_image_out.endEdit();
            if (d_number_of_markers.isConnected()){
                d_number_of_markers.beginEdit();
                d_number_of_markers.setValue(centre.size());
                d_number_of_markers.endEdit();
            }
            if (d_out.isConnected()){
                Position_Points.clear();
                Position_Points.resize(index_list.size());
                for (size_t m = 0;m<centre.size();m++) {
                    Vec2i point_vec(centre[index_list[m]].x, centre[index_list[m]].y);
                    Position_Points[m] = point_vec;
                }
                d_out.beginEdit();
                d_out.setValue(Position_Points);
                d_out.endEdit();
            }
        }
        else{
            double min = 7.5;
            double max = 12.5;
            double max_size = 100;
            double lowThreshold = 250;
            double highThreshold = 254;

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
                if (windows[1]<255){
                    lowThreshold = windows_intensity[0];
                    highThreshold = windows_intensity[1];
                }
                else{
                    lowThreshold = windows_intensity[0];
                    highThreshold = 254;
                }
            }
            //            }

            OpenCVImageData image_out = d_image_out.beginEdit();
            OpenCVImageData image = d_image_in.getValue();
            cv::Mat image_mat;
            image.asCVMat().copyTo(image_mat);

            cv::Mat edges;
            cv::Canny(image_mat, edges, lowThreshold, highThreshold);
            if (d_image_threshold_out.isConnected()){
                OpenCVImageData image_out_threshold = d_image_threshold_out.beginEdit();
                image_out_threshold.asCVMat() = edges;
                d_image_threshold_out.setValue(image_out_threshold);
                d_image_threshold_out.endEdit();
            }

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
                            rectangle(image_mat,cv::Point(r.x-10,r.y-10), cv::Point(r.x+r.width+10,r.y+r.height+10), cv::Scalar(0,0,255),2,8,0);
                        }
                    }
                }
            }

            image_out.asCVMat() = image_mat;
            d_image_out.setValue(image_out);
            d_image_out.endEdit();
        }

    }
private :
    //    int centerX;
    //    int centerY;
    //    int compte;
    int launching_compte;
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
};
}

