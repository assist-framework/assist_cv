#include <opencvplugin/BaseOpenCVData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <ros2/flow/type/Mat.h>
#include <ros2/flow/ObjectFactory.h>
#include <thread>

namespace ros2::opencvplugin::utils {

/*!
 * \class OpenCV2D3DConverter
 * \brief Tracker to convert 2D positions to 3D
 */
class OpenCVImageClick : public flow::BaseObject {
public:

    typedef Mat3x3d ImagePosition;

	Data<cv::Mat> d_image;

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
//            cv::namedWindow("this->getName()",cv::WINDOW_NORMAL);
//            cv::setMouseCallback("this->getName()", &OpenCVImageClick::CallBackFunc, this);
//            while (1) {
//                const cv::Mat & img = d_image.getValue();
//                if(img.empty()) continue;
//                cv::imshow("this->getName()", img);
//                cv::waitKey(100); // Wait for a keystroke in the window
//            }
//        });
        cv::namedWindow("image",cv::WINDOW_NORMAL);
        cv::setMouseCallback("image", &OpenCVImageClick::CallBackFunc, this);

    }

    void opencv() {
        const cv::Mat & img = d_image.getValue();
        if(img.empty()) return;

//        std::cout << "CALLBACK" << std::endl;

        //set the callback function for any mouse event

        cv::imshow("image", img);
        cv::waitKey(100); // Wait for a keystroke in the window
    }

    static void CallBackFunc(int event, int x, int y, int flags, void* userdata) {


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

    std::thread thread;
};

}
