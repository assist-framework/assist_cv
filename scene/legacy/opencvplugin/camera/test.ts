// Native reconstruction of the historical camera/test.scn.
// The original 1280x1024 Image1_.bmp and camera1.obj are preserved here.
// camera1.obj records the 33 actual correspondences used by the old
// OpenCVCameraProjectionMatrix: marker ID, 3D coordinates in metres and
// manually measured 2D image coordinates in pixels.
// The native component estimates the camera projection using normalized DLT,
// decomposes its camera intrinsics and extrinsics, and reports the actual
// reprojection RMS. No synthetic correspondences or assumed camera pose.
// The previous OpenCVPlugin/navcat SOFA viewport is replaced by a native
// image plane; computed camera parameters remain exposed as node outputs.

@plugins:
    assist_cv, assist_image
@assist:
    OriginalFrame : OpenCVImageFileSource
        .filename = dev/image/assist_cimg/scenes/legacy/opencvplugin/camera/Image1_.bmp

    RecordedCameraCalibration : OpenCVRecordedCameraProjection
        .markerFile = dev/image/assist_cimg/scenes/legacy/opencvplugin/camera/camera1.obj
        .imageFile = dev/image/assist_cimg/scenes/legacy/opencvplugin/camera/Image1_.bmp

    CameraImagePlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1.25 1
        .orientation = 0 0 0 1

    CameraImagePreview : TextureRendering
        .inputImage ~ OriginalFrame.image
        .corners ~ CameraImagePlane.corners
        .bgr = true
