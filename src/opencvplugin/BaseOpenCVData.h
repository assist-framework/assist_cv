#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <sofa/core/objectmodel/DataCallback.h>
#include <sofa/defaulttype/DataTypeInfo.h>
#include <sofa/gui/qt/GenericWidget.h>
#include <sofa/type/Mat.h>
#include <Eigen/Core>
#include <opencv2/core/eigen.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <vector>
#include <sofa/type/RigidTypes.h>
#include <opencvplugin/SchedulerData.h>
#include <sofa/helper/logging/Messaging.h>
#include <sofa/type/RGBAColor.h>
#include <sofa/simulation/Node.h>

namespace sofa {

namespace opencvplugin {

using DataCallback  = sofa::core::objectmodel::DataCallback;

using Index = unsigned;

/**
 * @brief Convert SOFA matrix to OpenCV matrix type.
 *
 * @tparam L : lines template extracted from SOFA type
 * @tparam C : column template extracted from SOFA type
 * @tparam T : datatype template extracted from SOFA type
 * @param sofa_src : SOFA matrix source
 * @param channels : number of channels to encode the matrix (untested for channels != 1)
 * @return cv::Mat : OpenCV matrix copied from sofa_src data
 */
//template <Index L, Index C, typename T>
//static inline cv::Mat sofa2cv(const sofa::type::Mat<L, C, T> & sofa_src, size_t channels = 1) {
//    cv::Mat mat(L, C, CV_MAKETYPE(cv::DataType<T>::type, channels));
//    memcpy(mat.data, sofa_src.ptr(), L * C * channels * sizeof(T));
//    return mat;
//}


static inline cv::Mat sofa2cv(const sofa::type::Mat3x4 & sofa_src, size_t channels = 1) {
    cv::Mat mat(3, 4, CV_MAKETYPE(cv::DataType<double>::type, channels));
    memcpy(mat.data, sofa_src.ptr(), 3 * 4 * channels * sizeof(double));
    return mat;
}

static inline cv::Mat sofa2cv(const sofa::type::Mat3x3 & sofa_src, size_t channels = 1) {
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
static inline cv::Mat sofa2cv(sofa::type::Vec<N, T> sofa_src) {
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
static inline cv::Mat sofa2cv(sofa::type::vector<T> sofa_src, size_t channels = 1) {
    cv::Mat mat(sofa_src.size(), 1, CV_MAKETYPE(cv::DataType<T>::type, channels));
    memcpy(mat.data, sofa_src.data(), sofa_src.size() * sizeof(T));
    return mat;
}

static inline std::vector<cv::Point2f> sofa2cv_points2f(sofa::type::vector<type::Vector2> sofa_src) {
    std::vector<cv::Point2f> points;
    for (const auto& point : sofa_src) {
        points.push_back(cv::Point2f(point[0], point[1]));
    }
    return points;
}

static inline std::vector<cv::Point3f> sofa2cv_points3f(sofa::type::vector<type::Vector3> sofa_src) {
    std::vector<cv::Point3f> points;
    for (const auto& point : sofa_src) {
        points.push_back(cv::Point3f(point[0], point[1], point[2]));
    }
    return points;
}


template <Index L, Index C, typename T>
static inline cv::Mat cv2sofa(sofa::type::Mat<L, C, T>& sofa_src, size_t channels = 1) {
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
static inline void cv2sofa(const cv::Mat& cv_src, sofa::type::Mat<L, C, T>& sofa_dst) {
    sofa_dst = sofa::type::Mat<L, C, T>((T*)cv_src.data);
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
static inline void cv2sofa(const cv::Mat& cv_src, sofa::type::Vec<N, T>& sofa_dst) {
    sofa_dst = sofa::type::Vec<N, T>((T*)cv_src.data);
}

/**
 * @brief Copy OpenCV matrix data into a helper vector
 *
 *  Attention: before calling the function make sure cv::Mat::type() and T are the same.
 *
 *
 * Extra caution is needed since type::vector use dynamic allocation
 * ref: https://stackoverflow.com/a/56600115
 *
 * @tparam N
 * @tparam T
 * @param cv_src
 * @param sofa_dst
 */
template <typename T>
static inline void cv2sofa(const cv::Mat& cv_src, sofa::type::vector<T>& sofa_dst) {
    cv::Mat flat = cv_src.reshape(1, cv_src.total() * cv_src.channels());
    flat         = cv_src.isContinuous() ? flat : flat.clone();
    sofa_dst     = (sofa::type::vector<T>)flat;
}

/*!
 * \class sofa::core::objectmodel::BaseObject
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
    typedef sofa::type::Rigid3dTypes::Coord Rigid;

    PoseData() {}

    PoseData(const cv::Mat& rvec, const cv::Mat& tvec) {
        setRotation(rvec);
        setTranslation(tvec);
    }

    PoseData(Rigid pose) {
        sofa::type::Mat3x3 sofa_rot;
        pose.getOrientation().toMatrix(sofa_rot);

        sofa::type::vector<double> v ;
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
        sofa::type::Mat4x4 h_pose;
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

class IntrinsicMatrixData {
   public:
    IntrinsicMatrixData() : m_fx(0), m_s(0), m_x0(0), m_fy(0), m_y0(0) {}

    IntrinsicMatrixData(double fx, double s, double x0, double fy, double y0) : m_fx(fx), m_s(s), m_x0(x0), m_fy(fy), m_y0(y0) {}

    IntrinsicMatrixData(const type::Mat3x3& M) : m_fx(M[0][0]), m_s(M[0][1]), m_x0(M[0][2]), m_fy(M[1][1]), m_y0(M[1][2]) {}

    IntrinsicMatrixData(const type::Mat3x3& M, const sofa::type::vector<double>& distCoeff) : IntrinsicMatrixData(M) { m_distCoeff = distCoeff; }

    friend std::istream& operator>>(std::istream& in, IntrinsicMatrixData& d) {
        in >> d.m_fx >> d.m_s >> d.m_x0 >> d.m_fy >> d.m_y0 >> d.m_distCoeff;
        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const IntrinsicMatrixData& d) {
        out << d.m_fx << " " << d.m_s << " " << d.m_x0 << " " << d.m_fy << " " << d.m_y0 << " " << d.m_distCoeff;
        return out;
    }

    type::Mat3x3d getCameraMatrix() const {
        type::Mat3x3d K;

        K[0][0] = m_fx;
        K[0][1] = m_s;
        K[0][2] = m_x0;

        K[1][0] = 0;
        K[1][1] = m_fy;
        K[1][2] = m_y0;

        K[2][0] = 0;
        K[2][1] = 0;
        K[2][2] = 1;

        return K;
    }

    sofa::type::vector<double> getDistortionCoefficients() const { return m_distCoeff; }

    // // see https://strawlab.org/2011/11/05/augmented-reality-with-OpenGL
    // type::Mat4x4d toMatrix(double n, double f) const {
    //     type::Mat4x4d MP;

    // Isn't it transposed?

    //     MP[0][0] = m_fx;
    //     MP[1][0] = m_s;
    //     MP[2][0] = m_x0;
    //     MP[3][0] = 0;

    //     MP[0][1] = 0;
    //     MP[1][1] = m_fy;
    //     MP[2][1] = m_y0;
    //     MP[3][1] = 0;

    //     MP[0][2] = 0;
    //     MP[1][2] = 0;
    //     MP[2][2] = -(f+n)/(f-n);
    //     MP[3][2] = (-2.0*n*f)/(f-n);

    //     MP[0][3] = 0;
    //     MP[1][3] = 0;
    //     MP[2][3] = -1;
    //     MP[3][3] = 0;

    //     return MP;
    // }

    inline double getFx() const { return m_fx; }

    inline double getS() const { return m_s; }

    inline double getX0() const { return m_x0; }

    inline double getFy() const { return m_fy; }

    inline double getY0() const { return m_y0; }

    /**
     * @brief Returns true if m_fx, m_x0, m_fy, m_y0 are all non-zero, false otherwise
     *
     * @return true
     * @return false
     */
    inline bool isDefined() const { return !(getFx() == 0.0 || getX0() == 0.0 || getFy() == 0.0 || getY0() == 0.0); }

   private:
    double m_fx, m_s, m_x0, m_fy, m_y0;
    sofa::type::vector<double> m_distCoeff;
};

typedef sofa::type::Rigid3dTypes::Coord ExtrinsicMatrixData;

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

    type::Mat3x3d C;
    type::Vector3 translation;
    for (unsigned j=0;j<3;j++) {
        for (unsigned i=0;i<3;i++) {
            C[j][i] = cvM.at<double>(j,i);
        }
        translation[j] = cvM.at<double>(j,3);
    }

    type::Mat3x3d iC;
    if (! iC.invert(C)) std::cerr << "Non invertible matrix in IntrinsicMatrixData::extrinsicsCV2GL" << std::endl;

    type::Vector3 camera_pos = -iC * translation;
    type::Matrix3 sofaM;
    for (unsigned j=0;j<3;j++) {
        for (unsigned i=0;i<3;i++) {
            sofaM[i][j] = rotM.at<double>(j,i);
        }
    }
    type::Quatd camera_ori;
    camera_ori.fromMatrix(sofaM);

    return ExtrinsicMatrixData(camera_pos,camera_ori);
}


class ProjectionMatrixData {
   public:
    friend std::istream& operator>>(std::istream& in, ProjectionMatrixData& d) {
        in >> d.m_projectionMatrix;
        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const ProjectionMatrixData& d) {
        out << d.m_projectionMatrix;
        return out;
    }

    ProjectionMatrixData() : m_projectionMatrix(type::Mat3x4d(sofa::type::Vec4d(1.0, 0.0, 0.0, 0.0), sofa::type::Vec4d(0.0, 1.0, 0.0, 0.0), sofa::type::Vec4d(0.0, 0.0, 1.0, 0.0))) {}

    ProjectionMatrixData(const type::Mat3x4d& M) : m_projectionMatrix(M) {}

    ProjectionMatrixData(const type::Mat4x4d& P) : ProjectionMatrixData(type::Mat3x4d(P[0], P[1], P[2])) {}

    ProjectionMatrixData(const IntrinsicMatrixData& intrinsicMatrix, const ExtrinsicMatrixData& extrinsicMatrix) {
        type::Mat3x3d K;
        K = intrinsicMatrix.getCameraMatrix();

        type::Quatd camera_ori    = extrinsicMatrix.getOrientation();
        type::Vector3 camera_pos = extrinsicMatrix.getCenter();

        type::Quatd Orig = camera_ori;  // * type::Quat(type::Vector3(0,0,1),M_PI) *  type::Quat(type::Vector3(0,1,0),M_PI);
        type::Mat3x3d Rq;
        Orig.toMatrix(Rq);

        type::Mat3x3d C = K * Rq.transposed();
        type::Vector3 T = -C * camera_pos;

        type::Mat3x4d M;

        for (unsigned j = 0; j < 3; j++) {
            for (unsigned i = 0; i < 3; i++) {
                M[j][i] = C[j][i];
            }
            M[j][3] = T[j];
        }

        m_projectionMatrix = M;
    }

    type::Vector3 get3DFrom2DPosition(double x, double y, double depth) const {
        type::Mat3x3d C;
        type::Vector3 T;

        for (unsigned j = 0; j < 3; j++) {
            for (unsigned i = 0; i < 3; i++) {
                C[j][i] = m_projectionMatrix[j][i];
            }
            T[j] = m_projectionMatrix[j][3];
        }

        if (oneNorm(C) == 0) return type::Vector3();

        type::Mat3x3d iC;
        if (!iC.invert(C)) std::cerr << "Error non invertible matrix in ProjectionMatrixData::get3DFrom2DPosition" << std::endl;

        type::Vector3 camera_pos = -iC * T;

        return iC * type::Vector3(x, y, 1) * depth + camera_pos;
    }

    type::Vector2 get2DFrom3DPosition(const type::Vector3& p) const {
        const type::Mat3x4d& P = m_projectionMatrix;

        double rx = P[0][0] * p[0] + P[0][1] * p[1] + P[0][2] * p[2] + P[0][3];
        double ry = P[1][0] * p[0] + P[1][1] * p[1] + P[1][2] * p[2] + P[1][3];
        double rz = P[2][0] * p[0] + P[2][1] * p[1] + P[2][2] * p[2] + P[2][3];

        return type::Vector2(rx, ry) * 1.0 / rz;
    }

    const type::Mat3x4d& getMatrix() const { return m_projectionMatrix; }

    void decompose(type::Mat4x4d& MP, type::Mat4x4d& MM, type::Vec2u resolution, double zNear = 1.0, double zFar = 1000.0) const {
        decompose(MP, MM, resolution[0], resolution[1], zNear, zFar);
    }

    void decompose(type::Mat4x4d& MP, type::Mat4x4d& MM, unsigned width, unsigned height, double zNear = 1.0, double zFar = 1000.0) const {
        const type::Mat3x4d& M = m_projectionMatrix;

        if (width == 0) return;
        if (height == 0) return;
        if (M[0].norm() + M[1].norm() + M[2].norm() == 0.0) return;

        cv::Mat cvM = cv::Mat(3, 4, CV_32F), cvK = cv::Mat(3, 3, CV_32F), cvR = cv::Mat(3, 3, CV_32F), cvT = cv::Mat(4, 1, CV_32F);

        for (unsigned j = 0; j < 3; j++) {
            for (unsigned i = 0; i < 4; i++) {
                cvM.at<float>(j, i) = M[j][i];
            }
        }

        cv::decomposeProjectionMatrix(cvM, cvK, cvR, cvT);

        //Extrinsic
        type::Vector3 camera_pos = type::Vector3(cvT.at<float>(0, 0), cvT.at<float>(1, 0), cvT.at<float>(2, 0)) * 1.0 / cvT.at<float>(3, 0);

        type::Mat3x3d R;
        for (unsigned j = 0; j < 3; j++) {
            for (unsigned i = 0; i < 3; i++) {
                R[i][j] = cvR.at<float>(j, i);
            }
        }
        type::Quatd camera_ori;
        camera_ori.fromMatrix(R);
        camera_ori *= type::Quat(type::Vector3(0, 1, 0), -M_PI) * type::Quat(type::Vector3(0, 0, 1), -M_PI);

        type::Mat3x3d Rcam;
        camera_ori.toMatrix(Rcam);
        type::Mat3x3d iRcam = Rcam.transposed();

        type::Vector3 Pcam = -iRcam * camera_pos;

        for (unsigned int j = 0; j < 3; j++) {
            for (unsigned int i = 0; i < 3; i++) {
                MM[j][i] = Rcam[j][i];
            }

            MM[3][j] = Pcam[j];
            MM[j][3] = 0;
        }
        MM[3][3] = 1.0;


        //Intrinsic
        // see https://strawlab.org/2011/11/05/augmented-reality-with-OpenGL
        double fx = 2.0 * cvK.at<float>(0, 0) / width;
        double s  = -2.0 * cvK.at<float>(0, 1) / width;
        double x0 = (width - 2.0 * cvK.at<float>(0, 2) /*+ 2.0*d_oglCenter.getValue()[0]*/) / width;

        double fy = 2.0 * cvK.at<float>(1, 1) / height;
        double y0 = (-1.0 * height + 2.0 * cvK.at<float>(1, 2) /*+ 2.0*d_oglCenter.getValue()[1]*/) / height;

        double n = zNear;
        double f = zFar;

        MP[0][0] = fx;
        MP[1][0] = s;
        MP[2][0] = x0;
        MP[3][0] = 0;

        MP[0][1] = 0;
        MP[1][1] = fy;
        MP[2][1] = y0;
        MP[3][1] = 0;

        MP[0][2] = 0;
        MP[1][2] = 0;
        MP[2][2] = -(f + n) / (f - n);
        MP[3][2] = (-2.0 * n * f) / (f - n);

        MP[0][3] = 0;
        MP[1][3] = 0;
        MP[2][3] = -1;
        MP[3][3] = 0;



        cvM.release();
        cvK.release();
        cvR.release();
        cvT.release();
    }






   private:
    type::Mat3x4d m_projectionMatrix;
};

class CornersData {
   public:
    CornersData() {}

    CornersData(type::Vector3 O, type::Vector3 X, type::Vector3 Y) : m_origin(O), m_X(X), m_Y(Y) {}

    friend std::istream& operator>>(std::istream& in, CornersData& d) {
        in >> d.m_origin >> d.m_X >> d.m_Y;
        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const CornersData& d) {
        out << d.m_origin << " " << d.m_X << " " << d.m_Y;
        return out;
    }

    const type::Vector3& getOrigin() const { return m_origin; }

    const type::Vector3& getX() const { return m_X; }

    const type::Vector3& getY() const { return m_Y; }

   private:
    type::Vector3 m_origin, m_X, m_Y;
};

class ImageData {
   public:
    friend class QImageWidget;
    typedef unsigned char T;

    ImageData() {}
    ImageData(const cv::Mat& m) : m_image(m) {}

    cv::Mat& getImage() { return m_image; }

    operator cv::Mat &() { return getImage(); }

    const cv::Mat& getImage() const { return m_image; }

    operator const cv::Mat &() const { return getImage(); }

    unsigned width() const { return m_image.cols; }

    unsigned height() const { return m_image.rows; }

    friend std::istream& operator>>(std::istream& in, ImageData&) { return in; }

    friend std::ostream& operator<<(std::ostream& out, const ImageData&) { return out; }

   protected:
    cv::Mat m_image;
};

template <int C>
class TTrackBar {
   public:
    TTrackBar(const type::fixed_array<double, C>& val = type::fixed_array<double, C>(), double max = 255, double min = 0, int interval = 1)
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
    type::fixed_array<double, C> m_val;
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

namespace defaulttype {

//template <>
//struct DataTypeInfo<opencvplugin::ImageData> : public ImageTypeInfo<opencvplugin::ImageData> {
//    static std::string name() {
//        std::ostringstream o;
//        o << "ImageData";
//        return o.str();
//    }
//};

}  // namespace defaulttype

}  // namespace sofa
