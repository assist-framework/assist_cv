#pragma once

#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

/*!
 * \class OpenCVBlobTracker
 * \brief tracks blobs depending on tracked feature
 */
class OpenCVBlobTracker : public BaseOpenCVTracker {
public:

    SOFA_CLASS (OpenCVBlobTracker, BaseOpenCVTracker) ;

    Data<float> d_thresholdStep;
    Data<type::Vector2> d_threshold;
    Data<unsigned> d_minRepeatability;
    Data<float> d_minDistBetweenBlobs;

    Data<bool> d_filterByColor;
    Data<int> d_blobColor;

    Data<bool> d_filterByArea;
    Data<type::Vector2> d_area;

    Data<bool> d_filterByCircularity;
    Data<type::Vector2> d_circularity;

    Data<bool> d_filterByInertia;
    Data<type::Vector2> d_inertiaRatio;

    Data<bool> d_filterByConvexity;
    Data<type::Vector2> d_convexity;


    Data<ImageData> d_image;
    Data<ImageData> d_imageout;

    DataCallback c_track;

//http://www.learnopencv.com/wp-content/uploads/2015/02/BlobTest.jpg
    OpenCVBlobTracker()
    : d_thresholdStep(initData(&d_thresholdStep , (float) 10.0, "thresholdStep",  "this"))
    , d_threshold(initData(&d_threshold , type::Vector2(50.0,255), "tThreshold",  "this"))

    , d_minRepeatability(initData(&d_minRepeatability , (unsigned) 2, "minRepeatability", "this"))
    , d_minDistBetweenBlobs(initData(&d_minDistBetweenBlobs , (float)  10.0,"minDistBetweenBlobs", "this"))

    , d_filterByColor(initData(&d_filterByColor , false, "filterByColor", "this"))
    , d_blobColor(initData(&d_blobColor ,  100, "blobColor","this"))

    , d_filterByArea(initData(&d_filterByArea ,false,  "filterByArea", "this"))
    , d_area(initData(&d_area ,type::Vector2(25.0,255),  "area", "this"))

    , d_filterByCircularity(initData(&d_filterByCircularity , false, "filterByCircularity", "this"))
    , d_circularity(initData(&d_circularity , type::Vector2(0.8,255),"circularity",  "this"))

    , d_filterByInertia(initData(&d_filterByInertia , false, "filterByInertia", "this"))
    , d_inertiaRatio(initData(&d_inertiaRatio , type::Vector2(0.1,255), "inertiaRatio", "this"))

    , d_filterByConvexity(initData(&d_filterByConvexity , false, "filterByConvexity", "this"))
    , d_convexity(initData(&d_convexity , type::Vector2(0.95,255), "convexity", "this"))

    , d_image (initData(&d_image, "image", "this"))
    , d_imageout (initData(&d_imageout, "imgblob", "image with blobs on it")) {
        c_track.addInputs({&d_image,&d_thresholdStep,&d_threshold,&d_minRepeatability,&d_minDistBetweenBlobs,&d_filterByColor,&d_blobColor,&d_filterByArea,&d_area,&d_filterByCircularity,&d_circularity,&d_filterByInertia,&d_inertiaRatio,&d_filterByConvexity,&d_convexity});
        c_track.addCallback (std::bind(&OpenCVBlobTracker::update,this));
//        d_image.getValue().addDebugTrackbar(d_thresholdStep,255,1);
//        d_image.getValue().addDebugTrackbar(d_threshold,d_threshold.getValue()[1]);
//        d_image.getValue().addDebugTrackbar(d_minRepeatability,10,1);
//        d_image.getValue().addDebugTrackbar(d_minDistBetweenBlobs,255,1);

//        if (d_filterByColor.getValue()) d_image.getValue().addDebugTrackbar(d_blobColor,255);

//        if (d_filterByArea.getValue()) {
//            d_image.getValue().addDebugTrackbar(d_area,d_area.getValue()[1],1);
//            d_image.getValue().addDebugTrackbar(d_area,255,d_area.getValue()[0],1);
//        }

//        if (d_filterByCircularity.getValue()) d_image.getValue().addDebugTrackbar(d_circularity,d_circularity.getValue()[1],1);

//        if (d_filterByInertia.getValue()) d_image.getValue().addDebugTrackbar(d_inertiaRatio,d_inertiaRatio.getValue()[1],1);

//        if (d_filterByConvexity.getValue()) d_image.getValue().addDebugTrackbar(d_convexity,d_convexity.getValue()[1],1);
    }

    void update () {
        if (d_image.getValue().getImage().empty()) return;

        const cv::Mat & imageFrom = d_image.getValue().getImage() ;
        std::vector<type::Vector2> & out = *d_out.beginEdit();
        out.clear();

        track (imageFrom, out) ;

        d_out.endEdit();
    }

    void track(const cv::Mat & /*imageFrom*/, std::vector<type::Vector2> & out) {
        cv::Mat imageDest;
//        cv::cvtColor(imageFrom, imageDest, CV_RGBA2GRAY);
        copyToGray(d_image.getValue().getImage(),imageDest);

        // Setup SimpleBlobDetector parameters.
        cv::SimpleBlobDetector::Params params;

        // Change thresholds
        params.thresholdStep = d_thresholdStep.getValue();
        params.minThreshold = d_threshold.getValue()[0];
        params.maxThreshold = d_threshold.getValue()[1];
        params.minRepeatability = d_minRepeatability.getValue();
        params.minDistBetweenBlobs = d_minDistBetweenBlobs.getValue();

        params.filterByColor = d_filterByColor.getValue();
        params.blobColor = (unsigned char) d_blobColor.getValue();

        // Filter by Area.
        params.filterByArea = d_filterByArea.getValue();
        params.minArea = d_area.getValue()[0];
        params.maxArea = d_area.getValue()[1];

        // Filter by Circularity
        params.filterByCircularity = d_filterByCircularity.getValue();
        params.minCircularity = d_circularity.getValue()[0] / d_circularity.getValue()[1];
        params.maxCircularity = 1.0;

        // Filter by Inertia
        params.filterByInertia = d_filterByInertia.getValue();
        params.minInertiaRatio = d_inertiaRatio.getValue()[0] / d_inertiaRatio.getValue()[1];
        params.maxInertiaRatio = 1.0;

        // Filter by Convexity
        params.filterByConvexity = d_filterByConvexity.getValue();
        params.minConvexity = d_convexity.getValue()[0] / d_convexity.getValue()[1];
        params.maxConvexity = 1.0;

// #if CV_MAJOR_VERSION >=3
        cv::Ptr<cv::SimpleBlobDetector> detector=cv::SimpleBlobDetector::create(params);
// #else
// 		cv::SimpleBlobDetector detector(params);
// #endif

        // Storage for blobs
        std::vector<cv::KeyPoint> keypoints;

        // Detect blobs
// #if CV_MAJOR_VERSION >= 3
        detector->detect( imageDest, keypoints);
// #else
// 		detector.detect( imageDest, keypoints);
// #endif

        for( size_t i = 0; i < keypoints.size(); i++ ) {
            cv::Point2f & p = keypoints[i].pt;
            if (p.x>=0 && p.x<imageDest.cols && p.y>=0 && p.y<imageDest.rows)
            out.push_back(type::Vector2(p.x,p.y));
        }
        cv::Mat im_with_keypoints ;
        cv::drawKeypoints(
            imageDest,
            keypoints,
            im_with_keypoints,
            cv::Scalar(0,0,255),
            cv::DrawMatchesFlags::DRAW_RICH_KEYPOINTS
        );
        d_imageout.setValue (ImageData(im_with_keypoints)) ;
    }

    void draw(const core::visual::VisualParams* /*vparams*/) {
        // add possibility to visualize blobs
    }

//private:
//    cv::Mat m_grey_image;
};

}

}

}

