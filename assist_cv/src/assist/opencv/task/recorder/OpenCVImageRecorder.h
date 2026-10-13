#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/utils/data/Button.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <string>
#include <iostream>

namespace assist::opencv::recorder {

/*!
 * \class OpenCVImageRecorder
 * \brief Node for saving images to disk when a button is pressed
 */
class OpenCVImageRecorder : public core::SimpleTaskNode
                          , public core::TaskRequirement_Connected
                          , public core::TaskInput_OnAnySignal {
public:
    static const char* getDescription() {
        return "Save a linked image to a specified file on Save signals; the first trigger arms the recorder.";
    }

    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkIn<std::string> d_filename;

    OpenCVImageRecorder()
        : core::TaskInput_OnAnySignal("Save","First signal arms saving; subsequent signals save the current frame")
        , d_image_in(_init("image_in", "Input image to save"))
        , d_filename(_init("filename", "Output image path with extension (e.g. image.png or image.jpg)"))
    {
        addRequirementsConnected({&d_image_in, &d_filename});
        save_compte = 0;
    }

protected:
    //-----------------------------------------------------------------
    // Called when save button is pressed
    //-----------------------------------------------------------------
    void on_any_signal() override
    {
        if (save_compte > 0)
            saveImage();
        else
            save_compte++;
    }

    bool isValidFilename(const std::string& filename) {
        if (filename.empty()) {
            std::cerr << "Filename is empty." << std::endl;
            return false;
        }
        std::string validExtensions[] = {".jpg", ".jpeg", ".png", ".bmp", ".tiff"};
        auto idx = filename.rfind('.');
        if (idx == std::string::npos) {
            std::cerr << "Filename does not have an extension." << std::endl;
            return false;
        }
        std::string extension = filename.substr(idx);
        for (const std::string& ext : validExtensions)
            if (extension == ext) return true;

        std::cerr << "Filename has an invalid extension." << std::endl;
        return false;
    }

    void saveImage()
    {
        std::string fn = d_filename.getValue();
        OpenCVImageData image = d_image_in.getValue();

        if (image.empty()) {
            std::cerr << "The image is empty and cannot be saved." << std::endl;
            return;
        }

        if (isValidFilename(fn)) {
            if (cv::imwrite(fn, image.asCVMat()))
                std::cerr << "Image saved successfully as " << fn << std::endl;
            else
                std::cerr << "Failed to save the image." << std::endl;
        }
    }

private:
    unsigned int save_compte = 0;
};

} // namespace assist::opencv::recorder
