#pragma once

#include <assist/opencv/task/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <algorithm>

namespace assist::opencv {

/*!
* \class  OpenCVAbstractOpticalFlowTracker
* \brief basic interaface for optical flow tracking
*/
class OpenCVOpticalFlowTracker : public BaseOpenCVTracker {
public:
    static const char* getDescription() {
        return "Track user-specified 2D points between reference and current images using pyramidal Lucas-Kanade optical flow.";
    }


    core::DataLinkIn<OpenCVImageData> d_currImage;
	core::DataLinkIn<OpenCVImageData> d_initImage;
    core::DataLinkOut<OpenCVImageData> d_outImage;
	core::DataLinkIn<std::vector<Vec2d> > d_in;
    // Native, typed output of successfully tracked subpixel positions.
    // Keep BaseOpenCVTracker::d_out for legacy consumers.
    core::DataOut<std::vector<Vec2d>> d_trackedPoints;

    core::Params<core::intRange2> p_opticalsize;
    core::Params<int> p_opticaliter;
    core::Params<int> p_opticallevel;

	core::Params<bool> p_draw_features_out ;

    /*!
    * \fn OpenCVOpticalFlowTracker()
    * \brief component constructor
    */
    OpenCVOpticalFlowTracker()
    : d_currImage(_init("imageCurr", "Current frame containing the features to track"))
    , d_initImage(_init("imagePrev", "Reference frame containing the initial feature points"))
    , d_outImage(_init("outImage", "Current frame annotated with tracked positions"))
    , d_in(_init("in", "Initial 2D point positions in reference image pixels"))
    , d_trackedPoints(_init(std::vector<Vec2d>{}, "trackedPoints", "Successfully tracked subpixel coordinates in the current frame"))
    , p_opticalsize(_init(core::intRange2({20,20}), "winsize", "Optical-flow search-window width and height in pixels"))
    , p_opticaliter(_init(100, "iter", "Maximum optimization iterations per pyramid level"))
    , p_opticallevel(_init(4, "level", "Number of additional pyramid levels"))
    , p_draw_features_out(_init("draw_pts", "draw tracked points"))
	, m_curr_imageChanges(0)
    , m_init_imageChanges(0) {

        // Outputs are optional consumers; only actual inputs are required.
        addRequirementsConnected({&d_in,&d_initImage,&d_currImage});
        addRequirementsDataValid({&d_in});
        addInputModification({&d_in,&d_initImage,&d_currImage,&p_opticalsize,&p_opticallevel,&p_opticaliter,&p_draw_features_out});
	}

    ~OpenCVOpticalFlowTracker() override {
        // The modification policy belongs to BaseOpenCVTracker. Its base-class
        // destructor runs after the derived tracker inputs and parameters have
        // already been destroyed, so unregister every watched field now.
        auto& policy = get_modification_policy();
        policy.delInput(&d_in);
        policy.delInput(&d_initImage);
        policy.delInput(&d_currImage);
        auto unregisterParam = [&policy](core::BaseParams& param) {
            if (auto* link = param.toConnectable())
                policy.delInput(link);
        };
        unregisterParam(p_opticalsize);
        unregisterParam(p_opticallevel);
        unregisterParam(p_opticaliter);
        unregisterParam(p_draw_features_out);
    }

    void callback_curr_image() {
        copyToGray(d_currImage.getValue().asCVMat(),m_curr_image);
    }

    void callback_init_image() {
        copyToGray(d_initImage.getValue().asCVMat(),m_first_image);
    }

    bool parametersChecked () {
        if((!d_in.isConnected()) || (!d_initImage.isConnected()) || (!d_currImage.isConnected()))
            return false;

        // During scene load, the scheduler has not necessarily decoded a
        // video frame yet. This is an expected state, not a scene warning.
        // Never replace the requested reference frame with the current frame:
        // doing so silently changes the optical-flow experiment.
        const cv::Mat current = d_currImage.getValue().asCVMat();
        const cv::Mat reference = d_initImage.getValue().asCVMat();
        if (current.empty() || reference.empty())
            return false;

        if (current.rows != reference.rows) {
            std::cerr << "Number of rows is different in images" << std::endl;
            return false;
        }
        if (current.cols != reference.cols) {
            std::cerr << "Number of columns is different in images" << std::endl;
            return false;
        }
        if (p_opticalsize.getValue()[0] <= 0 || p_opticalsize.getValue()[1] <= 0) {
            std::cerr << "Optical size is invalid " <<
                p_opticalsize.getValue()[0] << ":" <<
                p_opticalsize.getValue()[1] <<
            std::endl ;
            return false;
        }
        if (p_opticallevel.getValue() < 0) {
            std::cerr << "optical level is invalid " << p_opticallevel.getValue() << std::endl ;
            return false;
        }
        return true ;
    }

    void execute() override {
        //check for illegal values
        if (!parametersChecked ())
        {
            return ;
        }
        if(m_first_image.empty() ||
           d_initImage.getLinked()->getNbModification() != m_init_imageChanges)
        {
            m_init_imageChanges = d_initImage.getLinked()->getNbModification();
            callback_init_image();
        }

        if(m_curr_image.empty() ||
           d_currImage.getLinked()->getNbModification() != m_curr_imageChanges)
        {
            m_curr_imageChanges = d_currImage.getLinked()->getNbModification();
            callback_curr_image();
        }

        if (m_first_image.empty() || m_curr_image.empty()) return;
        cv::Mat flow_reference = m_first_image;
        cv::Mat flow_current = m_curr_image;
        if (flow_reference.channels() != 1 || flow_current.channels() != 1 ||
            flow_reference.depth() != flow_current.depth()) {
            std::cerr << "Optical flow requires matching grayscale image formats" << std::endl;
            return;
        }
        if (flow_reference.depth() != CV_8U) {
            if (flow_reference.depth() != CV_16U) {
                std::cerr << "Optical flow supports only 8- or 16-bit image inputs" << std::endl;
                return;
            }
            // Lucas-Kanade accepts only CV_8U. Use one intensity transform for
            // both DICOM frames so their relative brightness remains comparable.
            double reference_min = 0.0, reference_max = 0.0;
            double current_min = 0.0, current_max = 0.0;
            cv::minMaxLoc(flow_reference, &reference_min, &reference_max);
            cv::minMaxLoc(flow_current, &current_min, &current_max);
            const double minimum = std::min(reference_min, current_min);
            const double maximum = std::max(reference_max, current_max);
            const double scale = maximum > minimum ? 255.0 / (maximum - minimum) : 1.0;
            flow_reference.convertTo(flow_reference, CV_8U, scale, -minimum * scale);
            flow_current.convertTo(flow_current, CV_8U, scale, -minimum * scale);
        }

        //get points to track
        auto input = d_in.getValue() ;
        if (input.size() == 0) {
            auto& tracked = d_trackedPoints.beginEdit();
            tracked.clear();
            d_trackedPoints.endEdit();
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

        cv::Size size(p_opticalsize.getValue()[0],p_opticalsize.getValue()[1]);
        cv::TermCriteria criteria (
            cv::TermCriteria::COUNT + cv::TermCriteria::EPS,
            p_opticaliter.getValue(),
            std::numeric_limits<double>::epsilon()
        ) ;

        unsigned level = p_opticallevel.getValue();
        cv::vector<cv::Point2f> features_out = features_in;

        //actual optical tracking
        cv::calcOpticalFlowPyrLK(
            flow_reference,
            flow_current,
            features_in,
            features_out, // => output
            status,
            error,
            size,
            level,
            criteria
        );

        // Use the same successful tracks for the typed positions and overlay.
        // Failed Lucas-Kanade estimates must not be displayed as valid markers.
        cv::vector<cv::Point2f> valid_features;
        valid_features.reserve(features_out.size());
        {
            auto& tracked = d_trackedPoints.beginEdit();
            tracked.clear();
            tracked.reserve(features_out.size());
            for (std::size_t i = 0; i < features_out.size(); ++i) {
                if (i < status.size() && status[i]) {
                    tracked.push_back(Vec2d(features_out[i].x, features_out[i].y));
                    valid_features.push_back(features_out[i]);
                }
            }
            d_trackedPoints.endEdit();
        }

        // Maintain the historical integer link output when connected.
        if (d_out.isConnected()) {
            std::vector<Vector2>& out = d_out.beginEdit();
            out.clear();
            for (unsigned i = 0; i < features_out.size(); ++i)
                out.push_back(Vector2(features_out[i].x, features_out[i].y));
            d_out.endEdit();
        }

        // Annotation is optional and must not block position tracking.
        if (d_outImage.isConnected()) {
            OpenCVImageData& outImg = d_outImage.beginEdit();
            cv::Mat currentImage;
            d_currImage.getValue().asCVMat().copyTo(currentImage);
            outImg.asCVMat() = 255 - currentImage;
            if (p_draw_features_out.getValue())
                drawRectangle(outImg, valid_features, 20);
            d_outImage.endEdit();
        }
    }

    void drawRectangle(OpenCVImageData & image, std::vector<cv::Point2f> points, unsigned recSize){
        for (unsigned i = 0; i < points.size(); i++){

            // top left and bottom Right of the square to draw
            cv::Point topLeft(points[i].x -  recSize / 2, points[i].y - recSize / 2);
            cv::Point bottomRight(points[i].x + recSize / 2, points[i].y + recSize / 2);

            // Draw the square
            rectangle(image.asCVMat(),topLeft, bottomRight, cv::Scalar(0,0,255),2,8,0);
        }
    }

protected:
    cv::Mat m_curr_image;
    cv::Mat m_first_image;

	unsigned m_curr_imageChanges;
	unsigned m_init_imageChanges;



};

///*!
//* \class  OpenCVOpticalFlowTracker
//* \brief tracks optical flow. featureSelector is a cv_window used for point selection
//*/
//class OpenCVOpticalFlowTracker : public OpenCVAbstractOpticalFlowTracker {

//public:

//    virtual cv::vector<cv::Point2f> featureSelector() {
//        const std::vector<Vector2> & in = d_in.getValue();
//        if (in.empty()) {
////            // draw contour points
////            cv::namedWindow("pts") ;
////            std::vector<cv::Point> pts = utils::mouseevents::pointsDrawer(
////                "pts", m_curr_image) ;

////            // set them up to input
////            std::vector<Vector2> & ptsout = *d_in.beginEdit();
////            ptsout.clear();
////            for (auto pt : pts) {
////                ptsout.push_back(Vector2(pt.x, pt.y));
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

//    typedef Mat3x3d ImagePosition;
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
//        //std::vector<Vector2> & in = *d_in.beginEdit();
//        //in.clear();
//        for (auto pt : pts) {
//            features_in.push_back(cv::Point(pt.x, pt.y));
//            //in.push_back(Vector2(pt.x, pt.y));
//        }
//        //d_in.endEdit() ;

//        return features_in;
//    }

//    void handleEvent(core::Event *event) {
//        if (core::KeypressedEvent * ev = dynamic_cast<core::KeypressedEvent*>(event)){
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
//        if (core::MouseEvent * ev = dynamic_cast<core::MouseEvent*>(event)){
//            bool rdown = false ;
//            int num = 0 ;
//            if (ev->getState() == core::MouseEvent::LeftPressed) {
//            // save point coordinates
//                int x = ((double)ev->getPosX()/(double)v_width) *m_curr_image.cols,
//                    y = ((double)ev->getPosY()/(double)v_height)*m_curr_image.rows ;
//                m_points.push_back(cv::Point (x*41./40., y));
////                std::cout << "left : " << x << "," << y << std::endl ;
//            } else if (ev->getState() == core::MouseEvent::Move) {
//            // mouse moved
//                if (rdown && num++ % 5 == 0) {
//                // save point coordinates
//                    int x = ((double)ev->getPosX()/(double)v_width) *m_curr_image.cols,
//                        y = ((double)ev->getPosY()/(double)v_height)*m_curr_image.rows ;
//                    m_points.push_back(cv::Point (x*41./40., y));
//                }
//            } else if (ev->getState() == core::MouseEvent::RightPressed) {
//                rdown = !rdown ;
//            } else if (ev->getState() == core::MouseEvent::RightReleased) {
//                num = 0 ;
//                rdown = !rdown ;
//            }
//        }
//    }

//    void draw(const core::visual::VisualParams* vparams) {

//        Vector3 C = d_imagePosition.getValue()[0];
//        Vector3 X = d_imagePosition.getValue()[1];
//        Vector3 Y = d_imagePosition.getValue()[2];
///*
//        Vector3 C = d_corners.getValue().getOrigin() ; //d_imagePosition.getValue()[0];
//        Vector3 X = d_corners.getValue().getX() ; //d_imagePosition.getValue()[1];
//        Vector3 Y = d_corners.getValue().getY() ; //d_imagePosition.getValue()[2];
//*/
//        double
//            w = m_curr_image.cols,
//            h = m_curr_image.rows ;

//        /// draw tracked features
//        if (d_draw_features_out.getValue()) {
//            std::vector<Vector2> out = d_out.getValue() ;
//            for (auto & pt : out) {
//                Vector3 point = C + X * (pt[0]/w) + Y * (pt[1]/h) ;
//                vparams->drawTool()->drawSphere(point, 0.004);
//                //cv::circle(m_curr_image, pt, 4, cv::Scalar(255,0,0)) ;
//            }
//        }
//        /// draw init points
//        if (!locked) {
//            for (cv::Point pt : m_points) {
//                Vector3 point = C + X * (pt.x/w) + Y * (pt.y/h) ;
//                // vparams->drawTool()->drawPoint(point, RGBAColor(0, 0, 255, 1));
//                vparams->drawTool()->drawSphere(point, 0.003);
//            }
//            // d_currImage.setValue(m_curr_image);
//        }
//    }
//};
}
