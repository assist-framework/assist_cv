# OpenCV image processing

**Plugin:** `assist_cv` · **Data type:** `OpenCVImageData`

Use this plugin to bring images and video into an Assist scene, apply OpenCV image-processing operations, find or track image features, calibrate cameras, and export processed frames.

The plugin exposes **graph components**: connect image data to filters and trackers, and use scheduler signals for video streams and recordings. You do not need to write OpenCV C++ code to build a basic processing chain.

## What can I do?

| Goal | Start with |
| --- | --- |
| Read an image from disk | `OpenCVImageFileSource` |
| Read a live camera or a video | `OpenCVCameraStreamer` / `OpenCVVideoStreamer` |
| Process images | `OpenCVGaussianFilter`, `OpenCVCannyFilter`, `OpenCVThresholdFilter` and other filters |
| Find or track visual features | `ArucoDetection`, `OpenCVHoughCircleImageFilter`, `OpenCVOpticalFlowTracker` |
| Calibrate a camera | `OpenCV2D3DCalibrator`, `OpenCVStereoCalibrator`, `HandEyeCalibration` |
| Save frames or video | `OpenCVPNGFileExport` / `OpenCVVideoFileExport` |

See the [component guide](components.md) for other available nodes and the [getting-started guide](getting-started.md) for example scenes.

## How the graph is connected

A typical image-processing chain is:

```text
Image or video source  ->  filter(s)  ->  tracker or exporter
        image          ->     in/out
```

- Most image filters accept an `in` link and own an `out` image.
- `OpenCVImageFileSource` owns an `image` output, so a filter can connect directly to it.
- Video and camera streamers expose `image` and `resolution`, and are updated via their `scheduler` input.
- Other components may require point lists, calibration matrices, marker poses, or extra image connections. Inspect their inputs in the Assist node editor before wiring them.

## Displaying an image

**Rendering is provided by `assist_image`**, not by an OpenCV viewer component. Create `TextureRendering` and connect its `inputImage` to an OpenCV image output. An `ImagePlaneCorners` component supplies the plane geometry through `corners`. Set the viewer's `bgr` option to match the image source.

## Related plugins

- **`assist_cv_gui`** adds a specialized PnP calibration interface. [GUI module](../../assist_cv_gui/doc/README.md).
- **`assist_cv_widget`** registers the standard image-data widget for `OpenCVImageData`. [Widget module](../../assist_cv_widget/doc/README.md).

These optional UI modules are not required for processing images in a headless scene.

> **Scope:** This page documents the native Assist components. Historical SOFA OpenCV scenes do not automatically become native Assist graphs. Experimental or archived code is not listed as a supported component.
