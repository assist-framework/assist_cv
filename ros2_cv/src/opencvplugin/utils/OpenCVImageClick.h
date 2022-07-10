#include <opencvplugin/BaseOpenCVData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <ros2/flow/type/Mat.h>
#include <ros2/flow/ObjectFactory.h>
#include <thread>
#include <ros2/flow/helper/Scheduler.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

namespace ros2::opencvplugin::utils {

/*!
 * \class OpenCV2D3DConverter
 * \brief Tracker to convert 2D positions to 3D
 */
class OpenCVImageClick : public flow::BaseObject {
public:

    typedef Mat3x3d ImagePosition;

    Data<image::ImageData> d_image;

//	Data<double>   d_drawRadius;

	DataCallback c_callback;
	
	/*!
     * \fn OpenCVImageClick()
	 * \brief component constructor
	 */
    OpenCVImageClick()
    : d_image(initData(&d_image, "image", "Image")) {
        c_callback.addInputs({&d_image});
        c_callback.addCallback(std::bind(&OpenCVImageClick::opencv,this));
	}

    void init() {
//        //set the callback function for any mouse event
//        thread = std::thread([=]() {
//            cv::namedWindow(this->getName(),cv::WINDOW_NORMAL);
//            cv::setMouseCallback(this->getName(), &OpenCVImageClick::CallBackFunc, this);
//            while (1) {
//                cv::Mat img = d_image.getValue();
//                if(img.empty()) continue;
//                cv::imshow(this->getName(), img);
//                cv::waitKey(1); // Wait for a keystroke in the window
//            }
//        });

//        flow::helper::Scheduler::addCallback([=]() {
//            const cv::Mat & img = d_image.getValue();
//            if (img.empty()) return;
//            cv::namedWindow(this->getName(),cv::WINDOW_NORMAL);
//            std::cout << "process event" << std::endl;
//            cv::setMouseCallback(this->getName(), &OpenCVImageClick::CallBackFunc, this);
//            cv::imshow(this->getName(), img);
//            cv::waitKey(500); // Wait for a keystroke in the window
//        });
//        char * name = "glut";
//        int np = 0;
//        glutInit(&np, &name);
//        glutInitWindowSize(800, 600);
//        glutInitDisplayString("rgba depth>=16 double samples");
//        m_windId = glutCreateWindow(this->getName().c_str());


//        glutReshapeFunc ( _reshape );
//        glutDisplayFunc ( _display );
//        glutIdleFunc ( _idle );
//        glutMouseFunc ( _mouse );
//        glutMotionFunc ( _motion );
//        glutKeyboardFunc ( _keyboard );
//        glutSpecialFunc ( _special );
    }

//    static void _display() {
//        glClear ( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

//        glutSwapBuffers();
//    }

//    static void _mouse(int button, int state, int x, int y) {

//    }

//    static void _motion(int x, int y) {
//        std::cout << "MOTION " << x << " " << y << std::endl;
//    }

//    static void _idle() {

//        glutPostRedisplay();
//    }

    void opencv() {
//        const cv::Mat & img = d_image.getValue();
//        if(img.empty()) return;
//        cv::imshow("image", img);
//        cv::waitKey(1); // Wait for a keystroke in the window
    }

    static void CallBackFunc(int event, int x, int y, int /*flags*/, void* /*userdata*/) {


         if  ( event == cv::EVENT_LBUTTONDOWN )
         {
              std::cout << "Left button of the mouse is clicked - position (" << x << ", " << y << ")" << std::endl;
         }
         else if  ( event == cv::EVENT_RBUTTONDOWN )
         {
              std::cout << "Right button of the mouse is clicked - position (" << x << ", " << y << ")" << std::endl;
         }
         else if  ( event == cv::EVENT_MBUTTONDOWN )
         {
              std::cout << "Middle button of the mouse is clicked - position (" << x << ", " << y << ")" << std::endl;
         }
         else if ( event == cv::EVENT_MOUSEMOVE )
         {
              std::cout << "Mouse move over the window - position (" << x << ", " << y << ")" << std::endl;

         }
    }

private:
//    unsigned m_windId;
};

}
