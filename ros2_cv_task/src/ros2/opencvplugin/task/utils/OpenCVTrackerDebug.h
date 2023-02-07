#include <ros2/opencvplugin/task/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <ros2/opencvplugin/data/OpenCVImageData.h>
#include <ros2/flow/type/RangeData.h>
#include <ros2/flow/ObjectFactory.h>
#include <ros2/flow/model/TaskNode.h>

namespace ros2::opencvplugin::utils {

class OpenCVTrackerDebug : public flow::TaskNode {
public:

	flow::DataLinkIn<OpenCVImageData> d_imageIn;
	flow::DataLinkOut<OpenCVImageData> d_imageOut;
	flow::DataLinkIn<std::vector<Vec2i> > d_in;


    OpenCVTrackerDebug()
    : d_imageIn(initLink(&d_imageIn,"image", "Link to the image"))
	, d_imageOut(initLink(&d_imageOut,"debugImage", "Link to the image"))
	, d_in(initLink(&d_in, "in", "Output position of the tracker"))
	{
		d_imageIn.addOption(flow::LinkOption::REQUIRED);
		d_in.addOption(flow::LinkOption::REQUIRED);
	}

	void execute() override
	{
		const std::vector<Vec2i> & in = d_in->getValue();
        const cv::Mat & in_image = d_imageIn->getValue().asCVMat();
        cv::Mat & out_image = d_imageOut->beginEdit().asCVMat();
        in_image.copyTo(out_image);
        for( size_t i = 0; i < in.size(); i++ ) {
            cv::Point2f p(in[i][0],in[i][1]);
            if (p.x>=0 && p.x<out_image.cols && p.y>=0 && p.y<out_image.rows)
            cv::circle(out_image,p, 2, cv::Scalar(255,0,0));
        }

		d_imageOut->endEdit();
    }
};

}
