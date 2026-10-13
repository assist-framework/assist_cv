# OpenCV components at a glance

**Plugin:** `assist_cv` · [Overview](README.md) · [Getting started](getting-started.md)

Pick a component by **what it does**, then inspect its input and output pins in the node editor. The names below are actual components registered by the native plugin; parameters vary by node.

## Image sources and streams

| Component | Purpose |
| --- | --- |
| `OpenCVImageFileSource` | Load a still image from `filename` and publish `image` directly. **Recommended for a simple file-to-filter graph.** |
| `OpenCVImageLoader` | Load an image through a separate linked image output; useful with the older link-based graph style. |
| `OpenCVCameraStreamer` | Read frames from a camera; choose `cameraID` and connect `scheduler`. |
| `OpenCVVideoStreamer` | Read frames from `Filename` on scheduler events. |
| `OpenCVPngStreamer` | Play numbered PNG images from a sequence. |

## Filters

Most filters connect `source.image -> filter.in` and expose `filter.out`.

| What you need | Components |
| --- | --- |
| Blur, edges and detail | `OpenCVGaussianFilter`, `OpenCVSobelFilter`, `OpenCVCannyFilter`, `OpenCVSharpeningFilter`, `OpenCVFilter2D` |
| Grayscale, threshold and brightness | `OpenCVGreyFilter`, `OpenCVThresholdFilter`, `OpenCVLinearTransform`, `OpenCVColorFilter` |
| Crop or constrain a region | `OpenCVBoxFilter`, `OpenCVDiskFilter`, `OpenCVPointMaskFilter`, `OpenCVCropImage` |
| Mask and morphology | `OpenCVApplyMaskFilter`, `OpenCVImageMaskFilter`, `OpenCVDilateMask`, `OpenCVErodeMask` |
| Compare, transform or annotate | `OpenCVDiffFilter`, `OpenCVFlipper`, `OpenCVPaintFilter` |
| Detect image patterns | `OpenCVHoughCircleImageFilter` (circles and centers), `OpenCVPatchMatchFilter` (template matches) |

Useful details: Gaussian window sizes are two-dimensional (`winsize`); `OpenCVThresholdFilter.threshold_type` selects the OpenCV thresholding mode (0–4). `OpenCVLinearTransform.contrast` is a percentage, with 100 representing a factor of 1.

## Features, geometry and calibration

| Component | Purpose |
| --- | --- |
| `OpenCVOpticalFlowTracker` | Track supplied image points between two images using Lucas–Kanade optical flow. |
| `ArucoDetection` | Detect ArUco/ChArUco markers, with camera/board-related outputs. |
| `OpenCVHoughCircleTracker` | Detect circle centers and publish a diagnostic image via linked outputs. |
| `OpenCV2D3DCalibrator` | Estimate camera extrinsics from corresponding 3D and 2D points. |
| `OpenCVStereoCalibrator` | Estimate relative pose and epipolar matrices for a stereo pair. |
| `HandEyeCalibration` | Calibrate the relative transform between robot and optical-marker poses. |
| `OpenCV2D3DTriangulation` | Reconstruct 3D points from stereo observations and projections. |
| `OpenCVComputeTransformMatrix` / `OpenCVComputeTransformMatrix2D2D` | Estimate transforms from corresponding marker sets. |
| `ComputeTransformation` / `TrackedCameraPose` | Build pose or camera transformations from tracking/calibration data. |

Other utility and visualization nodes include `OpenCVPrintMarkers`, `OpenCVTrackerDebug`, `OpenCVDefaultIntrinsicMatrix`, `OpenCVStdVectortoCvImage`, `OpenCVToImageBuffer` and `ImageBufferToOpenCV`. `OpenCVTrackerTest` produces synthetic moving markers for demonstrations.

## Saving results

| Component | When to use it |
| --- | --- |
| `OpenCVPNGFileExport` | Save numbered PNG frames while `save` is enabled; connect `scheduler`. |
| `OpenCVVideoFileExport` | Write a continuous video while `save` is enabled; set `filename` and `fps`. |
| `OpenCVImageRecorder` | Save an image through its `Save` signal. |
| `OpenCVPNGExporter` | Earlier scheduler-driven PNG exporter with a filename link and optional resize. |
| `OpenCVVideoRecorder` | Earlier button-controlled video recorder; prefer `OpenCVVideoFileExport` for continuous exports. |

> **Which version should I choose?** For new graphs, prefer the directly connected image source, standard filters, and the explicit `PNGFileExport` / `VideoFileExport` nodes. Some older tracker/recorder nodes retain legacy connection or triggering conventions.
