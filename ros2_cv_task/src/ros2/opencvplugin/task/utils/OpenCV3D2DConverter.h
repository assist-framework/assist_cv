#include <ros2/opencvplugin/data/OpenCVImageData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <ros2/flow/type/Mat.h>
#include <ros2/flow/ObjectFactory.h>
#include <ros2/flow/model/TaskNode.h>

namespace ros2::opencvplugin
{

/*!
 * \class OpenCV3D2DConverter
 * \brief Tracker to convert 2D positions to 3D
 */
	class OpenCV3D2DConverter : public flow::TaskNode {
	public:

		typedef Mat3x3d ImagePosition;

		flow::DataLinkIn<std::vector<Vector3> > d_input;
		flow::DataLinkIn<ProjectionMatrixData> d_projectionMatrix;
		flow::DataLinkOut<std::vector<Vec2i> > d_output;


		/*!
		 * \fn OpenCV3D2DConverter()
		 * \brief component constructor
		 */
		OpenCV3D2DConverter()
		: d_input(initLink(&d_input, "input", "input 2D position"))
		, d_output(initLink(&d_output, "output", "output 3D position"))
		, d_projectionMatrix(initLink(&d_projectionMatrix,"projectionMatrix","projection Matrix"))
		{
			d_input.addOption(LinkOption::REQUIRED);
			d_projectionMatrix.addOption(LinkOption::REQUIRED);
			d_output.addOption(LinkOption::REQUIRED);
		}

		virtual void execute() override
		{
			const std::vector<Vector3> & in = d_input->getValue();
			std::vector<Vec2i> & out = d_output->beginEdit();
			const ProjectionMatrixData & P = d_projectionMatrix->getValue();



			out.clear();
			for (unsigned i=0;i<in.size();i++) {
				out.push_back(P.get2DFrom3DPosition(in[i]));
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
