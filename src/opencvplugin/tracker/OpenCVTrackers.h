//#include <opencvplugin/BaseOpenCVTracker.h>

//#include <opencv2/opencv.hpp>
//#include <opencv2/tracking.hpp>
//#include <opencv2/core/ocl.hpp>
//#include <opencv2/highgui.hpp>

//#include <sofa/core/ObjectFactory.h>

//namespace sofa {

//namespace opencvplugin {

//namespace tracker {

///*!
//* \class OpenCVTrackers
//* \brief tracks points in a bounding box
//*/
//class OpenCVTrackers : public BaseOpenCVTracker  {
//public:
	
//    SOFA_CLASS (OpenCVTrackers, BaseOpenCVTracker) ;

//	Data<sofa::type::vector<type::Vector2> > d_in;
//    Data<type::Vector2> d_bboxsize ;
//    DataCallback c_in ;

//	Data<ImageData> d_image ;
//	DataCallback c_inImg;

//    Data<std::string> d_trackertype ;
//    DataCallback c_ttype ;

//    cv::Ptr<cv::MultiTracker> tracker ;

//	/*!
//    * \fn OpenCVTrackers()
//	* \brief component's constructor
//	*/
//    OpenCVTrackers()
//        : d_in(initData(&d_in ,"input", "this"))
//        , d_bboxsize(initData(&d_bboxsize, type::Vector2(16, 16), "size", "Vec2 patch size"))
//        , d_image (initData(&d_image, "image", "this"))
//        , d_trackertype(initData(&d_trackertype, std::string("KCF"), "type", "tracker type"))
//        , tracker(cv::MultiTracker::create())
//    {
//        c_in.addInputs({&d_in, &d_bboxsize, &d_trackertype});
//        c_in.addCallback(std::bind(&OpenCVTrackers::setupMultiTracker,this));
//        c_inImg.addInputs({&d_image});
//        c_inImg.addCallback(std::bind(&OpenCVTrackers::update,this));
//	}

//    cv::Ptr<cv::Tracker> getTracker () {
//    #if (CV_MAJOR_VERSION < 3)
//        return Tracker::create(trackerType);
//    #else
//        std::string trackerType = d_trackertype.getValue() ;
//        if (trackerType == "BOOSTING")
//            return cv::TrackerBoosting::create();
//        if (trackerType == "MIL")
//            return cv::TrackerMIL::create();
//        if (trackerType == "KCF")
//            return cv::TrackerKCF::create();
//        if (trackerType == "TLD")
//            return cv::TrackerTLD::create();
//        if (trackerType == "MEDIANFLOW")
//            return cv::TrackerMedianFlow::create();
//        if (trackerType == "GOTURN")
//            return cv::TrackerGOTURN::create();
//        if (trackerType == "MOSSE")
//            return cv::TrackerMOSSE::create();
//        if (trackerType == "CSRT")
//            return cv::TrackerCSRT::create();
//    #endif
//    }
	
//	/*!
//	 * \fn void update()
//	 * \brief executes the tracker whenever a component's parameter is changed
//	 */
//	void update () {
		
//		const cv::Mat & imageFrom = d_image.getValue().getImage() ;
//		const std::vector<type::Vector2> & in = d_in.getValue() ;
//		std::vector<type::Vector2> & out = *d_out.beginEdit();
		
//        track (imageFrom, out) ;
		
//		d_out.endEdit();
//	}

//    void setupMultiTracker() {
//        const cv::Mat & imageFrom = d_image.getValue().getImage() ;
//        const std::vector<type::Vector2> & in = d_in.getValue();

//        // setup bboxes
//        //std::vector<cv::Rect> bboxes ;
//        //bboxes.clear();
//        for (const auto & pt_in : in) {
//            cv::Rect bbox (pt_in[0], pt_in[1], d_bboxsize.getValue()[0], d_bboxsize.getValue()[1]) ;
//            //bboxes.push_back(bbox);
//            tracker->add(getTracker(), imageFrom, bbox) ;
//        }
//    }

//    void track(const cv::Mat & imageFrom, std::vector<type::Vector2> & out) {
//        tracker->update(imageFrom) ;
//        out.clear() ;
//        for (auto && result : tracker->getObjects()) {
//            out.push_back(
//                type::Vector2(
//                    result.x + (int)(result.width/2.),
//                    result.y + (int)(result.height/2.)
//                )
//            );
//        }
//	}
//};

//SOFA_DECL_CLASS(OpenCVTrackers)

//int OpenCVTrackersClass = core::RegisterObject("OpenCVTrackers")
//.add<OpenCVTrackers>();

//}

//}

//}
