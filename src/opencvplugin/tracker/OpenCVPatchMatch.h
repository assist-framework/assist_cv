#pragma once
#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

#include <boost/filesystem.hpp>

namespace sofa {

namespace opencvplugin {

namespace tracker {

/*!
 * \class OpenCVPatchMatch
 * \brief tracks patches using opencv template matcher depending on tracked feature
 * datas :
 *      image     : input image
 *      templates : path to folder containing the templates to search for
 *      threshold : threshold guarding a match (whether a patch matched or not)
 *      nmatches  : how many matches to look for
 *      output    : output image
 *      out       : output point cloud containing matching results
 */
class OpenCVPatchMatch : public BaseOpenCVTracker {
public:

    SOFA_CLASS (OpenCVPatchMatch, BaseOpenCVTracker) ;

    Data<ImageData> d_image ;
    Data<std::string> d_templatesPath ;
    Data<double> d_threshold ;
    Data<int> d_nMatches;
    Data<ImageData> d_output ;

    DataCallback c_image ;

    std::vector<cv::Mat> templatesVec ;

    OpenCVPatchMatch()
        : BaseOpenCVTracker()
        , d_image(initData(&d_image, "image", "input image"))
        , d_templatesPath(initData(&d_templatesPath, std::string(""), "templates", "path to templates directory"))
        , d_threshold(initData(&d_threshold, 0.001, "threshold", "accuracy in [0, 1]"))
        , d_nMatches (initData(&d_nMatches, 3, "nmatches", "number of matches to search for"))
        , d_output (initData(&d_output, "output", "output image"))
    {
        c_image.addInput(&d_image);
        c_image.addCallback(std::bind(&OpenCVPatchMatch::update, this));
        templatesVec = std::vector<cv::Mat> () ;
    }

    /// \brief loads templates from specified directory
    void init () {
        // read templates from specified directory
        std::string path = d_templatesPath.getValue() ;
        templatesVec.clear();
        for (const auto & entry : boost::filesystem::directory_iterator(path)) {
            std::cout << entry.path().string() << std::endl ;
            cv::Mat tmp = cv::imread(entry.path().string()) ;
            templatesVec.push_back(tmp);
        }
        update() ;
    }

    void update () {
        if (d_image.getValue().getImage().empty()) return;

        const cv::Mat & imageFrom = d_image.getValue().getImage() ;
        std::vector<type::Vector2> & out = *d_out.beginEdit();
        out.clear();

        track (imageFrom, out) ;

        d_out.endEdit();
    }

    void track(const cv::Mat & imageFrom, std::vector<type::Vector2> & out) {
        out.clear () ;
        // Source image to display
        cv::Mat img_display ;
        imageFrom.copyTo( img_display );

        // Create the result matrix
        int result_cols =  imageFrom.cols ;// - templ.cols + 1;
        int result_rows = imageFrom.rows ;// - templ.rows + 1;
        cv::Mat result ;
        result.create( result_rows, result_cols, CV_32FC1 );
        for (cv::Mat templ : templatesVec) {

            // Do the Matching and Normalize
            cv::matchTemplate( img_display, templ, result, cv::TM_SQDIFF_NORMED );
            cv::normalize( result, result, 0, 1, cv::NORM_MINMAX, -1, cv::Mat() );

            // get max matches if possible
            for (int i = 0 ; i < d_nMatches.getValue() ; ++i) {
                // get absolute min (because SQDIFF_NORMED is used) otherwise max
                double minVal, maxVal;
                cv::Point minLoc, maxLoc, matchLoc;
                cv::minMaxLoc( result, &minVal, &maxVal, &minLoc, &maxLoc, cv::Mat() );
                matchLoc = minLoc;

                // threshold guard
                if (result.at<float>(minLoc) > d_threshold.getValue()) {
                    // can't beat threshold
                    break ;
                } // then save result
                out.push_back(type::Vector2(minLoc.x,minLoc.y));

                //set and shrink template-mask size to avoid boundary violation
                int x=matchLoc.x-templ.cols/2;
                if(x<0) x=0;
                int y=matchLoc.y-templ.rows/2;
                if(y<0) y=0;

                // draw output rectangle
                cv::rectangle(
                    img_display,
                    matchLoc,
                    cv::Point( matchLoc.x + templ.cols , matchLoc.y + templ.rows ),
                    cv::Scalar(0, 255, 255), 2, 8, 0 );
                // fill image with rectangle to avoid duplicate results
                cv::rectangle(
                    result,
                    cv::Point(x, y) ,
                    cv::Point(matchLoc.x + templ.cols/2 , matchLoc.y + templ.rows/2 ),
                    cv::Scalar::all(1), 2, 8, 0 );
            }

            d_output.setValue(img_display) ;
        }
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

