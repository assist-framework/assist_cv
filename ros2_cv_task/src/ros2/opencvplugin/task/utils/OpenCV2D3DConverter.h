#include <ros2/opencvplugin/data/OpenCVImageData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <ros2/flow/type/Mat.h>
#include <ros2/flow/ObjectFactory.h>
#include <ros2/flow/model/TaskNode.h>

namespace ros2::opencvplugin::tracker {


/*!
 * \class OpenCV2D3DConverter
 * \brief Tracker to convert 2D positions to 3D
 */
class OpenCV2D3DConverter : public flow::TaskNode {
public:

    typedef Mat3x3d ImagePosition;

	flow::DataLinkIn<std::vector<Vec2i> > d_input;
	flow::DataLinkOut<std::vector<Vector3> > d_output;
	flow::DataLinkIn<Vec3u> d_resolution;
	flow::DataLinkIn<CornersData > d_corners;

	flow::Params<double>   d_drawRadius;
	flow::Params<Vector4>  d_drawColor;

	/*!
	 * \fn OpenCV2D3DConverter()
	 * \brief component constructor
	 */
    OpenCV2D3DConverter()
	: d_input(initLink(&d_input, "input", "input 2D position"))
	, d_output(initLink(&d_output, "output", "output 3D position"))
	, d_resolution(initLink(&d_resolution, "resolution", "Image"))
    , d_corners(initLink(&d_corners, "corners", "data link to corners"))
	, d_drawRadius(initParams(&d_drawRadius, "drawRadius", "size of drawing (debug)"))
    , d_drawColor(initParams(&d_drawColor, Vector4(1,1,0,1), "drawColor", "color of drawing (debug)"))
    {
        d_input.addOption(flow::LinkOption::REQUIRED);
		d_corners.addOption(flow::LinkOption::REQUIRED);
		d_resolution.addOption(flow::LinkOption::REQUIRED);
	}

	void execute() override
	{
		Vector3 C = d_corners.getValue().getOrigin() ;
        Vector3 X = d_corners.getValue().getX() ;
        Vector3 Y = d_corners.getValue().getY() ;

        double w = d_resolution.getValue()[0];
        double h = d_resolution.getValue()[1];

        const std::vector<Vec2i> & in = d_input->getValue();
        std::vector<Vector3> & out = d_output->beginEdit();

		out.clear();
		for (unsigned i=0;i<in.size();i++) {
			double x = in[i][0];
			double y = in[i][1];
			out.push_back(C + X * (x/w) + Y * (y/h));
		}
		d_output->endEdit();
	}

};

//class OpenCV3Dto2DTracker : public OpenCVTracker<Vector3,Vector2> {
//public:

//    Data<Mat3x4> d_projectionMatrix;

//    OpenCV3Dto2DTracker()
//    : d_projectionMatrix( "projectionMatrix", Mat3x4(Vector4(1.0,0.0,0.0,0.0),
//                                                     Vector4(0.0,1.0,0.0,0.0),
//                                                     Vector4(0.0,0.0,1.0,0.0)), this)
//    {}

//    Vector2 get2DFrom3DPosition(const Vector3 & p) {
//        const Mat3x4 & P = d_projectionMatrix.getValue();

//        double rx = P[0][0] * p[0] + P[0][1] * p[1] + P[0][2] * p[2] + P[0][3];
//        double ry = P[1][0] * p[0] + P[1][1] * p[1] + P[1][2] * p[2] + P[1][3];
//        double rz = P[2][0] * p[0] + P[2][1] * p[1] + P[2][2] * p[2] + P[2][3];

//        return Vector2(rx,ry) * 1.0/rz;
//    }

//    void track(unsigned /*id*/,const cv::Mat & /*image*/,const std::vector<IN> & in,std::vector<OUT> & out) {
//        for (unsigned i=0;i<in.size();i++) {
//            out.push_back(get2DFrom3DPosition(in[i]));
//        }
//    }
//};


}
