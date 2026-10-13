#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/type/Vec.h>

namespace assist::opencv::utils {

/*!
 * \class OpenCVCropImage
 * \brief Crop an input image between two specified points and output the result.
 */
class OpenCVCropImage : public core::SimpleTaskNode
                      , public core::TaskRequirement_Connected
                      , public core::TaskInput_OnModification {
public:
    static const char* getDescription() {
        return "Crop an image to a rectangular region defined by two image-space corners.";
    }

    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkIn<Vec2u> d_firstpoint;
    core::DataLinkIn<Vec2u> d_secondpoint;
    core::DataLinkOut<OpenCVImageData> d_image_out;

    OpenCVCropImage()
        : d_image_in(_init("imageIn", "Input image to crop"))
        , d_firstpoint(_init("FirstPoint", "Upper-left crop corner in image pixel coordinates"))
        , d_secondpoint(_init("SecondPoint", "Lower-right crop corner in image pixel coordinates"))
        , d_image_out(_init("imageOut", "Cropped output image"))
    {
        addRequirementsConnected({&d_image_out, &d_image_in, &d_firstpoint, &d_secondpoint});
    }

    //-----------------------------------------------------------------
    // Exécuté à chaque modification des inputs
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification *) override {
        OpenCVImageData image_In = d_image_in.getValue();
        Vec2i first_point = d_firstpoint.getValue();
        Vec2i second_point = d_secondpoint.getValue();

        cv::Mat & matImageIn = image_In.asCVMat();

        OpenCVImageData & image_Out = d_image_out.beginEdit();
        cv::Mat matImageOut;
        matImageIn.copyTo(matImageOut);
        int m1 = first_point[0];
        int n1 = first_point[1];
        int m2 = second_point[0];
        int n2 = second_point[1];

        if(n2 > matImageOut.size().height){
            n2 = matImageOut.size().height;
            if(n1 > matImageOut.size().height) n1 = matImageOut.size().height;
        }
        if(m2 > matImageOut.size().width){
            m2 = matImageOut.size().width;
            if(m1 > matImageOut.size().width) m1 = matImageOut.size().width;
        }

        cv::Rect roiRect(m1, n1, m2 - m1, n2 - n1);

        if((m1 < m2) && (n1 < n2)) {
            if((roiRect.size().width < matImageOut.size().width) && (roiRect.size().height < matImageOut.size().height)) {
                cv::Mat roiImage = matImageOut(roiRect).clone();
                image_Out.asCVMat() = roiImage;
            } else if(roiRect.size().height < matImageOut.size().height) {
                cv::Rect roiRect2(m1, n1, matImageOut.size().width, n2 - n1);
                cv::Mat roiImage = matImageOut(roiRect2).clone();
                image_Out.asCVMat() = roiImage;
            } else if(roiRect.size().width < matImageOut.size().width) {
                cv::Rect roiRect2(m1, n1, m2 - m1, matImageOut.size().height);
                cv::Mat roiImage = matImageOut(roiRect2).clone();
                image_Out.asCVMat() = roiImage;
            } else {
                image_Out.asCVMat() = matImageOut;
            }
        } else {
            image_Out.asCVMat() = matImageOut;
        }

        d_image_out.endEdit();
    }
};

} // namespace assist::opencv::utils
