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
* \class  OpenCVAbstractORBMatcher
* \brief basic interaface for orb-flann matching
*/
class OpenCVAbstractORBMatcher : public BaseOpenCVTracker {

public:

    SOFA_CLASS (OpenCVAbstractORBMatcher, BaseOpenCVTracker) ;


    Data<ImageData> d_currImage;
    DataCallback c_callbackcurr;

    Data<ImageData> d_initImage;
    Data<sofa::type::vector<type::Vector2> > d_in;

    DataCallback c_callbackinit;
    DataCallback c_callbackUpdate;

    /*!
    * \fn OpenCVORBMatcher()
    * \brief component constructor
    */
    OpenCVAbstractORBMatcher()
    : d_currImage(initData(&d_currImage, "imageCurr", "Current image"))
    , d_initImage(initData(&d_initImage, "imagePrev", "Initial image"))
    , d_in(initData(&d_in, "in", "input position")) {
        c_callbackcurr.addInput(&d_currImage);
        c_callbackcurr.addCallback(std::bind(&OpenCVAbstractORBMatcher::callback_curr_image,this));
        c_callbackcurr.addCallback(std::bind(&OpenCVAbstractORBMatcher::update,this));

        c_callbackinit.addInput(&d_initImage);
        c_callbackinit.addCallback(std::bind(&OpenCVAbstractORBMatcher::callback_init_image,this));
        c_callbackinit.addCallback(std::bind(&OpenCVAbstractORBMatcher::update,this));
    }

    void callback_curr_image() {
        copyToGray(d_currImage.getValue().getImage(),m_curr_image);
    }

    void callback_init_image() {
        copyToGray(d_initImage.getValue().getImage(),m_first_image);
    }

    virtual cv::vector<cv::Point2f> featureSelector() = 0 ;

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
        return true ;
    }

    static float get_distance (cv::Point2f a, cv::Point2f b) {
        auto x = cv::norm(a-b) ;
//        std::cout << a << " " << b << " = " << x << std::endl ;
        return x ;
    }

    void associate_features2corners(
        cv::vector<cv::Point2f> features_in,
        cv::vector<cv::Point2f> & p0,
        std::map<size_t, std::vector<size_t> > & mymap)
    {
        if (init) return ; // no need to do this everytime
        mymap.clear() ;
        cv::goodFeaturesToTrack(m_first_image, p0, 100, 0.3, 7, cv::Mat(), 7, false, 0.04) ;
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

    cv::vector<cv::Point2f> calc_orbmatches()
    {
        //algorithm parameters
        cv::vector<cv::Point2f> features_out = corners;

        //actual orb matches computation happens here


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
        helper::AdvancedTimer::stepBegin("ORB Matching");

        //check for illegal values
        if (!parametersChecked ()) {
            return ;
        }

        //get points to track
        //must freeze frame
        cv::vector<cv::Point2f> features_in = featureSelector() ;
        if (features_in.size() == 0) {
            return ;
        }
        // do this only once
        // get shi-thomasi corners for sparse features tracking
        associate_features2corners(features_in, corners, mymap);

        // optical flow estimation is done here
        cv::vector<cv::Point2f> features_out = calc_orbmatches();
        cv::vector<cv::Point2f> outpoints ;

        // filter results here
        // calc updated point position  p = mean(corners)
        // guard = (distance(corners[i], features_out[i]) < 16pix)
        filter_results(outpoints, features_out);

        //push results to out vector
        update_output(outpoints);
        update_prev(features_out);

        helper::AdvancedTimer::stepEnd("ORB Matching");
    }

protected:
    cv::Mat m_curr_image;
    cv::Mat m_first_image;

    std::map<size_t, std::vector<size_t> > mymap ;
    cv::vector<cv::Point2f> corners ;
    bool init ;
};

/*!
* \class  OpenCVORBMatcher
* \brief tracks optical flow. featureSelector is a cv_window used for point selection
*/
class OpenCVORBMatcher : public OpenCVAbstractORBMatcher {

public:

    SOFA_CLASS (OpenCVORBMatcher, OpenCVAbstractORBMatcher) ;

    virtual cv::vector<cv::Point2f> featureSelector() {
        const sofa::type::vector<type::Vector2> & in = d_in.getValue();
        if (in.empty()) {
            // draw contour points
            cv::namedWindow("pts") ;
            std::vector<cv::Point> pts = utils::mouseevents::pointsDrawer(
                "pts", m_curr_image) ;

            // set them up to input
            std::vector<type::Vector2> & ptsout = *d_in.beginEdit();
            ptsout.clear();
            for (auto pt : pts) {
                ptsout.push_back(type::Vector2(pt.x, pt.y));
            }
            d_in.endEdit() ;
            //return;
        }

        cv::vector<cv::Point2f> features_in;
        for (unsigned i=0;i<in.size();i++) {
            features_in.push_back(cv::Point(in[i][0],in[i][1]));
        }

        return features_in;
    }
};

/*!
* \class  OpenCVORBMatcher2
* \brief tracks optical flow.
* Feature selection happens in Sofa_window
* projective viewer must be used
*/
class OpenCVORBMatcher2 : public OpenCVAbstractORBMatcher {

public:

    SOFA_CLASS (OpenCVORBMatcher2, OpenCVAbstractORBMatcher) ;

    typedef type::Mat3x3d ImagePosition;
    Data<ImagePosition> d_imagePosition;

    Data<bool> d_draw_features_out ;

    std::vector<cv::Point> m_points ;
    int v_width, v_height ;

    OpenCVORBMatcher2 ()
        : OpenCVAbstractORBMatcher()
        , d_imagePosition(initData(&d_imagePosition,"imagePosition", "Image position"))
        , d_draw_features_out (initData(&d_draw_features_out, "draw_pts", "draw tracked points"))
    {
        this->f_listening = true ;
        m_points.clear();
        int viewport[4] ;
        glGetIntegerv( GL_VIEWPORT, viewport );
        v_width = viewport[2] ;
        v_height = viewport[3] ;

    }


    virtual cv::vector<cv::Point2f> featureSelector() {
        const std::vector<cv::Point> & pts = m_points ;
        cv::vector<cv::Point2f> features_in;
        //std::vector<type::Vector2> & in = *d_in.beginEdit();
        //in.clear();
        for (auto pt : pts) {
            features_in.push_back(cv::Point(pt.x, pt.y));
            //in.push_back(type::Vector2(pt.x, pt.y));
        }
        //d_in.endEdit() ;

        return features_in;
    }

    void handleEvent(sofa::core::objectmodel::Event *event) {
        if (sofa::core::objectmodel::KeypressedEvent * ev = dynamic_cast<sofa::core::objectmodel::KeypressedEvent*>(event)){
            if (ev->getKey() == 'b' || ev->getKey() == 'B') {
                f_listening.setValue(!f_listening.getValue());
                m_curr_image.copyTo(m_first_image);
            } else if (ev->getKey() == 'z' || ev->getKey() == 'Z') {
                if (m_points.size() > 0) {
                    m_points.pop_back() ;
                }
            }
        }
        if (sofa::core::objectmodel::MouseEvent * ev = dynamic_cast<sofa::core::objectmodel::MouseEvent*>(event)){
            static bool rdown = false ;
            static int num = 0 ;
            if (ev->getState() == sofa::core::objectmodel::MouseEvent::LeftPressed) {
            // save point coordinates
                int x = ((double)ev->getPosX()/(double)v_width) *m_curr_image.cols,
                    y = ((double)ev->getPosY()/(double)v_height)*m_curr_image.rows ;
                m_points.push_back(cv::Point (x*41./40., y));
//                std::cout << "left : " << x << "," << y << std::endl ;
            } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::Move) {
            // mouse moved
                if (rdown && num++ % 5 == 0) {
                // save point coordinates
                    int x = ((double)ev->getPosX()/(double)v_width) *m_curr_image.cols,
                        y = ((double)ev->getPosY()/(double)v_height)*m_curr_image.rows ;
                    m_points.push_back(cv::Point (x*41./40., y));
                }
            } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::RightPressed) {
                rdown = !rdown ;
            } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::RightReleased) {
                num = 0 ;
                rdown = !rdown ;
            }
        }
    }

    void draw(const core::visual::VisualParams* vparams) {
        type::Vector3 C = d_imagePosition.getValue()[0];
        type::Vector3 X = d_imagePosition.getValue()[1];
        type::Vector3 Y = d_imagePosition.getValue()[2];
        double
            w = m_curr_image.cols,
            h = m_curr_image.rows ;

        /// draw tracked features
        if (d_draw_features_out.getValue()) {
            sofa::type::vector<type::Vector2> out = d_out.getValue() ;
            for (auto & pt : out) {
                sofa::type::Vector3 point = C + X * (pt[0]/w) + Y * (pt[1]/h) ;
                vparams->drawTool()->drawSphere(point, 0.004);
                //cv::circle(m_curr_image, pt, 4, cv::Scalar(255,0,0)) ;
            }
        }
        /// draw init points
        if (f_listening.getValue()) {
            for (cv::Point pt : m_points) {
                sofa::type::Vector3 point = C + X * (pt.x/w) + Y * (pt.y/h) ;
                // vparams->drawTool()->drawPoint(point, sofa::type::RGBAColor(0, 0, 255, 1));
                vparams->drawTool()->drawSphere(point, 0.003);
            }
            // d_currImage.setValue(m_curr_image);
        }
    }

};

}

}

}
