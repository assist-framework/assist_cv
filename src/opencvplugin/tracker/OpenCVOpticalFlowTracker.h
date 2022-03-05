#pragma once

#include <opencvplugin/BaseOpenCVTracker.h>
#include <opencvplugin/BaseOpenCVStreamer.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

#include <opencvplugin/utils/OpenCVMouseEvents.h>
#include <sofa/core/objectmodel/MouseEvent.h>
#include <sofa/core/objectmodel/KeypressedEvent.h>
#include <sofa/core/objectmodel/KeyreleasedEvent.h>
#include <sofa/core/visual/VisualParams.h>

#include <GL/glew.h>

#if CV_MAJOR_VERSION >= 3
namespace cv {
    template<typename T> using vector=std::vector<T>;
}
#endif

namespace sofa {

namespace opencvplugin {

namespace tracker {

/*!
* \class  OpenCVAbstractOpticalFlowTracker
* \brief basic interaface for optical flow tracking
*/
class OpenCVOpticalFlowTracker : public BaseOpenCVTracker {

public:

    SOFA_CLASS (OpenCVOpticalFlowTracker, BaseOpenCVTracker) ;

    typedef type::Mat3x3d ImagePosition;

    Data<TrackBar2> f_opticalsize;
    Data<int> f_opticaliter;
    Data<int> f_opticallevel;

    Data<CornersData> d_corners;
//    Data<ImagePosition> d_imagePosition;

    Data<ImageData> d_currImage;
    DataCallback c_callbackcurr;

    Data<ImageData> d_initImage;
    Data<sofa::type::vector<type::Vector2> > d_in;

    Data<bool> d_draw_features_out ;

    DataCallback c_callbackinit;
    DataCallback c_callbackUpdate;

    /*!
    * \fn OpenCVOpticalFlowTracker()
    * \brief component constructor
    */
    OpenCVOpticalFlowTracker()
        : f_opticalsize( initData(&f_opticalsize, TrackBar2(type::Vector2(64,64)), "winsize", "this"))
        , f_opticaliter( initData(&f_opticaliter, 100, "iter", "this"))
        , f_opticallevel( initData(&f_opticallevel, 3, "level", "this"))
        , d_corners(initData(&d_corners, "corners", "data link to corners"))
//        , d_imagePosition(initData(&d_imagePosition,"imagePosition", "Image position"))
        , d_currImage(initData(&d_currImage, "imageCurr", "Current image"))
        , d_initImage(initData(&d_initImage, "imagePrev", "Initial image"))
        , d_in(initData(&d_in, "in", "input position"))
        , d_draw_features_out (initData(&d_draw_features_out, "draw_pts", "draw tracked points"))
    {
        c_callbackcurr.addInput(&d_currImage);
        c_callbackcurr.addCallback(std::bind(&OpenCVOpticalFlowTracker::callback_curr_image,this));
        c_callbackcurr.addCallback(std::bind(&OpenCVOpticalFlowTracker::update,this));

        c_callbackinit.addInput(&d_initImage);
        c_callbackinit.addCallback(std::bind(&OpenCVOpticalFlowTracker::callback_init_image,this));
        c_callbackinit.addCallback(std::bind(&OpenCVOpticalFlowTracker::update,this));

        c_callbackUpdate.addInputs({&d_in,&f_opticalsize,&f_opticaliter,&f_opticallevel});
        c_callbackUpdate.addCallback(std::bind(&OpenCVOpticalFlowTracker::update,this));
    }

    void callback_curr_image() {
        copyToGray(d_currImage.getValue().getImage(),m_curr_image);
    }

    void callback_init_image() {
        copyToGray(d_initImage.getValue().getImage(),m_first_image);
    }

    bool parametersChecked () {
        if (m_curr_image.empty()) {
            std::cerr << "Current image is empty" << std::endl ;
            return false ;
        }
        if (m_first_image.empty()){
            m_curr_image.copyTo(m_first_image);
            std::cerr << "First image was empty" << std::endl ;
            // return;
        }
        if (m_curr_image.rows != m_first_image.rows) {
            std::cerr << "Number of rows is different in images" << std::endl ;
            return false;
        }
        if (m_curr_image.cols != m_first_image.cols) {
            std::cerr << "Number of columns is different in images" << std::endl ;
            return false ;
        }
        if (f_opticalsize.getValue()[0] <= 0 || f_opticalsize.getValue()[1] <= 0) {
            std::cerr << "Optical size is invalid " <<
                f_opticalsize.getValue()[0] << ":" <<
                f_opticalsize.getValue()[1] <<
            std::endl ;
            return false;
        }
        if (f_opticallevel.getValue() <= 0) {
            std::cerr << "optical level is invalid " << f_opticallevel.getValue() << std::endl ;
            return false;
        }
        return true ;
    }

    void update() {
        helper::AdvancedTimer::stepBegin("Optical Flow");

        //check for illegal values
        if (!parametersChecked ()) {
            return ;
        }

        //get points to track
        auto input = d_in.getValue() ;
        if (input.size() == 0) {
            return ;
        }
        cv::vector<cv::Point2f> features_in ;
        for (const auto pt : input) {
            features_in.push_back(cv::Point2f(pt[0], pt[1])) ;
        }

        //algorithm
        cv::vector<uchar> status;
        cv::vector<float> error;
        status.resize(features_in.size());
        error.resize(features_in.size());

        cv::Size size(f_opticalsize.getValue()[0],f_opticalsize.getValue()[1]);
        cv::TermCriteria criteria (
            cv::TermCriteria::MAX_ITER,
            f_opticaliter.getValue(),
            std::numeric_limits<double>::epsilon()
        ) ;

        unsigned level = f_opticallevel.getValue();
        cv::vector<cv::Point2f> features_out = features_in;

        //actual optical tracking
        cv::calcOpticalFlowPyrLK(
            m_first_image,
            m_curr_image ,
            features_in,
            features_out, // => output
            status,
            error,
            size,
            level,
            criteria
        );

        //push results to out vector
        sofa::type::vector<type::Vector2> & out = *d_out.beginEdit();
        out.clear();
        for (unsigned i=0;i<features_out.size();i++) {
            out.push_back(type::Vector2(features_out[i].x,features_out[i].y));
        }
        d_out.endEdit();

        helper::AdvancedTimer::stepEnd("Optical Flow");
    }

    void draw(const core::visual::VisualParams* vparams) {
//        type::Vector3 C = d_imagePosition.getValue()[0];
//        type::Vector3 X = d_imagePosition.getValue()[1];
//        type::Vector3 Y = d_imagePosition.getValue()[2];

        type::Vector3 C = d_corners.getValue().getOrigin() ; //d_imagePosition.getValue()[0];
        type::Vector3 X = d_corners.getValue().getX() ; //d_imagePosition.getValue()[1];
        type::Vector3 Y = d_corners.getValue().getY() ; //d_imagePosition.getValue()[2];

        double
            w = d_currImage.getValue().getImage().cols,
            h = d_currImage.getValue().getImage().rows ;

        /// draw tracked features
        if (d_draw_features_out.getValue()) {
            sofa::type::vector<type::Vector2> out = d_out.getValue() ;
            for (auto & pt : out) {
                sofa::type::Vector3 point = C + X * (pt[0]/w) + Y * (pt[1]/h) ;
                vparams->drawTool()->drawSphere(point, 0.0038);
            }
        }
    }

protected:
    cv::Mat m_curr_image;
    cv::Mat m_first_image;
};

///*!
//* \class  OpenCVOpticalFlowTracker
//* \brief tracks optical flow. featureSelector is a cv_window used for point selection
//*/
//class OpenCVOpticalFlowTracker : public OpenCVAbstractOpticalFlowTracker {

//public:

//    SOFA_CLASS (OpenCVOpticalFlowTracker, OpenCVAbstractOpticalFlowTracker) ;

//    virtual cv::vector<cv::Point2f> featureSelector() {
//        const sofa::type::vector<type::Vector2> & in = d_in.getValue();
//        if (in.empty()) {
////            // draw contour points
////            cv::namedWindow("pts") ;
////            std::vector<cv::Point> pts = utils::mouseevents::pointsDrawer(
////                "pts", m_curr_image) ;

////            // set them up to input
////            std::vector<type::Vector2> & ptsout = *d_in.beginEdit();
////            ptsout.clear();
////            for (auto pt : pts) {
////                ptsout.push_back(type::Vector2(pt.x, pt.y));
////            }
////            d_in.endEdit() ;
////            //return;
//        }

//        cv::vector<cv::Point2f> features_in;
//        for (unsigned i=0;i<in.size();i++) {
//            features_in.push_back(cv::Point(in[i][0],in[i][1]));
//        }

//        return features_in;
//    }
//};

///*!
//* \class  OpenCVOpticalFlowTracker2
//* \brief tracks optical flow.
//* Feature selection happens in Sofa_window
//* projective viewer must be used
//*/
//class OpenCVOpticalFlowTracker2 : public OpenCVAbstractOpticalFlowTracker {
//private :
//    bool locked ;
//public:

//    SOFA_CLASS (OpenCVOpticalFlowTracker2, OpenCVAbstractOpticalFlowTracker) ;

//    typedef type::Mat3x3d ImagePosition;
//    Data<ImagePosition> d_imagePosition;
//    Data<CornersData> d_corners ;

//    Data<bool> d_draw_features_out ;
//    Data<bool> d_locked ;

//    std::vector<cv::Point> m_points ;
//    int v_width, v_height ;

//    OpenCVOpticalFlowTracker2 ()
//        : OpenCVAbstractOpticalFlowTracker()
//        , d_imagePosition(initData(&d_imagePosition,"imagePosition", "Image position"))
//        , d_corners(initData(&d_corners, "corners", "data link to corners"))
//        , d_draw_features_out (initData(&d_draw_features_out, "draw_pts", "draw tracked points"))
//        , d_locked(initData(&d_locked, true, "locked", "is component locked"))
//    {
//        this->f_listening = true ;
//        locked = d_locked.getValue() ;
//        m_points.clear();
//        int viewport[4] ;
//        glGetIntegerv( GL_VIEWPORT, viewport );
//        v_width = viewport[2] ;
//        v_height = viewport[3] ;

//    }


//    virtual cv::vector<cv::Point2f> featureSelector() {
//        const std::vector<cv::Point> & pts = m_points ;
//        cv::vector<cv::Point2f> features_in;
//        //std::vector<type::Vector2> & in = *d_in.beginEdit();
//        //in.clear();
//        for (auto pt : pts) {
//            features_in.push_back(cv::Point(pt.x, pt.y));
//            //in.push_back(type::Vector2(pt.x, pt.y));
//        }
//        //d_in.endEdit() ;

//        return features_in;
//    }

//    void handleEvent(sofa::core::objectmodel::Event *event) {
//        if (sofa::core::objectmodel::KeypressedEvent * ev = dynamic_cast<sofa::core::objectmodel::KeypressedEvent*>(event)){
//            if (ev->getKey() == 'b' || ev->getKey() == 'B') {
//                locked = !locked ;
//                m_curr_image.copyTo(m_first_image);
//            } else if (ev->getKey() == 'z' || ev->getKey() == 'Z') {
//                if (m_points.size() > 0) {
//                    m_points.pop_back() ;
//                }
//            }
//        }
//        if (locked) return ;
//        if (sofa::core::objectmodel::MouseEvent * ev = dynamic_cast<sofa::core::objectmodel::MouseEvent*>(event)){
//            static bool rdown = false ;
//            static int num = 0 ;
//            if (ev->getState() == sofa::core::objectmodel::MouseEvent::LeftPressed) {
//            // save point coordinates
//                int x = ((double)ev->getPosX()/(double)v_width) *m_curr_image.cols,
//                    y = ((double)ev->getPosY()/(double)v_height)*m_curr_image.rows ;
//                m_points.push_back(cv::Point (x*41./40., y));
////                std::cout << "left : " << x << "," << y << std::endl ;
//            } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::Move) {
//            // mouse moved
//                if (rdown && num++ % 5 == 0) {
//                // save point coordinates
//                    int x = ((double)ev->getPosX()/(double)v_width) *m_curr_image.cols,
//                        y = ((double)ev->getPosY()/(double)v_height)*m_curr_image.rows ;
//                    m_points.push_back(cv::Point (x*41./40., y));
//                }
//            } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::RightPressed) {
//                rdown = !rdown ;
//            } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::RightReleased) {
//                num = 0 ;
//                rdown = !rdown ;
//            }
//        }
//    }

//    void draw(const core::visual::VisualParams* vparams) {

//        type::Vector3 C = d_imagePosition.getValue()[0];
//        type::Vector3 X = d_imagePosition.getValue()[1];
//        type::Vector3 Y = d_imagePosition.getValue()[2];
///*
//        type::Vector3 C = d_corners.getValue().getOrigin() ; //d_imagePosition.getValue()[0];
//        type::Vector3 X = d_corners.getValue().getX() ; //d_imagePosition.getValue()[1];
//        type::Vector3 Y = d_corners.getValue().getY() ; //d_imagePosition.getValue()[2];
//*/
//        double
//            w = m_curr_image.cols,
//            h = m_curr_image.rows ;

//        /// draw tracked features
//        if (d_draw_features_out.getValue()) {
//            sofa::type::vector<type::Vector2> out = d_out.getValue() ;
//            for (auto & pt : out) {
//                sofa::type::Vector3 point = C + X * (pt[0]/w) + Y * (pt[1]/h) ;
//                vparams->drawTool()->drawSphere(point, 0.004);
//                //cv::circle(m_curr_image, pt, 4, cv::Scalar(255,0,0)) ;
//            }
//        }
//        /// draw init points
//        if (!locked) {
//            for (cv::Point pt : m_points) {
//                sofa::type::Vector3 point = C + X * (pt.x/w) + Y * (pt.y/h) ;
//                // vparams->drawTool()->drawPoint(point, sofa::type::RGBAColor(0, 0, 255, 1));
//                vparams->drawTool()->drawSphere(point, 0.003);
//            }
//            // d_currImage.setValue(m_curr_image);
//        }
//    }
//};

}

}

}
