#pragma once

#include <ros2/flow/BaseObject.h>
#include <ros2/flow/data/DataCallback.h>
#include <ros2/flow/type/Mat.h>
#include <Eigen/Core>
#include <Eigen/QR>
#include <opencv2/core/eigen.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <vector>
#include <ros2/flow/type/RigidTypes.h>
#include <ros2/flow/type/ProjectionTypes.h>
#include <ros2/image/ImageData.h>
#include <Eigen/Dense>

#if CV_MAJOR_VERSION >= 3
namespace cv {
template <typename T>
using vector = std::vector<T>;
}
#endif
using namespace ros2::flow;

namespace ros2::image {

//This class will neve be instantiated
//It must be defined in each plugin according to the desired type of image
template<>
class TInternalImageData<cv::Mat> : public InternalImageData {
public:

    typedef cv::Mat T;

    typedef std::shared_ptr<TInternalImageData<cv::Mat> > SPtr;

    TInternalImageData() {}

    TInternalImageData(InternalImageData::SPtr d) {
        if (d->channels()==1)
            m_data_cv = cv::Mat(d->height(),d->width(),CV_8UC1);
        else if (d->channels()==2)
            m_data_cv = cv::Mat(d->height(),d->width(),CV_8UC2);
        else if (d->channels()==3)
            m_data_cv = cv::Mat(d->height(),d->width(),CV_8UC3);
        else if (d->channels()==4)
            m_data_cv = cv::Mat(d->height(),d->width(),CV_8UC4);

//        std::cout << "COPY FROM OTHER POINTER c=" << d->channels() << " w=" << d->width() << " h=" << d->height() << std::endl;

        memcpy(m_data_cv.data,
               d->data(),
               d->width()*d->height()*d->channels()*sizeof(unsigned char));

    }

    unsigned width() const override { return m_data_cv.cols; }

    unsigned height() const override { return m_data_cv.rows; }

    unsigned channels() const override { return m_data_cv.channels(); }

    unsigned depth() const override { return 1; }

    const unsigned char * data() const override { return m_data_cv.data; }

    const T & cget() const { return m_data_cv; }

    T & get() { return m_data_cv; }

    InternalImageData::SPtr copy() const override {
        TInternalImageData<cv::Mat> * img = new TInternalImageData<cv::Mat>();
        img->m_data_cv = m_data_cv;
        return InternalImageData::SPtr(img);
    }

private:
    T m_data_cv;
};

}

namespace ros2::opencvplugin {

using Index = unsigned;

static inline cv::Mat sofa2cv(const Mat3x4 & sofa_src, size_t channels = 1) {
    cv::Mat mat(3, 4, CV_MAKETYPE(cv::DataType<double>::type, channels));
    memcpy(mat.data, sofa_src.ptr(), 3 * 4 * channels * sizeof(double));
    return mat;
}

static inline cv::Mat sofa2cv(const Mat3x3 & sofa_src, size_t channels = 1) {
    cv::Mat mat(3, 3, CV_MAKETYPE(cv::DataType<double>::type, channels));
    memcpy(mat.data, sofa_src.ptr(), 3 * 3 * channels * sizeof(double));
    return mat;
}

/**
 * @brief Convert SOFA vector to OpenCV matrix type.
 *
 * @tparam N
 * @tparam T
 * @param sofa_src
 * @return cv::Mat
 */
template <Index N, typename T>
static inline cv::Mat sofa2cv(Vec<N, T> sofa_src) {
    cv::Mat mat(1, N, CV_MAKETYPE(cv::DataType<T>::type, 1));
    memcpy(mat.data, sofa_src.ptr(), N * sizeof(T));
    return mat;
}

/**
 * @brief Creates a cv::Mat based in a SOFA std::vector<double>
 *
 * @tparam T
 * @param sofa_src
 * @param channels
 * @return cv::Mat
 */
template <typename T>
static inline cv::Mat sofa2cv(std::vector<T> sofa_src, size_t channels = 1) {
    cv::Mat mat(sofa_src.size(), 1, CV_MAKETYPE(cv::DataType<T>::type, channels));
    memcpy(mat.data, sofa_src.data(), sofa_src.size() * sizeof(T));
    return mat;
}

static inline std::vector<cv::Point2f> sofa2cv_points2f(std::vector<Vector2> sofa_src) {
    std::vector<cv::Point2f> points;
    for (const auto& point : sofa_src) {
        points.push_back(cv::Point2f(point[0], point[1]));
    }
    return points;
}

static inline std::vector<cv::Point3f> sofa2cv_points3f(std::vector<Vector3> sofa_src) {
    std::vector<cv::Point3f> points;
    for (const auto& point : sofa_src) {
        points.push_back(cv::Point3f(point[0], point[1], point[2]));
    }
    return points;
}


template <Index L, Index C, typename T>
static inline cv::Mat cv2sofa(flow::Mat<L, C, T>& sofa_src, size_t channels = 1) {
    cv::Mat mat(sofa_src.size(), 1, CV_MAKETYPE(cv::DataType<T>::type, channels));
    memcpy(mat.data, sofa_src.data(), sofa_src.size() * sizeof(T));
    return mat;
}

/**
 * @brief Copy OpenCV matrix to SOFA matrix.
 *
 *  Attention: before calling the function make sure cv::Mat::type() and T are the same.
 *
 *
 *  — sofa_dst dimension is conserved.
 *
 * @tparam L : lines template extracted from SOFA type
 * @tparam C : column template extracted from SOFA type
 * @tparam T : datatype template extracted from SOFA type
 * @param cv_src : OpenCV matrix source
 * @param sofa_dst : SOFA matrix destination
 */
template <Index L, Index C, typename T>
static inline void cv2sofa(const cv::Mat& cv_src, flow::Mat<L, C, T>& sofa_dst) {
    sofa_dst = flow::Mat<L, C, T>((T*)cv_src.data);
}

/**
 * @brief Copy OpenCV matrix data into a SOFA vector — sofa_dst dimension is conserved.
 *
 *  Attention: before calling the function make sure cv::Mat::type() and T are the same.
 *
 *
 * — sofa_dst dimension is conserved
 *
 * @tparam N
 * @tparam T
 * @param cv_src
 * @param sofa_dst
 */
template <Index N, typename T>
static inline void cv2sofa(const cv::Mat& cv_src, Vec<N, T>& sofa_dst) {
    sofa_dst = Vec<N, T>((T*)cv_src.data);
}

/**
 * @brief Copy OpenCV matrix data into a helper vector
 *
 *  Attention: before calling the function make sure cv::Mat::type() and T are the same.
 *
 *
 * Extra caution is needed since std::vector use dynamic allocation
 * ref: https://stackoverflow.com/a/56600115
 *
 * @tparam N
 * @tparam T
 * @param cv_src
 * @param sofa_dst
 */
template <typename T>
static inline void cv2sofa(const cv::Mat& cv_src, std::vector<T>& sofa_dst) {
    cv::Mat flat = cv_src.reshape(1, cv_src.total() * cv_src.channels());
    flat         = cv_src.isContinuous() ? flat : flat.clone();
    sofa_dst     = (std::vector<T>)flat;
}

/*!
 * \class flow::BaseObject
 * \brief Base class for opencv sofa component
 */
inline void copyToGray(const cv::Mat& imgFrom, cv::Mat& imgDest) {
    if (imgFrom.channels() == 1)
        imgFrom.copyTo(imgDest);
    else if (imgFrom.channels() == 3)
        cv::cvtColor(imgFrom, imgDest, cv::COLOR_RGB2GRAY);
    else if (imgFrom.channels() == 4)
        cv::cvtColor(imgFrom, imgDest, cv::COLOR_RGBA2GRAY);
    //        imgFrom.convertTo(imgDest,CV_8U);
}

inline void copyToRGB(const cv::Mat& imgFrom, cv::Mat& imgDest) {
    if (imgFrom.channels() == 1)
        cv::cvtColor(imgFrom, imgDest, cv::COLOR_GRAY2RGB);
    else if (imgFrom.channels() == 3)
        imgFrom.copyTo(imgDest);
    else if (imgFrom.channels() == 4)
        cv::cvtColor(imgFrom, imgDest, cv::COLOR_RGBA2RGB);
    //        imgFrom.convertTo(imgDest,cv::Vec3b::type);
}

/**
 * @brief Use OpenCV types from calib3d to represent 3D poses and interface with SOFA types
 *
 */
class PoseData {
   public:
    typedef Rigid3dTypes::Coord Rigid;

    PoseData() {}

    PoseData(const cv::Mat& rvec, const cv::Mat& tvec) {
        setRotation(rvec);
        setTranslation(tvec);
    }

    PoseData(Rigid pose) {
        Mat3x3 sofa_rot;
        pose.getOrientation().toMatrix(sofa_rot);

        std::vector<double> v ;
        v.push_back(pose.getCenter()[0]) ;
        v.push_back(pose.getCenter()[1]) ;
        v.push_back(pose.getCenter()[2]) ;
        cv::Mat rot  = sofa2cv(sofa_rot);
        cv::Mat tvec = sofa2cv(v);

        cv::Mat rvec;
        cv::Rodrigues(rot, rvec);

        setRotation(rvec);
        setTranslation(tvec);
    }

    /**
     * @brief Set translation property and ensures it is a 3x1 rotation vector
     *
     * @param tvec
     */
    void setTranslation(const cv::Mat& tvec) {
        tvec.convertTo(m_tvec, CV_64F);
        m_tvec = m_tvec.reshape(1, {3, 1});
        assert(m_rvec.total() == 3);
    }

    /**
     * @brief Set rotation property and ensures it is a 3x1 rotation vector
     *
     * @param rvec
     */
    void setRotation(const cv::Mat& rvec) {
        rvec.convertTo(m_rvec, CV_64F);
        // If its a matrix, transform to Rodrigues vector
        if (m_rvec.total() == 9) cv::Rodrigues(m_rvec, m_rvec);
        m_rvec = m_rvec.reshape(1, {3, 1});
        assert(m_rvec.total() == 3);
    }

    cv::Mat getTranslation() const { return m_tvec; }

    cv::Mat getRotation() const { return m_rvec; }

    /**
     * @brief Returns the PoseData corresponding to the inverse of this object.
     *
     * @return PoseData
     */
    PoseData inverse() const {
        cv::Mat rot, i_rot;
        cv::Rodrigues(m_rvec, rot);
        cv::transpose(rot, i_rot);
        return PoseData(i_rot, -(i_rot * m_tvec));
    }

    /**
     * @brief Returns true when pose information is defined, false otherwise
     *
     * @return true
     * @return false
     */
    bool isDefined() const { return (!m_tvec.empty() && !m_rvec.empty()); }

    /**
     * @brief Get the Rotation Matrix object
     *
     *  Returns a copy of the rotation matrix of the pose.
     *
     * @return cv::Mat
     */
    cv::Mat getRotationMatrix() const {
        if (!isDefined()) return cv::Mat();  //< if pose is not defined, return empty matrix
        cv::Mat rot;
        cv::Rodrigues(m_rvec, rot);
        return rot;
    }

    /**
     * @brief Get the Transform Matrix object
     *
     *   Copies rotation and translation information into a 4x4 homogeneous matrix.
     *
     *   Inspired by aruco::Marker::getTransformMatrix()
     *
     * @return cv::Mat T, a 4x4 homogeneous matrix
     */
    cv::Mat getTransformMatrix() const {
        if (!isDefined()) return cv::Mat();  //< if pose is not defined, return empty matrix
        cv::Mat T                       = cv::Mat::eye(4, 4, CV_64F);
        cv::Mat rot = getRotationMatrix();
        rot.copyTo(T(cv::Rect_<int>(0,0,3,3)));
        for (size_t i = 0; i < 3; i++) T.at<double>(i, 3) = m_tvec.ptr<double>(0)[i];
        return T;
    }

    /**
     * @brief Convert from PoseData to SOFA rigid type
     *
     * @return Rigid : SOFA type composed of a quaternion and a translation
     */
    Rigid getRigidPose() const {
        if (!isDefined()) return Rigid();  //< if pose is not defined, return empty matrix
        cv::Mat cv_pose = getTransformMatrix();
        // copy to matrix
        Mat4x4 h_pose;
        cv2sofa<4,4>(cv_pose, h_pose);
        // copy to pose
        Rigid pose;
        pose.fromMatrix(h_pose);
        return pose;
    }

    friend std::istream& operator>>(std::istream& in, PoseData& data) {
        data.m_rvec.create(3, 1, CV_64F);
        data.m_tvec.create(3, 1, CV_64F);
        // clang-format off
        in  >> data.m_rvec.at<double>(0, 0) >> data.m_rvec.at<double>(1, 0) >> data.m_rvec.at<double>(2, 0)
            >> data.m_tvec.at<double>(0, 0) >> data.m_tvec.at<double>(1, 0) >> data.m_tvec.at<double>(2, 0);
        // clang-format on
        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const PoseData& data) {
        if (!data.isDefined()) return out;  //< if pose is not defined, do nothing
        // clang-format off
        out << data.m_rvec.at<double>(0, 0) << " " << data.m_rvec.at<double>(1, 0) << " " << data.m_rvec.at<double>(2, 0) << " " 
            << data.m_tvec.at<double>(0, 0) << " " << data.m_tvec.at<double>(1, 0) << " " << data.m_tvec.at<double>(2, 0);
        // clang-format on
        return out;
    }

   private:
    cv::Mat m_rvec;  //< OpenCV rotation element -  3x1 rodrigues rotation vector
    cv::Mat m_tvec;  //< OpenCV translation element - 3x1 tranlation vector
};

struct CalibrationDataset {
    // vector of original images used for calibration
    std::vector<cv::Mat> m_images;
    // store vectors of 3D points for in the object frame
    std::vector<std::vector<cv::Point3f> > m_objectFeatures;
    // store vectors of 2D points in the image frame
    std::vector<std::vector<cv::Point2f> > m_imageFeatures;

    /**
     * @brief Add an data sample to CalibrationDataset
     *
     *  A source image and the image and object point pairs must be used as inputs.
     *
     * @param img : image source of the point pairs
     * @param img_pts : image frame points of each feature
     * @param obj_pts : object frame points of each feature
     */
    void addSample(const cv::Mat& img, std::vector<cv::Point2f>& img_pts, const std::vector<cv::Point3f>& obj_pts) {
        m_images.push_back(img);
        m_imageFeatures.push_back(img_pts);
        m_objectFeatures.push_back(obj_pts);
    }

    /**
     * @brief Clear all stored data.
     *
     */
    void clear() {
        m_images.clear();
        m_imageFeatures.clear();
        m_objectFeatures.clear();
    }
};

inline ExtrinsicMatrixData extrinsicsCV2GL(cv::Mat K, cv::Mat R, cv::Mat T) {
    // get 3d rot mat
    cv::Mat rotM(3, 3, CV_64F);
    if (R.total() == 9) {  // rotation matrix
        rotM = R;
    } else { // rodrigues rotation vector
        cv::Rodrigues(R, rotM);
    }

    // push tvec to transposed Mat
    cv::Mat rotMT = rotM.t();
    rotMT.push_back(T.reshape(1, 1));

    // transpose back, and multiply
    cv::Mat cvM = K * rotMT.t();

    Mat3x3d C;
    Vector3 translation;
    for (unsigned j=0;j<3;j++) {
        for (unsigned i=0;i<3;i++) {
            C[j][i] = cvM.at<double>(j,i);
        }
        translation[j] = cvM.at<double>(j,3);
    }

    Mat3x3d iC;
    if (! iC.invert(C)) std::cerr << "Non invertible matrix in IntrinsicMatrixData::extrinsicsCV2GL" << std::endl;

    Vector3 camera_pos = -iC * translation;
    Matrix3 sofaM;
    for (unsigned j=0;j<3;j++) {
        for (unsigned i=0;i<3;i++) {
            sofaM[i][j] = rotM.at<double>(j,i);
        }
    }
    Quatd camera_ori;
    camera_ori.fromMatrix(sofaM);

    return ExtrinsicMatrixData(camera_pos,camera_ori);
}


template <int C>
class TTrackBar {
   public:
    TTrackBar(const fixed_array<double, C>& val = fixed_array<double, C>(), double max = 255, double min = 0, int interval = 1)
        : m_max(max), m_min(min), m_val(val), m_interval(interval) {}

    friend std::istream& operator>>(std::istream& in, TTrackBar& t) {
        in >> t.m_val;
        return in;
    }

    /// Write to an output stream
    friend std::ostream& operator<<(std::ostream& out, const TTrackBar& t) {
        out << t.m_val;
        return out;
    }

    double operator[](int i) const { return m_val[i]; }

    void setVal(int i, double v) {
        if (v < m_min)
            v = m_min;
        else if (v > m_max)
            v = m_max;

        m_val[i] = v;
    }

    double min() const { return m_min; }

    double max() const { return m_max; }

    int interval() const { return m_interval; }

    void setInterval(double min, double max, int interval) const {
        m_min      = min;
        m_max      = max;
        m_interval = interval;
    }

   protected:
    double m_max, m_min;
    fixed_array<double, C> m_val;
    int m_interval;
};

template <>
class TTrackBar<1> {
   public:
    TTrackBar(double val = 0, double max = 255, double min = 0, int interval = 1) : m_max(max), m_min(min), m_val(val), m_interval(interval) {}

    void setVal(double v) {
        if (v < m_min)
            v = m_min;
        else if (v > m_max)
            v = m_max;

        m_val = v;
    }

    double getValue() const { return m_val; }

    operator double() const { return getValue(); }

    double operator=(double v) {
        setVal(v);
        return m_val;
    }

    double operator=(unsigned v) {
        setVal(v);
        return m_val;
    }

    bool inc() {
        if (m_val >= m_max) return false;
        m_val += m_interval;
        return true;
    }

    double min() const { return m_min; }

    double max() const { return m_max; }

    int interval() const { return m_interval; }

    void setInterval(double min, double max, int interval) const {
        m_min      = min;
        m_max      = max;
        m_interval = interval;
    }

    friend std::istream& operator>>(std::istream& in, TTrackBar<1>& t) {
        in >> t.m_val;
        return in;
    }

    /// Write to an output stream
    friend std::ostream& operator<<(std::ostream& out, const TTrackBar<1>& t) {
        out << t.m_val;
        return out;
    }

    double operator[](int /*i*/) const { return m_val; }

    void setVal(int /*i*/, double v) {
        if (v < m_min)
            v = m_min;
        else if (v > m_max)
            v = m_max;

        m_val = v;
    }

   protected:
    mutable double m_max, m_min;
    double m_val;
    mutable int m_interval;
};

typedef TTrackBar<1> TrackBar;
typedef TTrackBar<1> TrackBar1;
typedef TTrackBar<2> TrackBar2;
typedef TTrackBar<3> TrackBar3;

}  // namespace opencvplugin
