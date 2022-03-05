#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include "opencv2/highgui/highgui.hpp"
#include "opencv2/imgproc/imgproc.hpp"
#include "opencv2/opencv.hpp"
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

class OpenCVInitial2DTracker : public BaseOpenCVTracker {
public:
//    virtual void clickDebugParams(int x,int y,int event) {
//        if  ( event == cv::EVENT_LBUTTONDOWN ) {
//            sofa::helper::WriteAccessor<sofa::core::objectmodel::Data<std::vector<IN> > > features = this->m_indata.d_infeature;
//            features.push_back(Vector2(x,y));
//        } else if  ( event == cv::EVENT_RBUTTONDOWN ) {
//            sofa::helper::WriteAccessor<sofa::core::objectmodel::Data<std::vector<IN> > > features = this->m_indata.d_infeature;
//            Vector2 click(x,y);
//            std::vector<Vector2> copy;
//            for (unsigned i=0;i<features.size();i++) {
//                Vector2 point = features[i];
//                double norm = (point-click).norm() ;
//                if (norm > 1.0) copy.push_back(point);
//            }

//            features.clear();
//            for (unsigned i=0;i<copy.size();i++) features.push_back(copy[i]);
//        }

//        const char * window_name = this->getName().c_str();

//        if (d_debug.getValue()) {
//            for (unsigned i=0;i<m_indata.d_infeature.getValue().size();i++) {
//                Vector2 point = m_indata.d_infeature.getValue()[i];
//                cv::circle(imgDebug,cv::Point2f(point[0],point[1]),2, cv::Scalar(255,255,255));
//            }

//            cv::namedWindow(window_name,cv::WINDOW_NORMAL);
//            cv::setMouseCallback(window_name, CallBackMouseFunc, this);
//            cv::imshow(window_name,imgDebug);
//            for(unsigned i = 0; i < m_indata.d_infeature.getValue().size(); i++)
//                std::cout << m_indata.d_infeature.getValue()[i] << "   ";
//            printf("\n");
//        } else {
//            cv::destroyWindow(window_name);
//        }
//    }

//    static void CallBackMouseFunc(int event, int x, int y, int /*flags*/, void* obj)
//    {
//        OpenCVInitial2DTracker * tracker = ((OpenCVInitial2DTracker *) obj);
//        tracker->clickDebugParams(x,y,event);

//    }

//    void notifyImage() {
//        if (d_image.getValue().getImage().empty()) OpenCVTracker::notifyImage();
//    }

	SOFA_CLASS (OpenCVInitial2DTracker, BaseOpenCVTracker) ;
	
	Data<bool> d_update;
	Data<sofa::type::vector<type::Vector2> > d_in;
	Data<ImageData> d_image ;
	DataCallback c_inImg;

	OpenCVInitial2DTracker()
	: d_update(initData(&d_update, true , "update", "this")) 
	, d_in(initData(&d_in ,"input", "this"))
    , d_image (initData(&d_image, "image", "this")) {

        c_inImg.addInputs({&d_in,&d_image,&d_update});
        c_inImg.addCallback (std::bind(&OpenCVInitial2DTracker::update,this));
	}

	/*!
	 * \fn void update()
	 * \brief executes the tracker whenever a component's parameter is changed
	 */
	void update () {
		
		const cv::Mat & imageFrom = d_image.getValue().getImage() ;
		const std::vector<type::Vector2> & in = d_in.getValue() ;
		std::vector<type::Vector2> & out = *d_out.beginEdit();
		
		track (imageFrom, in, out) ;
		
		d_out.endEdit();
	}


	void track(const cv::Mat & imageFrom,const std::vector<type::Vector2> & in,std::vector<type::Vector2> & out) {
		if (d_update.getValue() || m_image.empty()) imageFrom.copyTo(m_image);

		for (unsigned i=0;i<in.size();i++) 
			out.push_back(in[i]);
	}

	const cv::Mat * getImage() {
		return &m_image;
	}

//    void handleEvent(Event * e) {
//        if (MouseEvent* ev = dynamic_cast<MouseLeftPressedEvent*>(e)) {
////            const cv::Mat & mat = d_image.getValue().getImage();

////            std::cout << "CLIC " << ev->x << " " << ev->y << " Mat: " << mat.cols << " " << mat.rows << std::endl;
////            if (mat.empty()) return;

//            std::vector<Vector2> & in = *d_indata.beginEdit();

//            in.push_back(Vector2(ev->x,ev->y));

//            d_indata.endEdit();
//        }
//    }

	cv::Mat m_image;

};



}

}

}
