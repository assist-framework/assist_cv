#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <filesystem>
#include <opencv2/opencv.hpp>
#include <iostream>

namespace assist::opencv::recorder {

class OpenCVPNGExporter : public core::SimpleTaskNode
                        , public core::TaskRequirement_Connected
                        , public core::TaskInput_OnAnySignal {
public:
    static const char* getDescription() {
        return "Write a numbered PNG sequence on scheduler signals, with optional image resizing.";
    }

    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkIn<std::string> d_filename;
    core::Params<bool> d_save;
    core::Params<Vec2u> d_resolution;

    OpenCVPNGExporter()
        : core::TaskInput_OnAnySignal("scheduler","Trigger PNG export on a scheduler signal")
        , d_image_in(_init("image in", "Input image to export"))
        , d_filename(_init("Filename", "Output PNG filename prefix; an index and .png are appended"))
        , d_save(_init(false, "Save", "Enable or disable image export on scheduler ticks"))
        , d_resolution(_init(Vec2u(0,0), "resolution", "Resize image to this resolution, {0,0} to keep original"))
    {
        addRequirementsConnected({&d_image_in, &d_filename});
    }

protected:
    void on_any_signal() override {
        if(!d_save.getValue())
            return;

        std::string filename = d_filename.getValue() + std::to_string(m_it) + ".png";
        cv::Mat image_mat = d_image_in.getValue().asCVMat();

        Vec2u res = d_resolution.getValue();
        if(res[0]!=0 && res[1]!=0){
            cv::resize(image_mat, image_mat, cv::Size(res[0], res[1]));
        }

        cv::cvtColor(image_mat, image_mat, cv::COLOR_BGR2RGB);
        cv::imwrite(filename, image_mat);

        std::cout << "Image " << m_it << " is saved";
        if(res[0]!=0 && res[1]!=0){
            std::cout << " with resolution: " << cv::Size(res[0], res[1]);
        }
        std::cout << std::endl;

        m_it++;
    }

private:
    int m_it = 0;
};

} // namespace assist::opencv::recorder
