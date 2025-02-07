#include <assist/opencv/task/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::opencv {

class OpenCVTrackerDebug : public core::TaskNode {
public:

	core::DataLinkIn<OpenCVImageData> d_imageIn;
	core::DataLinkOut<OpenCVImageData> d_imageOut;
	core::DataLinkIn<std::vector<Vec2i> > d_in;


    OpenCVTrackerDebug()
    : d_imageIn(initLink(&d_imageIn,"image", "Link to the image"))
	, d_imageOut(initLink(&d_imageOut,"debugImage", "Link to the image"))
	, d_in(initLink(&d_in, "in", "Output position of the tracker"))
	{
        installTask("execute", std::bind(&OpenCVTrackerDebug::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_imageOut,&d_imageIn,&d_in}))
        .addRequirements(core::TaskRequirement_DataValid::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnModification::create({ &d_imageIn,&d_in}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
	}

    void execute(core::TaskEvent *)
	{
        const std::vector<Vec2i> & in = d_in.getValue();

        const cv::Mat & in_image = d_imageIn.getValue().asCVMat();
        cv::Mat & out_image = d_imageOut.beginEdit().asCVMat();
        in_image.copyTo(out_image);
        for( size_t i = 0; i < in.size(); i++ ) {
            cv::Point2f p(in[i][0],in[i][1]);
            if (p.x>=0 && p.x<out_image.cols && p.y>=0 && p.y<out_image.rows)
            cv::circle(out_image,p, 2, cv::Scalar(255,0,0));
        }

        d_imageOut.endEdit();
    }
};

}
