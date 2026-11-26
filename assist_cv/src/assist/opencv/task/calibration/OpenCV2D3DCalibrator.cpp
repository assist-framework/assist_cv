#include "OpenCV2D3DCalibrator.h"
#include <assist/core/ObjectFactory.h>
#include <assist/core/helper/FileRepository.h>
#include <cmath>
#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <system_error>
#include <fstream>
#include <string>
#include <sstream>
#include <utility>

namespace assist::opencv::calibration {

OpenCVRecordedIntrinsicCalibration::OpenCVRecordedIntrinsicCalibration()
    : p_imageDirectory(_init(core::Filename{}, "imageDirectory", "Directory of checkerboard acquisitions, or an existing image within that directory"))
    , p_patternWidth(_init(8, "patternWidth", "Number of inner checkerboard corners across"))
    , p_patternHeight(_init(6, "patternHeight", "Number of inner checkerboard corners down"))
    , p_squareSize(_init(0.024, "squareSize", "Checkerboard square width in metres"))
    , p_intrinsicGuess(_init(Vec4d(0.0, 0.0, 0.0, 0.0), "intrinsicGuess", "Historical fx fy cx cy initial guess"))
    , p_distortionGuess(_init(std::vector<double>{}, "distortionGuess", "Historical k1 k2 p1 p2 k3 initial guess"))
    , d_cameraMatrix(_init(std::vector<double>{}, "cameraMatrix", "Newly estimated 3x3 intrinsics, row-major; empty without sufficient observations"))
    , d_distortion(_init(std::vector<double>{}, "distortion", "Newly estimated OpenCV distortion coefficients"))
    , d_usedViews(_init(0, "usedViews", "Number of original images with a detected checkerboard"))
    , d_reprojectionRms(_init(0.0, "reprojectionRms", "OpenCV reprojection RMS in pixels, valid only when usedViews >= 3"))
{
    addInputModification({&p_imageDirectory, &p_patternWidth, &p_patternHeight,
                          &p_squareSize, &p_intrinsicGuess, &p_distortionGuess});
}

OpenCVRecordedIntrinsicCalibration::~OpenCVRecordedIntrinsicCalibration() {
    auto& policy = get_modification_policy();
    policy.delInput(&p_imageDirectory);
    policy.delInput(&p_patternWidth);
    policy.delInput(&p_patternHeight);
    policy.delInput(&p_squareSize);
    policy.delInput(&p_intrinsicGuess);
    policy.delInput(&p_distortionGuess);
}

void OpenCVRecordedIntrinsicCalibration::execute(bool reportErrors) {
    d_cameraMatrix.setValue(std::vector<double>{});
    d_distortion.setValue(std::vector<double>{});
    d_usedViews.setValue(0);
    d_reprojectionRms.setValue(0.0);

    const auto& filename = p_imageDirectory.getValue();
    if (filename.empty()) {
        if (reportErrors)
            std::cerr << "[INTRINSIC] missing original checkerboard image directory" << std::endl;
        return;
    }
    // Filename resolves existing files, whereas a directory may be rejected
    // before its value reaches this component. An existing image is therefore
    // accepted as an anchor for its containing acquisition directory.
    std::filesystem::path directory(filename.getFullPath());
    std::error_code error;
    if (std::filesystem::is_regular_file(directory, error))
        directory = directory.parent_path();
    error.clear();
    if (!std::filesystem::is_directory(directory, error)) {
        if (reportErrors)
            std::cerr << "[INTRINSIC] missing checkerboard image directory: " << directory.string() << std::endl;
        return;
    }
    const int width = p_patternWidth.getValue();
    const int height = p_patternHeight.getValue();
    const double squareSize = p_squareSize.getValue();
    if (width < 2 || height < 2 || squareSize <= 0.0) {
        if (reportErrors)
            std::cerr << "[INTRINSIC] invalid checkerboard dimensions or square size" << std::endl;
        return;
    }

    std::vector<std::filesystem::path> images;
    for (std::filesystem::directory_iterator it(directory, error), end; !error && it != end; it.increment(error)) {
        if (!it->is_regular_file()) continue;
        std::string ext = it->path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (ext == ".png" || ext == ".jpg" || ext == ".jpeg" || ext == ".bmp" || ext == ".tif" || ext == ".tiff")
            images.push_back(it->path());
    }
    if (error) {
        if (reportErrors)
            std::cerr << "[INTRINSIC] cannot enumerate image directory: " << error.message() << std::endl;
        return;
    }
    std::sort(images.begin(), images.end());

    const cv::Size pattern(width, height);
    std::vector<cv::Point3f> board;
    board.reserve(static_cast<std::size_t>(width * height));
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
            board.emplace_back(static_cast<float>(x * squareSize), static_cast<float>(y * squareSize), 0.0f);
    std::vector<std::vector<cv::Point3f>> objectPoints;
    std::vector<std::vector<cv::Point2f>> imagePoints;
    cv::Size imageSize;
    for (const auto& path : images) {
        cv::Mat gray = cv::imread(path.string(), cv::IMREAD_GRAYSCALE);
        if (gray.empty()) continue;
        if (imageSize.width == 0) imageSize = gray.size();
        if (gray.size() != imageSize) {
            if (reportErrors)
                std::cerr << "[INTRINSIC] inconsistent image resolution: " << path.string() << std::endl;
            return;
        }
        std::vector<cv::Point2f> corners;
        if (!cv::findChessboardCorners(gray, pattern, corners,
                cv::CALIB_CB_ADAPTIVE_THRESH | cv::CALIB_CB_NORMALIZE_IMAGE)) continue;
        cv::cornerSubPix(gray, corners, cv::Size(11,11), cv::Size(-1,-1),
            cv::TermCriteria(cv::TermCriteria::EPS | cv::TermCriteria::COUNT, 30, 0.001));
        objectPoints.push_back(board);
        imagePoints.push_back(std::move(corners));
    }
    d_usedViews.setValue(static_cast<int>(imagePoints.size()));
    if (imagePoints.size() < 3) {
        if (reportErrors)
            std::cerr << "[INTRINSIC] insufficient real checkerboard views: detected="
                      << imagePoints.size() << " required=3 images=" << images.size() << std::endl;
        return;
    }

    const auto guess = p_intrinsicGuess.getValue();
    const bool hasGuess = guess[0] > 0.0 && guess[1] > 0.0;
    cv::Mat K = cv::Mat::eye(3, 3, CV_64F);
    K.at<double>(0, 0) = hasGuess ? guess[0] : static_cast<double>(imageSize.width);
    K.at<double>(1, 1) = hasGuess ? guess[1] : static_cast<double>(imageSize.height);
    K.at<double>(0, 2) = hasGuess ? guess[2] : (imageSize.width - 1) * 0.5;
    K.at<double>(1, 2) = hasGuess ? guess[3] : (imageSize.height - 1) * 0.5;
    cv::Mat D = cv::Mat::zeros(5,1,CV_64F);
    const auto& distortion = p_distortionGuess.getValue();
    for (int i = 0; i < 5 && i < static_cast<int>(distortion.size()); ++i)
        D.at<double>(i,0) = distortion[static_cast<std::size_t>(i)];
    try {
        std::vector<cv::Mat> rvecs, tvecs;
        const double rms = cv::calibrateCamera(objectPoints, imagePoints, imageSize,
            K, D, rvecs, tvecs, cv::CALIB_USE_INTRINSIC_GUESS);
        if (!std::isfinite(rms) || !cv::checkRange(K) || !cv::checkRange(D)) {
            if (reportErrors) std::cerr << "[INTRINSIC] non-finite calibration result" << std::endl;
            return;
        }
        std::vector<double> resultK, resultD;
        for (int row=0; row<3; ++row)
            for (int col=0; col<3; ++col)
                resultK.push_back(K.at<double>(row,col));
        for (int i=0; i<static_cast<int>(D.total()); ++i)
            resultD.push_back(D.at<double>(i));
        d_cameraMatrix.setValue(resultK);
        d_distortion.setValue(resultD);
        d_reprojectionRms.setValue(rms);
        std::cout << "[INTRINSIC] calibrated_views=" << imagePoints.size()
                  << " reprojection_rms_px=" << rms << " mode=recorded" << std::endl;
    } catch (const cv::Exception& exception) {
        if (reportErrors)
            std::cerr << "[INTRINSIC] OpenCV calibration failed: " << exception.what() << std::endl;
    }
}

int OpenCVRecordedIntrinsicCalibrationRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVRecordedIntrinsicCalibration>();

OpenCVRecordedPointSelection::OpenCVRecordedPointSelection()
    : p_imageFile(_init(core::Filename{}, "imageFile", "Original recorded camera frame"))
    , p_positionsFile(_init(core::Filename{}, "positionsFile", "Original ordered 3D landmarks, three finite numbers per point"))
    , p_pointsFile(_init(std::string{}, "pointsFile", "Original 2D selection file name, relative to 3D landmarks file; two coordinates per point"))
    , p_intrinsic(_init(Vec4d(0.0, 0.0, 0.0, 0.0), "intrinsic", "Historical fx fy cx cy in pixels"))
    , p_distortion(_init(std::vector<double>{}, "distortion", "Historical OpenCV distortion coefficients"))
    , p_priorExtrinsic(_init(std::vector<double>{}, "priorExtrinsic", "Recorded reference pose, if any; never presented as a new estimate"))
    , d_undistorted(_init("undistorted", "Original image corrected using recorded intrinsics and distortion"))
    , d_markers3D(_init(std::vector<Vec3d>{}, "markers3D", "Original recorded three-dimensional positions"))
    , d_markers2D(_init(std::vector<Vec2d>{}, "markers2D", "Original saved manual selections; empty when unavailable"))
    , d_count3D(_init(0, "count3D", "Number of loaded genuine 3D landmarks"))
    , d_count2D(_init(0, "count2D", "Number of loaded genuine 2D selections"))
    , d_extrinsic3x4(_init(std::vector<double>{}, "extrinsic3x4", "New PnP camera extrinsics; empty without actual 3D/2D matches"))
    , d_inliers(_init(0, "inliers", "Number of real correspondences accepted by RANSAC"))
    , d_reprojectionRms(_init(0.0, "reprojectionRms", "Measured inlier reprojection RMS in pixels"))
{
    addInputModification({&p_imageFile, &p_positionsFile, &p_pointsFile,
                          &p_intrinsic, &p_distortion, &p_priorExtrinsic});
}

OpenCVRecordedPointSelection::~OpenCVRecordedPointSelection() {
    auto& policy = get_modification_policy();
    policy.delInput(&p_imageFile);
    policy.delInput(&p_positionsFile);
    policy.delInput(&p_pointsFile);
    policy.delInput(&p_intrinsic);
    policy.delInput(&p_distortion);
    policy.delInput(&p_priorExtrinsic);
}

void OpenCVRecordedPointSelection::execute(bool reportErrors) {
    d_markers3D.setValue(std::vector<Vec3d>{});
    d_markers2D.setValue(std::vector<Vec2d>{});
    d_count3D.setValue(0);
    d_count2D.setValue(0);
    d_extrinsic3x4.setValue(std::vector<double>{});
    d_inliers.setValue(0);
    d_reprojectionRms.setValue(0.0);
    d_undistorted.beginEdit().asCVMat().release();
    d_undistorted.endEdit();

    const auto& image = p_imageFile.getValue();
    const auto& positions = p_positionsFile.getValue();
    const auto& pointsName = p_pointsFile.getValue();
    const auto intrinsic = p_intrinsic.getValue();
    // Scene parameters are assigned individually: do not diagnose a partially
    // constructed scene as missing its scientific measurements.
    if (image.empty() || positions.empty() || pointsName.empty() ||
        intrinsic[0] <= 0.0 || intrinsic[1] <= 0.0) return;

    const std::vector<double>& distortion = p_distortion.getValue();
    if (!distortion.empty() && distortion.size() != 4 && distortion.size() != 5 &&
        distortion.size() != 8 && distortion.size() != 12 && distortion.size() != 14) {
        if (reportErrors)
            std::cerr << "[POINT_SELECTION] invalid historical distortion coefficient count="
                      << distortion.size() << std::endl;
        return;
    }

    cv::Mat K = cv::Mat::eye(3, 3, CV_64F);
    K.at<double>(0,0) = intrinsic[0];
    K.at<double>(1,1) = intrinsic[1];
    K.at<double>(0,2) = intrinsic[2];
    K.at<double>(1,2) = intrinsic[3];
    const cv::Mat D = distortion.empty() ? cv::Mat() : cv::Mat(distortion).clone();
    try {
        const cv::Mat original = cv::imread(image.getFullPath(), cv::IMREAD_COLOR);
        if (original.empty()) {
            if (reportErrors)
                std::cerr << "[POINT_SELECTION] original image cannot be read: "
                          << image.getFullPath() << std::endl;
            return;
        }
        cv::Mat corrected;
        if (distortion.empty()) corrected = original;
        else cv::undistort(original, corrected, K, D);
        d_undistorted.beginEdit().asCVMat() = std::move(corrected);
        d_undistorted.endEdit();

        std::ifstream threeD(positions.getFullPath());
        if (!threeD) {
            if (reportErrors)
                std::cerr << "[POINT_SELECTION] original 3D landmarks missing: "
                          << positions.getFullPath() << std::endl;
            return;
        }
        std::vector<double> xyz;
        double value = 0.0;
        while (threeD >> value) {
            if (!std::isfinite(value)) break;
            xyz.push_back(value);
        }
        if (!threeD.eof() || xyz.empty() || xyz.size() % 3 != 0) {
            if (reportErrors)
                std::cerr << "[POINT_SELECTION] invalid recorded 3D landmark coordinates" << std::endl;
            return;
        }
        std::vector<Vec3d> markers3D;
        for (std::size_t i=0; i<xyz.size(); i+=3)
            markers3D.emplace_back(xyz[i], xyz[i+1], xyz[i+2]);
        d_markers3D.setValue(markers3D);
        d_count3D.setValue(static_cast<int>(markers3D.size()));
        const std::filesystem::path selectionPath =
            std::filesystem::path(pointsName).is_absolute()
                ? std::filesystem::path(pointsName)
                : std::filesystem::path(positions.getFullPath()).parent_path() / pointsName;
        std::cout << "[POINT_SELECTION] original_image=" << original.cols << "x" << original.rows
                  << " recorded_3d=" << markers3D.size()
                  << " undistortion=" << (distortion.empty() ? "none" : "opencv")
                  << std::endl;

        std::ifstream twoD(selectionPath);
        if (!twoD) {
            if (reportErrors)
                std::cerr << "[POINT_SELECTION] original manually selected 2D markers missing: "
                          << selectionPath.string() << std::endl;
            return;
        }
        std::vector<double> xy;
        while (twoD >> value) {
            if (!std::isfinite(value)) break;
            xy.push_back(value);
        }
        if (!twoD.eof() || xy.empty() || xy.size() % 2 != 0) {
            if (reportErrors)
                std::cerr << "[POINT_SELECTION] invalid recorded 2D pixel coordinates" << std::endl;
            return;
        }
        std::vector<Vec2d> markers2D;
        for (std::size_t i=0; i<xy.size(); i+=2)
            markers2D.emplace_back(xy[i], xy[i+1]);
        d_markers2D.setValue(markers2D);
        d_count2D.setValue(static_cast<int>(markers2D.size()));
        if (markers3D.size() != markers2D.size() || markers2D.size() < 6) {
            if (reportErrors)
                std::cerr << "[POINT_SELECTION] PnP requires at least 6 ordered 3D/2D pairs; recorded="
                          << markers3D.size() << "/" << markers2D.size() << std::endl;
            return;
        }
        std::vector<cv::Point3d> world;
        std::vector<cv::Point2d> pixels;
        for (std::size_t i=0; i<markers3D.size(); ++i) {
            const auto& xyzPoint = markers3D[i];
            const auto& pixel = markers2D[i];
            world.emplace_back(xyzPoint[0], xyzPoint[1], xyzPoint[2]);
            pixels.emplace_back(pixel[0], pixel[1]);
        }
        cv::Mat rvec, tvec, inliers;
        const bool ok = cv::solvePnPRansac(world, pixels, K, D, rvec, tvec,
                                           false, 200, 8.0f, 0.99, inliers, cv::SOLVEPNP_EPNP);
        if (!ok || inliers.rows < 6) {
            if (reportErrors)
                std::cerr << "[POINT_SELECTION] insufficient PnP inliers from original selections" << std::endl;
            return;
        }
        cv::Mat R;
        cv::Rodrigues(rvec, R);
        std::vector<cv::Point2d> projected;
        cv::projectPoints(world, rvec, tvec, K, D, projected);
        double sumSq = 0.0;
        for (int i=0; i<inliers.rows; ++i) {
            const int index = inliers.at<int>(i,0);
            const double dx = projected[index].x - pixels[index].x;
            const double dy = projected[index].y - pixels[index].y;
            sumSq += dx*dx + dy*dy;
        }
        const double rms = std::sqrt(sumSq / static_cast<double>(inliers.rows));
        if (!std::isfinite(rms) || !cv::checkRange(R) || !cv::checkRange(tvec)) {
            if (reportErrors)
                std::cerr << "[POINT_SELECTION] non-finite recorded PnP solution" << std::endl;
            return;
        }
        std::vector<double> estimated;
        for (int row=0; row<3; ++row) {
            for (int col=0; col<3; ++col) estimated.push_back(R.at<double>(row,col));
            estimated.push_back(tvec.at<double>(row,0));
        }
        d_extrinsic3x4.setValue(estimated);
        d_inliers.setValue(inliers.rows);
        d_reprojectionRms.setValue(rms);
        std::cout << "[POINT_SELECTION] original_2d=" << markers2D.size()
                  << " pnp_inliers=" << inliers.rows
                  << " reprojection_rms_px=" << rms << std::endl;
    } catch (const cv::Exception& exception) {
        if (reportErrors)
            std::cerr << "[POINT_SELECTION] OpenCV error: " << exception.what() << std::endl;
    }
}

int OpenCVRecordedPointSelectionRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVRecordedPointSelection>();

OpenCVRecordedCameraProjection::OpenCVRecordedCameraProjection()
    : p_markerFile(_init(core::Filename{}, "markerFile", "Original .obj text file of measured marker id, x y z, u v"))
    , p_imageFile(_init(core::Filename{}, "imageFile", "Original camera frame used for calibration"))
    , d_markers3D(_init(std::vector<Vec3d>{}, "markers3D", "Genuine recorded 3D marker coordinates"))
    , d_markers2D(_init(std::vector<Vec2d>{}, "markers2D", "Matching genuine recorded pixel coordinates"))
    , d_projection3x4(_init(std::vector<double>{}, "projection3x4", "Reconstructed homogeneous 3x4 camera projection matrix, row-major"))
    , d_intrinsic3x3(_init(std::vector<double>{}, "intrinsic3x3", "Decomposed camera intrinsic matrix, row-major"))
    , d_extrinsic3x4(_init(std::vector<double>{}, "extrinsic3x4", "Reconstructed world-to-camera pose [R|t], row-major"))
    , d_cameraCenter(_init(Vec3d(0.0,0.0,0.0), "cameraCenter", "Decomposed camera center in original world coordinates; valid with projection3x4"))
    , d_verticalFovyDegrees(_init(0.0, "verticalFovyDegrees", "Vertical field of view inferred from fy and image height; valid with projection3x4"))
    , d_reprojectionRms(_init(0.0, "reprojectionRms", "RMS reprojected pixel residual, valid with projection3x4"))
    , d_correspondenceCount(_init(0, "correspondenceCount", "Number of original measured 3D/2D correspondences"))
{
    addInputModification({&p_markerFile, &p_imageFile});
}

OpenCVRecordedCameraProjection::~OpenCVRecordedCameraProjection() {
    auto& policy = get_modification_policy();
    policy.delInput(&p_markerFile);
    policy.delInput(&p_imageFile);
}

void OpenCVRecordedCameraProjection::execute(bool reportErrors) {
    d_markers3D.setValue(std::vector<Vec3d>{});
    d_markers2D.setValue(std::vector<Vec2d>{});
    d_projection3x4.setValue(std::vector<double>{});
    d_intrinsic3x3.setValue(std::vector<double>{});
    d_extrinsic3x4.setValue(std::vector<double>{});
    d_cameraCenter.setValue(Vec3d(0.0,0.0,0.0));
    d_verticalFovyDegrees.setValue(0.0);
    d_reprojectionRms.setValue(0.0);
    d_correspondenceCount.setValue(0);
    if (!isConfigured()) return;

    const std::string markersFile = p_markerFile.getValue().getFullPath();
    const std::string imageFile = p_imageFile.getValue().getFullPath();
    std::ifstream input(markersFile);
    if (!input) {
        if (reportErrors)
            std::cerr << "[CAMERA_PROJECTION] missing original marker file: " << markersFile << std::endl;
        return;
    }
    std::vector<cv::Point3d> world;
    std::vector<cv::Point2d> pixels;
    std::vector<Vec3d> worldAssist;
    std::vector<Vec2d> pixelsAssist;
    std::string line;
    std::size_t lineNo = 0;
    while (std::getline(input, line)) {
        ++lineNo;
        const std::size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos || line[first] == '#') continue;
        std::istringstream fields(line);
        int markerId;
        double x, y, z, u, v;
        std::string extra;
        if (!(fields >> markerId >> x >> y >> z >> u >> v) ||
            (fields >> extra) || markerId != static_cast<int>(world.size()) ||
            !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z) ||
            !std::isfinite(u) || !std::isfinite(v)) {
            if (reportErrors)
                std::cerr << "[CAMERA_PROJECTION] invalid original marker record at line "
                          << lineNo << " in " << markersFile << std::endl;
            return;
        }
        world.emplace_back(x,y,z);
        pixels.emplace_back(u,v);
        worldAssist.emplace_back(x,y,z);
        pixelsAssist.emplace_back(u,v);
    }
    if (world.size() < 6) {
        if (reportErrors)
            std::cerr << "[CAMERA_PROJECTION] at least six genuine 3D/2D markers required; got "
                      << world.size() << std::endl;
        return;
    }
    d_markers3D.setValue(worldAssist);
    d_markers2D.setValue(pixelsAssist);
    d_correspondenceCount.setValue(static_cast<int>(world.size()));

    try {
        const cv::Mat image = cv::imread(imageFile, cv::IMREAD_UNCHANGED);
        if (image.empty()) {
            if (reportErrors)
                std::cerr << "[CAMERA_PROJECTION] original image cannot be read: " << imageFile << std::endl;
            return;
        }
        for (const auto& p : pixels) {
            if (p.x < 0.0 || p.y < 0.0 || p.x >= image.cols || p.y >= image.rows) {
                if (reportErrors)
                    std::cerr << "[CAMERA_PROJECTION] a recorded marker is outside the original frame" << std::endl;
                return;
            }
        }
        // Normalize the original, physically measured 3D points and image
        // pixels independently to improve the conditioning of DLT.
        cv::Point3d mean3(0,0,0);
        cv::Point2d mean2(0,0);
        for (std::size_t i=0; i<world.size(); ++i) {
            mean3 += world[i];
            mean2 += pixels[i];
        }
        const double count = static_cast<double>(world.size());
        mean3 *= (1.0/count);
        mean2 *= (1.0/count);
        double meanDistance3 = 0.0, meanDistance2 = 0.0;
        for (std::size_t i=0; i<world.size(); ++i) {
            meanDistance3 += cv::norm(world[i]-mean3);
            meanDistance2 += cv::norm(pixels[i]-mean2);
        }
        meanDistance3 /= count;
        meanDistance2 /= count;
        if (meanDistance3 < 1e-12 || meanDistance2 < 1e-12) {
            if (reportErrors)
                std::cerr << "[CAMERA_PROJECTION] degenerate measured marker distribution" << std::endl;
            return;
        }
        const double scale3 = std::sqrt(3.0)/meanDistance3;
        const double scale2 = std::sqrt(2.0)/meanDistance2;
        cv::Mat T3 = cv::Mat::eye(4,4,CV_64F);
        cv::Mat T2 = cv::Mat::eye(3,3,CV_64F);
        for (int j=0;j<3;++j) T3.at<double>(j,j)=scale3;
        T3.at<double>(0,3)=-scale3*mean3.x;
        T3.at<double>(1,3)=-scale3*mean3.y;
        T3.at<double>(2,3)=-scale3*mean3.z;
        T2.at<double>(0,0)=scale2;
        T2.at<double>(1,1)=scale2;
        T2.at<double>(0,2)=-scale2*mean2.x;
        T2.at<double>(1,2)=-scale2*mean2.y;
        cv::Mat A = cv::Mat::zeros(static_cast<int>(world.size()*2),12,CV_64F);
        for (std::size_t i=0;i<world.size();++i) {
            const auto& w=world[i];
            const double X[4] = {scale3*(w.x-mean3.x), scale3*(w.y-mean3.y),
                                 scale3*(w.z-mean3.z), 1.0};
            const double u=scale2*(pixels[i].x-mean2.x);
            const double v=scale2*(pixels[i].y-mean2.y);
            for (int j=0;j<4;++j) {
                A.at<double>(static_cast<int>(i*2),4+j)=-X[j];
                A.at<double>(static_cast<int>(i*2),8+j)=v*X[j];
                A.at<double>(static_cast<int>(i*2+1),j)=X[j];
                A.at<double>(static_cast<int>(i*2+1),8+j)=-u*X[j];
            }
        }
        cv::Mat singularValues, U, Vt;
        cv::SVD::compute(A,singularValues,U,Vt,cv::SVD::FULL_UV);
        if (Vt.rows != 12 || Vt.cols != 12 ||
            singularValues.at<double>(10,0) < 1e-10) {
            if (reportErrors)
                std::cerr << "[CAMERA_PROJECTION] degenerate 3D/2D DLT system" << std::endl;
            return;
        }
        cv::Mat normalizedP(3,4,CV_64F);
        for (int r=0;r<3;++r)
            for (int c=0;c<4;++c)
                normalizedP.at<double>(r,c)=Vt.at<double>(11,r*4+c);
        const cv::Mat P = T2.inv()*normalizedP*T3;
        if (!cv::checkRange(P)) {
            if (reportErrors)
                std::cerr << "[CAMERA_PROJECTION] non-finite measured projection matrix" << std::endl;
            return;
        }
        double squaredResidual=0.0;
        for (std::size_t i=0;i<world.size();++i) {
            const auto& w=world[i];
            const double qx=P.at<double>(0,0)*w.x+P.at<double>(0,1)*w.y+
                P.at<double>(0,2)*w.z+P.at<double>(0,3);
            const double qy=P.at<double>(1,0)*w.x+P.at<double>(1,1)*w.y+
                P.at<double>(1,2)*w.z+P.at<double>(1,3);
            const double qz=P.at<double>(2,0)*w.x+P.at<double>(2,1)*w.y+
                P.at<double>(2,2)*w.z+P.at<double>(2,3);
            if (!std::isfinite(qz) || std::abs(qz)<1e-12) {
                if (reportErrors)
                    std::cerr << "[CAMERA_PROJECTION] degenerate projected depth" << std::endl;
                return;
            }
            const double dx=qx/qz-pixels[i].x;
            const double dy=qy/qz-pixels[i].y;
            squaredResidual += dx*dx+dy*dy;
        }
        const double rms=std::sqrt(squaredResidual/count);
        cv::Mat K,R,cameraCenter4;
        cv::decomposeProjectionMatrix(P,K,R,cameraCenter4);
        if (std::abs(K.at<double>(2,2))<1e-12 ||
            std::abs(cameraCenter4.at<double>(3,0))<1e-12) {
            if (reportErrors)
                std::cerr << "[CAMERA_PROJECTION] cannot decompose estimated camera matrix" << std::endl;
            return;
        }
        K /= K.at<double>(2,2);
        const double fx=K.at<double>(0,0),fy=K.at<double>(1,1);
        if (!cv::checkRange(K) || !cv::checkRange(R) || !std::isfinite(rms) ||
            fx<=0.0 || fy<=0.0) {
            if (reportErrors)
                std::cerr << "[CAMERA_PROJECTION] physically invalid camera decomposition" << std::endl;
            return;
        }
        const double invW=1.0/cameraCenter4.at<double>(3,0);
        const cv::Mat C=(cv::Mat_<double>(3,1)<<
            cameraCenter4.at<double>(0,0)*invW,
            cameraCenter4.at<double>(1,0)*invW,
            cameraCenter4.at<double>(2,0)*invW);
        const cv::Mat t=-R*C;
        if (!cv::checkRange(C) || !cv::checkRange(t)) return;
        std::vector<double> projection, intrinsic, extrinsic;
        for (int r=0;r<3;++r) {
            for (int c=0;c<4;++c) projection.push_back(P.at<double>(r,c));
            for (int c=0;c<3;++c) intrinsic.push_back(K.at<double>(r,c));
            for (int c=0;c<3;++c) extrinsic.push_back(R.at<double>(r,c));
            extrinsic.push_back(t.at<double>(r,0));
        }
        const double fovy=2.0*std::atan(0.5*image.rows/fy)*180.0/CV_PI;
        d_projection3x4.setValue(projection);
        d_intrinsic3x3.setValue(intrinsic);
        d_extrinsic3x4.setValue(extrinsic);
        d_cameraCenter.setValue(Vec3d(C.at<double>(0,0), C.at<double>(1,0), C.at<double>(2,0)));
        d_verticalFovyDegrees.setValue(fovy);
        d_reprojectionRms.setValue(rms);
        std::cout << "[CAMERA_PROJECTION] original_markers=" << world.size()
                  << " image=" << image.cols << "x" << image.rows
                  << " model=normalized_DLT"
                  << " fx=" << fx << " fy=" << fy
                  << " fovy_deg=" << fovy
                  << " reprojection_rms_px=" << rms << std::endl;
    } catch (const cv::Exception& e) {
        if (reportErrors)
            std::cerr << "[CAMERA_PROJECTION] OpenCV projection error: " << e.what() << std::endl;
    }
}

int OpenCVRecordedCameraProjectionRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVRecordedCameraProjection>();

OpenCVOptiTrackCalibrationReference::OpenCVOptiTrackCalibrationReference()
    : p_referenceMarkers(_init(std::vector<Vec3d>{}, "referenceMarkers", "Original static model marker coordinates in historical units"))
    , d_trackedMarkers(_init("trackedMarkers", "Actual observed OptiTrack markers; never simulated"))
    , d_referenceModel(_init(std::vector<Vec3d>{}, "referenceModel", "Preserved original marker model"))
    , d_referenceCount(_init(0, "referenceCount", "Number of static reference model markers"))
    , d_observedCount(_init(0, "observedCount", "Number of actually available tracked markers"))
    , d_registrationAvailable(_init(false, "registrationAvailable", "True only if a fully validated interactive marker matching transform is available"))
{
    addInputModification({&p_referenceMarkers, &d_trackedMarkers});
}

OpenCVOptiTrackCalibrationReference::~OpenCVOptiTrackCalibrationReference() {
    auto& policy = get_modification_policy();
    policy.delInput(&p_referenceMarkers);
    policy.delInput(&d_trackedMarkers);
}

void OpenCVOptiTrackCalibrationReference::execute(bool reportMissing) {
    const auto& model = p_referenceMarkers.getValue();
    d_referenceModel.setValue(model);
    d_referenceCount.setValue(static_cast<int>(model.size()));
    d_registrationAvailable.setValue(false);
    const int observed = d_trackedMarkers.isConnected()
        ? static_cast<int>(d_trackedMarkers.getValue().size()) : 0;
    d_observedCount.setValue(observed);
    if (!reportMissing) return;
    for (const auto& point : model) {
        for (int k = 0; k < 3; ++k) {
            if (!std::isfinite(point[k])) {
                std::cerr << "[OPTITRACK_CALIBRATION] non-finite historical reference marker" << std::endl;
                return;
            }
        }
    }
    std::cout << "[OPTITRACK_CALIBRATION] reference_markers=" << model.size()
              << " observed_markers=" << observed
              << " registration=unavailable" << std::endl;
    if (observed == 0)
        std::cout << "[OPTITRACK_CALIBRATION] no original OptiTrack acquisition is available in this offline scene; interactive PCA matching and remote capture have not been reproduced" << std::endl;
    else
        std::cout << "[OPTITRACK_CALIBRATION] observed tracking data are available but interactive PCA matching has not been verified; no registration transform is published" << std::endl;
}

int OpenCVOptiTrackCalibrationReferenceRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVOptiTrackCalibrationReference>();

OpenCVNetworkRigidCalibrationStatus::OpenCVNetworkRigidCalibrationStatus()
    : p_historicalCalibrationDirectory(_init(std::string{}, "historicalCalibrationDirectory", "Original machine-specific chessboardWebcam directory"))
    , d_remoteMarkers(_init("remoteMarkers", "Actually received 3D marker positions"))
    , d_remoteRigids(_init("remoteRigids", "Actually received rigid poses"))
    , d_cameraImage(_init("cameraImage", "Actual camera image, when explicitly captured"))
    , d_remoteMarkerCount(_init(0, "remoteMarkerCount", "Remote measured marker count"))
    , d_remoteRigidCount(_init(0, "remoteRigidCount", "Remote measured rigid count"))
    , d_calibrationAvailable(_init(false, "calibrationAvailable", "False until actual 2D/3D correspondence calibration succeeds")) {
    addInputModification({&p_historicalCalibrationDirectory, &d_remoteMarkers,
                          &d_remoteRigids, &d_cameraImage});
}

OpenCVNetworkRigidCalibrationStatus::~OpenCVNetworkRigidCalibrationStatus() {
    auto& policy = get_modification_policy();
    policy.delInput(&p_historicalCalibrationDirectory);
    policy.delInput(&d_remoteMarkers);
    policy.delInput(&d_remoteRigids);
    policy.delInput(&d_cameraImage);
}

void OpenCVNetworkRigidCalibrationStatus::execute(bool reportMissing) {
    const int markers = d_remoteMarkers.isConnected()
        ? static_cast<int>(d_remoteMarkers.getValue().size()) : 0;
    const int rigids = d_remoteRigids.isConnected()
        ? static_cast<int>(d_remoteRigids.getValue().size()) : 0;
    const bool hasFrame = d_cameraImage.isConnected() &&
        !d_cameraImage.getValue().asCVMat().empty();
    d_remoteMarkerCount.setValue(markers);
    d_remoteRigidCount.setValue(rigids);
    d_calibrationAvailable.setValue(false);
    if (!reportMissing) return;
    std::cout << "[NETWORK_RIGID] remote_markers=" << markers
              << " remote_rigids=" << rigids
              << " camera_frame=" << (hasFrame ? 1 : 0)
              << " matched_2d=0 calibration=unavailable" << std::endl;
    std::cout << "[NETWORK_RIGID] original synchronized network marker captures, user-selected 2D points and camera chessboard calibration are unavailable offline; no calibrated pose is published" << std::endl;
}

int OpenCVNetworkRigidCalibrationStatusRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVNetworkRigidCalibrationStatus>();

OpenCVTrackedRigidViewStatus::OpenCVTrackedRigidViewStatus()
    : p_width(_init(800, "width", "Historical display width in pixels"))
    , p_height(_init(600, "height", "Historical display height in pixels"))
    , d_trackedRigids(_init("trackedRigids", "Actually measured Motive rigid-body poses"))
    , d_resolution(_init(Vec2u(800, 600), "resolution", "Historical OpenGL view resolution"))
    , d_defaultIntrinsics(_init(image::IntrinsicMatrixData(800.0, 0.0, 400.0, 800.0, 300.0), "defaultIntrinsics", "Uncalibrated display projection based on historical image dimensions"))
    , d_trackedCount(_init(0, "trackedCount", "Genuinely measured rigid poses"))
    , d_trackingAvailable(_init(false, "trackingAvailable", "At least one physical rigid pose has been received")) {
    addInputModification({&p_width, &p_height, &d_trackedRigids});
}

OpenCVTrackedRigidViewStatus::~OpenCVTrackedRigidViewStatus() {
    auto& policy = get_modification_policy();
    policy.delInput(&p_width);
    policy.delInput(&p_height);
    policy.delInput(&d_trackedRigids);
}

void OpenCVTrackedRigidViewStatus::execute(bool reportMissing) {
    const int width = p_width.getValue();
    const int height = p_height.getValue();
    if (width <= 0 || height <= 0) {
        if (reportMissing)
            std::cerr << "[OPENGL_VIEW] invalid recorded image dimensions" << std::endl;
        d_trackingAvailable.setValue(false);
        return;
    }
    d_resolution.setValue(Vec2u(static_cast<unsigned>(width), static_cast<unsigned>(height)));
    const double focal = static_cast<double>(std::max(width, height));
    d_defaultIntrinsics.setValue(image::IntrinsicMatrixData(focal, 0.0,
        width / 2.0, focal, height / 2.0));
    const int count = d_trackedRigids.isConnected()
        ? static_cast<int>(d_trackedRigids.getValue().size()) : 0;
    d_trackedCount.setValue(count);
    d_trackingAvailable.setValue(count > 0);
    if (!reportMissing) return;
    std::cout << "[OPENGL_VIEW] resolution=" << width << "x" << height
              << " tracked_rigids=" << count
              << " camera_intrinsics=uncalibrated_display_default" << std::endl;
    if (count == 0)
        std::cout << "[OPENGL_VIEW] original OptiTrack rigid pose acquisition is unavailable; no measured camera projection or exported markers can be reconstructed offline" << std::endl;
}

int OpenCVTrackedRigidViewStatusRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVTrackedRigidViewStatus>();

OpenCVLiveTrackedViewStatus::OpenCVLiveTrackedViewStatus()
    : p_staticMarkerPosition(_init(Vec3d(0.4, -0.3125, 1.0), "staticMarkerPosition", "Historical magenta SOFA marker center"))
    , p_staticMarkerRadius(_init(0.1, "staticMarkerRadius", "Historical magenta SOFA sphere radius"))
    , p_staticMarkerColor(_init(Vec4d(1, 0, 1, 1), "staticMarkerColor", "Historical marker RGBA color"))
    , d_trackedRigids(_init("trackedRigids", "Genuine rigid-body measurements from OptiTrack"))
    , d_cameraResolution(_init("cameraResolution", "Live camera frame resolution, never inferred from missing data"))
    , d_cameraImage(_init("cameraImage", "Genuine captured OpenCV camera frame"))
    , d_defaultIntrinsics(_init(image::IntrinsicMatrixData{}, "defaultIntrinsics", "Approximate OpenCVDefaultModelMatrix intrinsics, valid only with a real resolution"))
    , d_trackedRigidCount(_init(0, "trackedRigidCount", "Actually measured rigid poses"))
    , d_liveViewReady(_init(false, "liveViewReady", "Both live camera frame and tracked pose are available")) {
    addInputModification({&p_staticMarkerPosition, &p_staticMarkerRadius, &p_staticMarkerColor,
                          &d_trackedRigids, &d_cameraResolution, &d_cameraImage});
}

OpenCVLiveTrackedViewStatus::~OpenCVLiveTrackedViewStatus() {
    auto& policy = get_modification_policy();
    policy.delInput(&p_staticMarkerPosition);
    policy.delInput(&p_staticMarkerRadius);
    policy.delInput(&p_staticMarkerColor);
    policy.delInput(&d_trackedRigids);
    policy.delInput(&d_cameraResolution);
    policy.delInput(&d_cameraImage);
}

void OpenCVLiveTrackedViewStatus::execute(bool reportMissing) {
    const int rigidCount = d_trackedRigids.isConnected()
        ? static_cast<int>(d_trackedRigids.getValue().size()) : 0;
    const auto resolution = d_cameraResolution.isConnected()
        ? d_cameraResolution.getValue() : Vec2u(0, 0);
    const bool cameraFrame = d_cameraImage.isConnected() &&
        !d_cameraImage.getValue().asCVMat().empty();
    d_trackedRigidCount.setValue(rigidCount);
    const bool validResolution = resolution[0] > 0 && resolution[1] > 0;
    d_liveViewReady.setValue(rigidCount > 0 && validResolution && cameraFrame);
    if (validResolution) {
        const double width = static_cast<double>(resolution[0]);
        const double height = static_cast<double>(resolution[1]);
        const double focal = std::max(width, height);
        d_defaultIntrinsics.setValue(image::IntrinsicMatrixData(focal, 0.0,
                                                               width / 2.0, focal, height / 2.0));
    }
    if (!reportMissing) return;
    std::cout << "[STREAM_RIGID] tracked_rigids=" << rigidCount
              << " camera_resolution=" << resolution[0] << "x" << resolution[1]
              << " camera_frame=" << (cameraFrame ? 1 : 0)
              << " live_view_ready=" << (rigidCount > 0 && validResolution && cameraFrame ? 1 : 0)
              << " static_marker=0.4,-0.3125,1 radius=0.1" << std::endl;
    if (rigidCount == 0 || !validResolution || !cameraFrame)
        std::cout << "[STREAM_RIGID] synchronized OptiTrack poses and a real camera image are missing from the offline experiment; live projection and view overlay remain unavailable" << std::endl;
}

int OpenCVLiveTrackedViewStatusRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVLiveTrackedViewStatus>();

OpenCVHistoricalProjectivePNG::OpenCVHistoricalProjectivePNG()
    : p_originalFilename(_init(std::string(), "originalFilename", "Original single PNG file from the historical Paris experiment"))
    , p_projection(_init(image::ProjectionMatrixData(Mat3x4d(
          Vec4d(275.376, -304.423, 586.084, 204.644),
          Vec4d(-481.461, -472.057, 112.061, 278.161),
          Vec4d(0.37767, -0.919495, -0.109058, 0.748365))),
          "historicalProjection", "The exact 12 projective-calibration coefficients from test2.scn"))
    , p_zNear(_init(0.001, "zNear", "Original calibration near clipping plane"))
    , p_zFar(_init(3.0, "zFar", "Original calibration far clipping plane"))
    , d_projection(_init(image::ProjectionMatrixData{}, "projectionMatrix", "Original, unmodified 3x4 projection"))
    , d_image(_init(OpenCVImageData{}, "image", "Only genuinely decoded historical PNG pixels"))
    , d_resolution(_init(Vec2u(0, 0), "resolution", "Actual decoded PNG dimensions, zero when missing"))
    , d_imageAvailable(_init(false, "imageAvailable", "True only if the historical PNG was decoded successfully")) {
    addInputModification({&p_originalFilename, &p_projection, &p_zNear, &p_zFar});
}

OpenCVHistoricalProjectivePNG::~OpenCVHistoricalProjectivePNG() {
    auto& policy = get_modification_policy();
    policy.delInput(&p_originalFilename);
    policy.delInput(&p_projection);
    policy.delInput(&p_zNear);
    policy.delInput(&p_zFar);
}

void OpenCVHistoricalProjectivePNG::execute() {
    d_projection.setValue(p_projection.getValue());
    const std::string requested = p_originalFilename.getValue();
    // A scene's writable cwd is isolated under build/ during headless tests.
    // Original images are read-only assets; resolve their source-relative
    // paths through the same FileRepository as Filename-based image inputs.
    const std::string path = requested.empty()
        ? std::string()
        : core::helper::FileRepository::getFullPath(requested);
    cv::Mat decoded;
    if (!path.empty()) {
        std::error_code ec;
        if (std::filesystem::is_regular_file(std::filesystem::path(path), ec) && !ec)
            decoded = cv::imread(path, cv::IMREAD_UNCHANGED);
    }
    const bool available = !decoded.empty();
    d_image.beginEdit().asCVMat() = decoded;
    d_image.endEdit();
    d_imageAvailable.setValue(available);
    d_resolution.setValue(available ? Vec2u(static_cast<unsigned>(decoded.cols),
                                           static_cast<unsigned>(decoded.rows)) : Vec2u(0, 0));
    if (path.empty()) return;
    const auto& m = p_projection.getValue().getMatrix();
    std::cout << "[PROJECTIVE_PNG] projection_coefficients=";
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (row != 0 || col != 0) std::cout << ',';
            std::cout << m[row][col];
        }
    }
    std::cout << " zNear=" << p_zNear.getValue()
              << " zFar=" << p_zFar.getValue()
              << " image_available=" << (available ? 1 : 0)
              << " resolution=" << (available ? decoded.cols : 0)
              << 'x' << (available ? decoded.rows : 0) << std::endl;
    if (!available)
        std::cerr << "[PROJECTIVE_PNG] cannot decode original experiment image: "
                  << requested << " (resolved: " << path << "); historical "
                  << "projection is preserved, but image overlay is unavailable"
                  << std::endl;
}

int OpenCVHistoricalProjectivePNGRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVHistoricalProjectivePNG>();

OpenCVRecordedExtrinsicCalibration::OpenCVRecordedExtrinsicCalibration()
    : p_markers3D(_init(std::vector<Vec3d>{}, "markers3D", "Recorded 3D marker coordinates, in correspondence order"))
    , p_markers2D(_init(std::vector<Vec2d>{}, "markers2D", "Recorded image pixel coordinates, same ordering"))
    , p_intrinsic(_init(Vec4d(0.0, 0.0, 0.0, 0.0), "intrinsic", "fx fy cx cy in pixels; unset until configured"))
    , p_distortion(_init(std::vector<double>{}, "distortion", "Optional OpenCV k1 k2 p1 p2 k3 distortion coefficients"))
    , d_extrinsic3x4(_init(std::vector<double>{}, "extrinsic3x4", "Estimated 3x4 world-to-camera extrinsic matrix in row-major order"))
    , d_inlierCount(_init(0, "inlierCount", "Number of RANSAC PnP inliers"))
    , d_reprojectionRms(_init(0.0, "reprojectionRms", "RMS reprojection error over inlier points, pixels"))
{
    addInputModification({&p_markers3D, &p_markers2D, &p_intrinsic, &p_distortion});
}

OpenCVRecordedExtrinsicCalibration::~OpenCVRecordedExtrinsicCalibration() {
    auto& policy = get_modification_policy();
    policy.delInput(&p_markers3D);
    policy.delInput(&p_markers2D);
    policy.delInput(&p_intrinsic);
    policy.delInput(&p_distortion);
}

void OpenCVRecordedExtrinsicCalibration::execute(bool reportErrors) {
    d_extrinsic3x4.setValue(std::vector<double>{});
    d_inlierCount.setValue(0);
    d_reprojectionRms.setValue(0.0);
    const auto& world = p_markers3D.getValue();
    const auto& pixels = p_markers2D.getValue();
    if (world.empty() && pixels.empty()) return;
    if (world.size() != pixels.size() || world.size() < 6) {
        if (reportErrors)
            std::cerr << "[PNP] need at least six corresponding 3D/2D points" << std::endl;
        return;
    }
    const auto intrinsics = p_intrinsic.getValue();
    if (intrinsics[0] <= 0.0 || intrinsics[1] <= 0.0) {
        if (reportErrors)
            std::cerr << "[PNP] invalid focal length" << std::endl;
        return;
    }
    std::vector<cv::Point3d> objectPoints;
    std::vector<cv::Point2d> imagePoints;
    objectPoints.reserve(world.size());
    imagePoints.reserve(pixels.size());
    for (std::size_t i = 0; i < world.size(); ++i) {
        objectPoints.emplace_back(world[i][0], world[i][1], world[i][2]);
        imagePoints.emplace_back(pixels[i][0], pixels[i][1]);
    }
    const cv::Mat K = (cv::Mat_<double>(3, 3) <<
        intrinsics[0], 0.0, intrinsics[2],
        0.0, intrinsics[1], intrinsics[3],
        0.0, 0.0, 1.0);
    cv::Mat distortion;
    const auto& distortionValues = p_distortion.getValue();
    if (!distortionValues.empty()) {
        if (distortionValues.size() != 4 && distortionValues.size() != 5 &&
            distortionValues.size() != 8 && distortionValues.size() != 12 &&
            distortionValues.size() != 14) {
            if (reportErrors)
                std::cerr << "[PNP] invalid distortion coefficient count" << std::endl;
            return;
        }
        distortion = cv::Mat(distortionValues).clone();
    }
    cv::Mat rotationVector, translation, inliers;
    const bool success = cv::solvePnPRansac(objectPoints, imagePoints,
        K, distortion, rotationVector, translation, false,
        200, 8.0f, 0.99, inliers, cv::SOLVEPNP_EPNP);
    if (!success || inliers.rows < 6) {
        if (reportErrors)
            std::cerr << "[PNP] RANSAC extrinsic calibration insufficient inliers" << std::endl;
        return;
    }
    cv::Mat rotation;
    cv::Rodrigues(rotationVector, rotation);
    rotation.convertTo(rotation, CV_64F);
    translation.convertTo(translation, CV_64F);
    std::vector<cv::Point2d> reprojected;
    cv::projectPoints(objectPoints, rotationVector, translation, K, distortion, reprojected);
    double squaredError = 0.0;
    for (int j = 0; j < inliers.rows; ++j) {
        const int index = inliers.at<int>(j, 0);
        const double dx = reprojected[index].x - imagePoints[index].x;
        const double dy = reprojected[index].y - imagePoints[index].y;
        squaredError += dx * dx + dy * dy;
    }
    const double rms = std::sqrt(squaredError / static_cast<double>(inliers.rows));
    if (!std::isfinite(rms)) {
        if (reportErrors)
            std::cerr << "[PNP] non-finite reprojection error" << std::endl;
        return;
    }
    std::vector<double> extrinsic;
    extrinsic.reserve(12);
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col)
            extrinsic.push_back(rotation.at<double>(row, col));
        extrinsic.push_back(translation.at<double>(row, 0));
    }
    d_extrinsic3x4.setValue(extrinsic);
    d_inlierCount.setValue(inliers.rows);
    d_reprojectionRms.setValue(rms);
    std::cout << "[PNP] correspondences=" << world.size()
              << " inliers=" << inliers.rows
              << " reprojection_rms_px=" << rms
              << " mode=recorded" << std::endl;
}

int OpenCVRecordedExtrinsicCalibrationRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVRecordedExtrinsicCalibration>();

int OpenCV2D3DCalibratorClass = core::ObjectFactory::RegisterObject()
.add<OpenCV2D3DCalibrator>();

}
