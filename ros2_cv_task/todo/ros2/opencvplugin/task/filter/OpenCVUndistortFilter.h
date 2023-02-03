#include <GL/gl.h>
#include <ros2/flow/ObjectFactory.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <opencvplugin/BaseOpenCVFilter.h>
#include <ros2/flow/type/Mat.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace ros2::opencvplugin::filter {

/*!
 * \class OpenCVUndistortFilter
 * \brief Tracker to convert 2D positions to 3D
 */
class OpenCVUndistortFilter : public BaseOpenCVFilter {
public:

    typedef Mat3x3d ImagePosition;

    Data<std::vector<double> > d_distortionCoefficients;
    Data<ProjectionMatrixData> d_projectionMatrix;

    DataCallback c_callback;

    cv::Mat cvK;
    cv::Mat cvDisto;

    /*!
     * \fn OpenCVUndistortFilter()
     * \brief component constructor
     */
    OpenCVUndistortFilter()
        : d_distortionCoefficients(initData(&d_distortionCoefficients, "distortionCoefficients", "distortion coefficients"))
        , d_projectionMatrix(initData(&d_projectionMatrix, "projectionMatrix", "projection Matrix"))
    {
        c_image.addCallback(std::bind(&OpenCVUndistortFilter::update, this));
    }

    void init()
    {
        const ProjectionMatrixData& P = d_projectionMatrix.getValue();
        auto M = P.getMatrix();
        cv::Mat cvM = cv::Mat(3, 4, CV_32F);
        cv::Mat cvR = cv::Mat(3, 3, CV_32F);
        cv::Mat cvT = cv::Mat(4, 1, CV_32F);
        cvK = cv::Mat(3, 3, CV_32F);
        cvDisto = cv::Mat(d_distortionCoefficients.getValue().size(), 1, CV_32F);

        for (unsigned j = 0; j < 3; j++)
        {
            for (unsigned i = 0; i < 4; i++)
            {
                cvM.at<float>(j, i) = M[j][i];
            }
        }

        cv::decomposeProjectionMatrix(cvM, cvK, cvR, cvT);

        for (unsigned i = 0; i < d_distortionCoefficients.getValue().size(); i++)
        {
            cvDisto.at<float>(i, 0) = (float)d_distortionCoefficients.getValue()[i];
        }
    }

    void apply(const cv::Mat& imageFrom, cv::Mat& imageDest) {
        if(cvK.empty()||cvDisto.empty())
            return;

        cv::undistort(imageFrom, imageDest, cvK, cvDisto);
    }
};

}
