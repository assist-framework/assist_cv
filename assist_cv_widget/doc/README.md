# OpenCV image widget

**Plugin:** `assist_cv_widget` · [OpenCV overview](../../assist_cv/doc/README.md)

This optional UI plugin registers a standard image-data widget for **`OpenCVImageData`**, allowing graphical Assist tools to display that data type using the image widget infrastructure.

## What it adds

- An image widget registration for `OpenCVImageData`.
- Integration with the common `assist_image_widget` / Assist widget system.
- No additional image filter, image source, graph processing node or 3D image-plane renderer.

## When do I need it?

Load `assist_cv_widget` when the host application needs an **image-data widget** for OpenCV outputs. To place an image into a 3D scene, use `TextureRendering` from `assist_image` instead. For headless processing, `assist_cv` alone is sufficient.

**Dependencies:** `assist_cv`, `assist_image`, `assist_image_widget` and the applicable UI infrastructure.
