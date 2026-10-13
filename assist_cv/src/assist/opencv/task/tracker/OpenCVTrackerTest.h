#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <assist/opencv/task/BaseOpenCVStreamer.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/calib3d.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

#include <string>
#include <random>
#include <vector>
#include <chrono>
#include <stdio.h>

namespace assist::opencv::LiverMarkerTracker {

class OpenCVTrackerTest : public core::SimpleTaskNode
                        , public core::TaskRequirement_Connected
                        , public core::TaskInput_OnAnySignal
                        , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Generate or overlay moving synthetic markers to exercise image tracking and visualization graphs.";
    }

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
 */
    OpenCVTrackerTest()
        : core::TaskInput_OnAnySignal("scheduler","Signal running the task")
        , d_image_out(_init("imageOut", "Synthetic image with drawn moving markers"))
        , d_image_in(_init("imageIn", "Optional input image to draw markers on"))
        , d_image_size(_init("Image_Size", "Image size as Vec4u: [xmin,ymin,width,height] (use to create image when no input provided)"))
        , d_number_marker(_init("Number_of_Markers", "Number of markers to simulate/draw"))
        , d_size_markers(_init(5, "Size_Markers", "Radius of each marker in pixels"))
        , d_speed_markers(_init(1, "Speed_Markers", "Maximum displacement of each marker on a scheduler tick"))
        , d_distance_markers(_init(1, "Distance_Markers", "Range for time-between-direction-change for markers"))
        , d_intensity(_init(100, "Intensity", "Grayscale intensity value used to draw markers"))
    {
        lenght = 0;
        addRequirementsConnected({&d_image_out});
    }

    // Called when scheduler signal arrives
    void on_any_signal() override {
        OpenCVImageData & image_out = d_image_out.beginEdit();

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, 2048);

        std::random_device rd3;
        std::mt19937 gen3(rd3());
        std::uniform_int_distribution<> dis3(-5 * d_speed_markers.getValue(), 5 * d_speed_markers.getValue());

        std::random_device rd4;
        std::mt19937 gen4(rd4());
        std::uniform_int_distribution<> dis4(1, 25 * d_distance_markers.getValue());

        if (d_image_in.isConnected()) {
            cv::Mat image_mat;
            d_image_in.getValue().asCVMat().copyTo(image_mat);
            if (d_number_marker.getValue() != 0) {

                if (lenght == 0) {
                    lenght = d_number_marker.getValue();
                    position_marker.resize(lenght);
                    direction.resize(lenght);
                    time_direction.resize(lenght);
                    for (int i = 0; i < lenght; i++) {
                        position_marker[i][0] = dis(gen);
                        position_marker[i][1] = dis(gen);
                        direction[i][0] = dis3(gen3);
                        direction[i][1] = dis3(gen3);
                        time_direction[i] = dis4(gen4);
                    }
                }
                if (lenght > d_number_marker.getValue()) {
                    for (int i = 0; i < (lenght - d_number_marker.getValue()); i++) {
                        position_marker.pop_back();
                        direction.pop_back();
                        time_direction.pop_back();
                    }
                    lenght = d_number_marker.getValue();
                }
                if (lenght < d_number_marker.getValue()) {
                    for (int i = 0; i < (d_number_marker.getValue() - lenght); i++) {
                        position_marker.push_back(Vec2i(dis(gen), dis(gen)));
                        direction.push_back(Vec2i(dis3(gen3), dis3(gen3)));
                        time_direction.push_back(dis4(gen4));
                    }
                    lenght = d_number_marker.getValue();
                }
                if (lenght == d_number_marker.getValue()) {
                    for (int i = 0; i < lenght; i++) {
                        position_marker[i][0] += direction[i][0];
                        position_marker[i][1] += direction[i][1];
                        time_direction[i] = time_direction[i] - 1;
                        if (time_direction[i] == 0) {
                            direction[i][0] = dis3(gen3);
                            direction[i][1] = dis3(gen3);
                            time_direction[i] = dis4(gen4);
                        }

                        Vec4u square = d_image_size.getValue();

                        if ((square[0] != 0) && (square[1] != 0) && (square[2] != 0) && (square[3] != 0)) {

                            if (position_marker[i][0] > square[3]) {
                                position_marker[i][0] = square[3];
                            }
                            if (position_marker[i][1] > square[2]) {
                                position_marker[i][1] = square[2];
                            }
                            if (position_marker[i][0] < square[0]) {
                                position_marker[i][0] = square[0];
                            }
                            if (position_marker[i][1] < square[1]) {
                                position_marker[i][1] = square[1];
                            }
                        } else {
                            if (position_marker[i][0] > (unsigned) image_mat.size().width) {
                                position_marker[i][0] = image_mat.size().width;
                            }
                            if (position_marker[i][1] > (unsigned) image_mat.size().height) {
                                position_marker[i][1] = image_mat.size().height;
                            }

                            // if (position_marker[i][0] < 0) {
                            //     position_marker[i][0] = 0;
                            // }
                            // if (position_marker[i][1] < 0) {
                            //     position_marker[i][1] = 0;
                            // }
                        }
                    }
                }

                for (auto & position : position_marker) {
                    cv::circle(image_mat, cv::Point(position[0], position[1]), d_size_markers.getValue(), cv::Scalar(d_intensity.getValue()), -1);
                }
            }
            image_out.asCVMat() = image_mat;
        } else {
            if ((d_image_size.getValue()[0] != 0) && (d_image_size.getValue()[1] != 0)) {
                cv::Mat image_mat = cv::Mat::zeros(d_image_size.getValue()[0], d_image_size.getValue()[1], CV_8UC1);
                if (d_number_marker.getValue() != 0) {

                    if (lenght == 0) {
                        lenght = d_number_marker.getValue();
                        position_marker.resize(lenght);
                        direction.resize(lenght);
                        time_direction.resize(lenght);
                        for (int i = 0; i < lenght; i++) {
                            position_marker[i][0] = dis(gen);
                            position_marker[i][1] = dis(gen);
                            direction[i][0] = dis3(gen3);
                            direction[i][1] = dis3(gen3);
                            time_direction[i] = dis4(gen4);
                        }
                    }
                    if (lenght > d_number_marker.getValue()) {
                        for (int i = 0; i < (lenght - d_number_marker.getValue()); i++) {
                            position_marker.pop_back();
                            direction.pop_back();
                            time_direction.pop_back();
                        }
                        lenght = d_number_marker.getValue();
                    }
                    if (lenght < d_number_marker.getValue()) {
                        for (int i = 0; i < (d_number_marker.getValue() - lenght); i++) {
                            position_marker.push_back(Vec2i(dis(gen), dis(gen)));
                            direction.push_back(Vec2i(dis3(gen3), dis3(gen3)));
                            time_direction.push_back(dis4(gen4));
                        }
                        lenght = d_number_marker.getValue();
                    }
                    if (lenght == d_number_marker.getValue()) {
                        for (int i = 0; i < lenght; i++) {
                            position_marker[i][0] += direction[i][0];
                            position_marker[i][1] += direction[i][1];
                            time_direction[i] = time_direction[i] - 1;
                            if (time_direction[i] == 0) {
                                direction[i][0] = dis3(gen3);
                                direction[i][1] = dis3(gen3);
                                time_direction[i] = dis4(gen4);
                            }

                            if (position_marker[i][0] > (unsigned)image_mat.size().width) {
                                position_marker[i][0] = (unsigned)image_mat.size().width;
                            }
                            if (position_marker[i][1] > (unsigned)image_mat.size().height) {
                                position_marker[i][1] = (unsigned)image_mat.size().height;
                            }
                        }
                    }

                    for (auto & position : position_marker) {
                        cv::circle(image_mat, cv::Point(position[0], position[1]), d_size_markers.getValue(), cv::Scalar(d_intensity.getValue()), -1);
                    }
                }
                image_out.asCVMat() = image_mat;
            } else {
                cv::Mat image_mat = cv::Mat::zeros(20148, 2048, CV_8UC1);
                image_out.asCVMat() = image_mat;
            }
        }
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }

    // Validation triggers same behavior as a scheduler signal
    void on_validation(core::TaskEvent_TaskValidation *) override {
        on_any_signal();
    }

private:
    int lenght;
    std::vector<Vec2u> position_marker;
    std::vector<Vec2u> direction;
    std::vector<int> time_direction;
};

} // namespace assist::opencv::LiverMarkerTracker
