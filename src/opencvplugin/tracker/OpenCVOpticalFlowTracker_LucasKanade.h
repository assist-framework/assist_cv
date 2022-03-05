#pragma once

#include <opencvplugin/tracker/OpenCVOpticalFlowTracker.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

/*!
* \class  OpenCVAbstractOpticalFlowTracker_LK
* \brief basic interaface for optical flow tracking
*/
class OpenCVOpticalFlowTracker_LK : public OpenCVOpticalFlowTracker {

public:

    SOFA_CLASS (OpenCVOpticalFlowTracker_LK, OpenCVOpticalFlowTracker) ;

    OpenCVOpticalFlowTracker_LK ()
        : OpenCVOpticalFlowTracker()
    {
    }

    static float get_distance (cv::Point2f a, cv::Point2f b) {
        float x = cv::norm(a-b) ;
//        std::cout << a << " " << b << " = " << x << std::endl ;
        return x ;
    }

    void associate_features2corners(
        cv::vector<cv::Point2f> features_in,
        cv::vector<cv::Point2f> & p0,
        std::map<size_t, std::vector<size_t> > & mymap)
    {
        if (init) return ; // no need to do this everytime
        p0.clear() ;
        mymap.clear() ;
        cv::goodFeaturesToTrack(m_first_image, p0, 100, 0.3, 7, cv::Mat(), 7, false, 0.04) ;
        if (p0.size() == 0) return ;
        for (size_t i = 0 ; i < features_in.size() ; i++) {
            const cv::Point2f & point = features_in[i] ;
            mymap[i] = std::vector<size_t>() ;

            for (size_t j = 0 ; j < p0.size() ; j++) {
                const cv::Point2f & corner = p0[j] ;
                if (get_distance(point, corner) < 8) { //16 is max distance in pixels
                    mymap[i].push_back(j);
                }
            }
        }
        init = true ;
    }

    void update_prev(const cv::vector<cv::Point2f>& features_out)
    {
        // update previous frame with current
        m_curr_image.copyTo(m_first_image);
        corners = features_out ;
    }

    void update_output(const cv::vector<cv::Point2f> & features_out)
    {
        sofa::type::vector<type::Vector2> & out = *d_out.beginEdit();
        out.clear();
        for (unsigned i=0;i<features_out.size();i++) {
            out.push_back(type::Vector2(features_out[i].x,features_out[i].y));
        }
        d_out.endEdit();

    }

    cv::vector<cv::Point2f> calc_opticalflow()
    {
        //algorithm parameters
        cv::vector<uchar> status;
        cv::vector<float> error;
        status.resize(corners.size());
        error.resize(corners.size());

        cv::Size size(f_opticalsize.getValue()[0],f_opticalsize.getValue()[1]);
        cv::TermCriteria criteria (
            cv::TermCriteria::MAX_ITER,
            f_opticaliter.getValue(),
            std::numeric_limits<double>::epsilon()
        ) ;

        unsigned level = f_opticallevel.getValue();
        cv::vector<cv::Point2f> features_out = corners;

        //actual optical tracking
        cv::calcOpticalFlowPyrLK(
            m_first_image,
            m_curr_image ,
            corners,
            features_out, // => output
            status,
            error,
            size,
            level,
            criteria
        );
        return features_out;
    }

    void filter_results(cv::vector<cv::Point2f> & outpoints, const cv::vector<cv::Point2f> features_out)
    {
        outpoints.clear() ;
        for (auto & item : mymap) {
//            size_t p_id = item.first ;
            std::vector<size_t> c_ids = item.second ;

            cv::Point2f point_out (0.f, 0.f) ;
            size_t count = 0 ;
            for (size_t & i : c_ids) {
                if (get_distance(corners[i], features_out[i]) < 8) {
                    count ++ ;
                    point_out = point_out + features_out[i] ;
                }
            }
            if (count >= 1) {
                point_out /= (float)count ;
                outpoints.push_back(point_out);
            }
        }
    }

    void update() {
        helper::AdvancedTimer::stepBegin("Optical Flow Variation");

        if (!parametersChecked ()) {
        //check for illegal values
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

        // do this only once
        // get shi-thomasi corners for sparse features tracking
        associate_features2corners(features_in, corners, mymap);
        if (corners.size() == 0) {
        // there's no corners to track
            return ;
        }

        // optical flow estimation is done here
        cv::vector<cv::Point2f> features_out = calc_opticalflow();
        cv::vector<cv::Point2f> outpoints ;

        // filter results here
        // calc updated point position  p = mean(corners)
        // guard = (distance(corners[i], features_out[i]) < 16pix)
        filter_results(outpoints, features_out);

        //push results to out vector
        update_output(outpoints);
        update_prev(features_out);

        helper::AdvancedTimer::stepEnd("Optical Flow Variation");
    }

protected:

    std::map<size_t, std::vector<size_t> > mymap ;
    cv::vector<cv::Point2f> corners ;
    bool init ;

};

///*!
//* \class  OpenCVOpticalFlowTracker_LucasKanade
//* \brief tracks optical flow. featureSelector is a cv_window used for point selection
//*/
//class OpenCVOpticalFlowTracker_LucasKanade : public OpenCVAbstractOpticalFlowTracker_LK {

//public:

//    SOFA_CLASS (OpenCVOpticalFlowTracker_LucasKanade, OpenCVAbstractOpticalFlowTracker_LK) ;

//    virtual cv::vector<cv::Point2f> featureSelector() {
//        const sofa::type::vector<type::Vector2> & in = d_in.getValue();
//        if (in.empty()) {
//            // draw contour points
//            cv::namedWindow("pts") ;
//            std::vector<cv::Point> pts = utils::mouseevents::pointsDrawer(
//                "pts", d_currImage.getValue().getImage()) ;

//            // set them up to input
//            std::vector<type::Vector2> & ptsout = *d_in.beginEdit();
//            ptsout.clear();
//            for (auto pt : pts) {
//                ptsout.push_back(type::Vector2(pt.x, pt.y));
//            }
//            d_in.endEdit() ;
//            //return;
//        }

//        cv::vector<cv::Point2f> features_in;
//        for (unsigned i=0;i<in.size();i++) {
//            features_in.push_back(cv::Point(in[i][0],in[i][1]));
//        }

//        return features_in;
//    }
//};


///*!
//* \class  OpenCVOpticalFlowTracker_LucasKanade2
//* \brief tracks optical flow.
//* Feature selection happens in Sofa_window
//* projective viewer must be used
//*/
//class OpenCVOpticalFlowTracker_LucasKanade2 : public OpenCVAbstractOpticalFlowTracker_LK {
//private :
//    bool locked ;
//public:

//    SOFA_CLASS (OpenCVOpticalFlowTracker_LucasKanade2, OpenCVAbstractOpticalFlowTracker_LK) ;

//    typedef type::Mat3x3d ImagePosition;
//    Data<ImagePosition> d_imagePosition;
//    Data<CornersData> d_corners;

//    Data<bool> d_draw_features_out ;
//    Data<bool> d_locked ;

//    std::vector<cv::Point> m_points ;
//    int v_width, v_height ;

//	OpenCVOpticalFlowTracker_LucasKanade2 ()
//        : OpenCVAbstractOpticalFlowTracker_LK()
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
//                std::cout << "lk2" << locked << std::endl ;
//                d_locked.setValue(locked) ;
////                f_listening.setValue(!f_listening.getValue());
//                m_curr_image.copyTo(m_first_image);
//            } else if (ev->getKey() == 'z' || ev->getKey() == 'Z') {
//                if (m_points.size() > 0) {
//                    m_points.pop_back() ;
//                }
//            } else if (ev->getKey() == 'i' || ev->getKey() == 'I') {
//                init = false ;
//            }
//        }
//        if (locked) return ;
//        if (sofa::core::objectmodel::MouseEvent * ev = dynamic_cast<sofa::core::objectmodel::MouseEvent*>(event)){
//            std::cout << "mouseevent" << std::endl ;
//            static bool rdown = false ;
//            static int num = 0 ;
//            if (ev->getState() == sofa::core::objectmodel::MouseEvent::LeftPressed) {
//            // save point coordinates
//                int x = ((double)ev->getPosX()/(double)v_width) *d_currImage.getValue().getImage().cols,
//                    y = ((double)ev->getPosY()/(double)v_height)*d_currImage.getValue().getImage().rows ;
//                m_points.push_back(cv::Point (x*41./40., y));
////                std::cout << "left : " << x << "," << y << std::endl ;
//            } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::Move) {
//            // mouse moved
//                if (rdown && num++ % 5 == 0) {
//                // save point coordinates
//                    int x = ((double)ev->getPosX()/(double)v_width) *d_currImage.getValue().getImage().cols,
//                        y = ((double)ev->getPosY()/(double)v_height)*d_currImage.getValue().getImage().rows ;
//                    m_points.push_back(cv::Point (x*41./40., y));
////                    std::cout << "left : " << x << "," << y << std::endl ;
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
//            w = d_currImage.getValue().getImage().cols,
//            h = d_currImage.getValue().getImage().rows ;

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
//        if (!d_locked.getValue()) {
//            std::cout << "mp" << m_points.size() << std::endl ;
//            for (cv::Point pt : m_points) {
//                std::cout << "wh" << pt.x << " " << pt.y << std::endl ;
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
