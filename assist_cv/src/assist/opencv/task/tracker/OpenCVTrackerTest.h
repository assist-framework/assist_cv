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

#include "assist/opencv/task/BaseOpenCVStreamer.h"
#include <stdio.h>

#include <string>
#include <random>

#include "opencv2/opencv.hpp"

namespace assist::opencv::LiverMarkerTracker {


class OpenCVTrackerTest : public core::TaskNode {
public:

    SignalIn<core::RTEvent> d_scheduler;

    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkIn<OpenCVImageData> d_image_in;

    core::Params<Vec4u> d_image_size;
    core::Params<int> d_number_marker;
    core::Params<int> d_size_markers;
    core::Params<int> d_speed_markers;
    core::Params<int> d_distance_markers;
    core::Params<int> d_intensity;

    /*!
     * \fn OpenCVTrackerTest()
     * \brief Basic constructor
     *
     */
    OpenCVTrackerTest()
        : d_scheduler(initSignal(&d_scheduler,"scheduler", "scheduler"))
        , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
        , d_image_in(initLink(&d_image_in, "imageIn", "imageIn"))
        , d_image_size(initParams(&d_image_size,"Image_Size", "Index of the markers that will be sitch"))
        , d_number_marker(initParams(&d_number_marker, "Number_of_Markers", "Number of markers"))
        , d_size_markers(initParams(&d_size_markers, 5,"Size_Markers", "Size of the markers"))
        , d_speed_markers(initParams(&d_speed_markers, 1,"Speed_Markers", "Speed of the markers"))
        , d_distance_markers(initParams(&d_distance_markers, 1,"Distance_Markers", "Distance of travel"))
        , d_intensity(initParams(&d_intensity, 100,"Intensity", "Intensity of the markers"))
    {
        lenght = 0;

        installTask("execute",std::bind(&OpenCVTrackerTest::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out}))
                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
    }

    void execute(core::TaskEvent *){

        OpenCVImageData & image_out = d_image_out.beginEdit();

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, 2048);

        // std::random_device rd2;
        // std::mt19937 gen2(rd());
        // std::uniform_int_distribution<> dis2(0, 1);

        std::random_device rd3;
        std::mt19937 gen3(rd3());
        std::uniform_int_distribution<> dis3(-5 * d_speed_markers.getValue(), 5 * d_speed_markers.getValue());

        std::random_device rd4;
        std::mt19937 gen4(rd4());
        std::uniform_int_distribution<> dis4(1, 25 * d_distance_markers.getValue());
        if(d_image_in.isConnected()){
            cv::Mat image_mat;
            d_image_in.getValue().asCVMat().copyTo(image_mat);
            if(d_number_marker.getValue() != 0){

                if(lenght == 0){
                    lenght = d_number_marker.getValue();
                    position_marker.resize(lenght);
                    direction.resize(lenght);
                    time_direction.resize(lenght);
                    for(int i=0; i<lenght;i++){
                        position_marker[i][0] = dis(gen);
                        position_marker[i][1] = dis(gen);
                        direction[i][0] = dis3(gen3);
                        direction[i][1] = dis3(gen3);
                        time_direction[i] = dis4(gen4);
                    }
                }
                if(lenght > d_number_marker.getValue()){
                    for(int i=0; i < (lenght-d_number_marker.getValue());i++){
                        position_marker.pop_back();
                        direction.pop_back();
                        time_direction.pop_back();
                        ;                    }
                    lenght = d_number_marker.getValue();
                }
                if(lenght < d_number_marker.getValue()){
                    for(int i=0; i < (d_number_marker.getValue()-lenght);i++){
                        position_marker.push_back(Vec2i(dis(gen),dis(gen)));
                        direction.push_back(Vec2i(dis3(gen3),dis3(gen3)));
                        time_direction.push_back(dis4(gen4));
                    }
                    lenght = d_number_marker.getValue();
                }
                if(lenght == d_number_marker.getValue()){
                    for(int i=0; i<lenght;i++){
                        position_marker[i][0] += direction[i][0];
                        position_marker[i][1] += direction[i][1];
                        time_direction[i] = time_direction[i] - 1;
                        if (time_direction[i] == 0){
                            direction[i][0] = dis3(gen3);
                            direction[i][1] = dis3(gen3);
                            time_direction[i] = dis4(gen4);
                        }

                        Vec4u square = d_image_size.getValue();

                        if((square[0]!=0) and (square[1]!=0) and (square[2]!=0) and (square[3]!=0)){

                            if(position_marker[i][0] > square[3]){
                                position_marker[i][0] = square[3];
                            }
                            if(position_marker[i][1] > square[2]){
                                position_marker[i][1] = square[2];
                            }
                            if(position_marker[i][0] < square[0]){
                                position_marker[i][0] = square[0];
                            }
                            if(position_marker[i][1] < square[1]){
                                position_marker[i][1] = square[1];
                            }
                        }
                        else{
                            if(position_marker[i][0] > image_mat.size().width){
                                position_marker[i][0] = image_mat.size().width;
                            }
                            if(position_marker[i][1] > image_mat.size().height){
                                position_marker[i][1] = image_mat.size().height;
                            }

                            if(position_marker[i][0] < 0){
                                position_marker[i][0] = 0;
                            }
                            if(position_marker[i][1] < 0){
                                position_marker[i][1] = 0;
                            }
                        }
                    }

                }

                for(auto& position : position_marker){
                    cv::circle(image_mat, cv::Point(position[0], position[1]), d_size_markers.getValue(), cv::Scalar(d_intensity.getValue()), -1);
                }
            }
            image_out.asCVMat() = image_mat;
        }
        else{
            if((d_image_size.getValue()[0] != 0) and (d_image_size.getValue()[1] != 0)){
                cv::Mat image_mat = cv::Mat::zeros(d_image_size.getValue()[0],d_image_size.getValue()[1],CV_8UC1);
                if(d_number_marker.getValue() != 0){

                    if(lenght == 0){
                        lenght = d_number_marker.getValue();
                        position_marker.resize(lenght);
                        direction.resize(lenght);
                        time_direction.resize(lenght);
                        for(int i=0; i<lenght;i++){
                            position_marker[i][0] = dis(gen);
                            position_marker[i][1] = dis(gen);
                            direction[i][0] = dis3(gen3);
                            direction[i][1] = dis3(gen3);
                            time_direction[i] = dis4(gen4);
                        }
                    }
                    if(lenght > d_number_marker.getValue()){
                        for(int i=0; i < (lenght-d_number_marker.getValue());i++){
                            position_marker.pop_back();
                            direction.pop_back();
                            time_direction.pop_back();
                            ;                    }
                        lenght = d_number_marker.getValue();
                    }
                    if(lenght < d_number_marker.getValue()){
                        for(int i=0; i < (d_number_marker.getValue()-lenght);i++){
                            position_marker.push_back(Vec2i(dis(gen),dis(gen)));
                            direction.push_back(Vec2i(dis3(gen3),dis3(gen3)));
                            time_direction.push_back(dis4(gen4));
                        }
                        lenght = d_number_marker.getValue();
                    }
                    if(lenght == d_number_marker.getValue()){
                        for(int i=0; i<lenght;i++){
                            position_marker[i][0] += direction[i][0];
                            position_marker[i][1] += direction[i][1];
                            time_direction[i] = time_direction[i] - 1;
                            if (time_direction[i] == 0){
                                direction[i][0] = dis3(gen3);
                                direction[i][1] = dis3(gen3);
                                time_direction[i] = dis4(gen4);
                            }

                            if(position_marker[i][0] > image_mat.size().width){
                                position_marker[i][0] = image_mat.size().width;
                            }
                            if(position_marker[i][1] > image_mat.size().height){
                                position_marker[i][1] = image_mat.size().height;
                            }

                            if(position_marker[i][0] < 0){
                                position_marker[i][0] = 0;
                            }
                            if(position_marker[i][1] < 0){
                                position_marker[i][1] = 0;
                            }
                        }

                    }

                    for(auto& position : position_marker){
                        cv::circle(image_mat, cv::Point(position[0], position[1]), d_size_markers.getValue(), cv::Scalar(d_intensity.getValue()), -1);
                    }
                }
                image_out.asCVMat() = image_mat;
            }
            else{
                cv::Mat image_mat = cv::Mat::zeros(20148,2048,CV_8UC1);
                image_out.asCVMat() = image_mat;
            }
        }
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }
private :
    int lenght;
    std::vector<Vec2u> position_marker;
    std::vector<Vec2u> direction;
    std::vector<int> time_direction;

};
}
