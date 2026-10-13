# OpenCV calibration GUI

**Plugin:** `assist_cv_gui` · [OpenCV overview](../../assist_cv/doc/README.md)

This optional plugin contributes **`PnPCalibrationGui`**, a specialized graphical interface for camera calibration and image/3D alignment. It is intended for interactive workflows involving an image, camera intrinsics, camera extrinsics and 3D reference points.

## What is provided?

- An interactive calibration/view interface registered in the Assist **custom GUI factory**.
- Image and 3D visualization tools for camera-pose inspection and calibration work.
- A desktop GUI extension, **not** a standard image-processing node or a replacement for `OpenCV2D3DCalibrator`.

## When do I need it?

Use `assist_cv_gui` when working with an application that explicitly supports the `PnPCalibrationGui` custom view. For a scripted or headless solvePnP workflow, use `OpenCV2D3DCalibrator` from `assist_cv` instead.

**Dependencies:** `assist_cv`, `assist_gl` and `assist_imgui`. This GUI requires the corresponding graphical environment and is not required for image filters, streamers or exporters.

> Availability and visual behavior depend on the host application's GUI integration; registering this custom GUI is not the same as creating a scene-graph component.
