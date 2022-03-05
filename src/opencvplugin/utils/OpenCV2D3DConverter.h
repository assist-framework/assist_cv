#include <opencvplugin/BaseOpenCVData.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <qopengl.h>
#include <sofa/type/Mat.h>
#include <sofa/core/visual/VisualParams.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {


namespace tracker {

/*!
 * \class OpenCV2D3DConverter
 * \brief Tracker to convert 2D positions to 3D
 */
class OpenCV2D3DConverter : public sofa::core::objectmodel::BaseObject {

public:
	
	SOFA_CLASS (OpenCV2D3DConverter, sofa::core::objectmodel::BaseObject) ;
	
	typedef type::Mat3x3d ImagePosition;

	Data<sofa::type::vector<type::Vector2> > d_input;
	Data<sofa::type::vector<type::Vector3> > d_output;
	Data<ImageData> d_image;
    Data<CornersData > d_corners;

	Data<double>   d_drawRadius;
	Data<sofa::type::RGBAColor>  d_drawColor;

	DataCallback c_callback;
	
	/*!
	 * \fn OpenCV2D3DConverter()
	 * \brief component constructor
	 */
        OpenCV2D3DConverter()
	: d_input(initData(&d_input, "input", "input 2D position"))
	, d_output(initData(&d_output, "output", "output 3D position"))
	, d_image(initData(&d_image, "image", "Image"))
    , d_corners(initData(&d_corners, "corners", "data link to corners"))
	, d_drawRadius(initData(&d_drawRadius, "drawRadius", "size of drawing (debug)"))
    , d_drawColor(initData(&d_drawColor, sofa::type::RGBAColor(1,1,0,1), "drawColor", "color of drawing (debug)")) {
        c_callback.addInputs({&d_input,&d_corners,&d_image});
        c_callback.addCallback(std::bind(&OpenCV2D3DConverter::update,this));
	}

	void update() {
        type::Vector3 C = d_corners.getValue().getOrigin() ;
        type::Vector3 X = d_corners.getValue().getX() ;
        type::Vector3 Y = d_corners.getValue().getY() ;

		double w = d_image.getValue().width();
		double h = d_image.getValue().height();

		const sofa::type::vector<type::Vector2> & in = d_input.getValue();
		sofa::type::vector<type::Vector3> & out = *d_output.beginEdit();

		out.clear();
		for (unsigned i=0;i<in.size();i++) {
			double x = in[i][0];
			double y = in[i][1];
			out.push_back(C + X * (x/w) + Y * (y/h));
		}
		d_output.endEdit();
	}

	void draw(const core::visual::VisualParams* vparams) {
		if (d_drawRadius.getValue() != 0.0) {
			glDisable(GL_LIGHTING);

			for (unsigned i=0;i<d_output.getValue().size();i++) {
				glColor3fv(d_drawColor.getValue().data());
				type::Vector3 p = d_output.getValue()[i];

				vparams->drawTool()->drawSphere(p,d_drawRadius.getValue());
				std::ostringstream convert;   // stream used for the conversion
				convert << i;      // insert the textual representation of 'Number' in the characters in the stream
				vparams->drawTool()->draw3DText(d_output.getValue()[i],d_drawRadius.getValue()*5,
												d_drawColor.getValue(),
												convert.str().c_str());
			}
		}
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

}

}
