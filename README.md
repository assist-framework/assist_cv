# Assist CV

Assist CV connects OpenCV to the ASSIST component graph. It provides reusable image-processing components and the graphical adapters required to inspect or configure computer-vision workflows.

## Package structure

- `assist_cv` contains the OpenCV processing and conversion components;
- `assist_cv_gui` contributes graphical integration;
- `assist_cv_widget` provides interactive widgets for image-oriented components.

Use it for camera acquisition, image conversion and processing pipelines that need to exchange images with rendering, simulation or other ASSIST plugins. Shared image ownership and formats are provided by Assist Image.

Example scenes in `scene/` demonstrate camera and loader workflows. Install the package with Assist Manager so that OpenCV and the required ASSIST modules are selected consistently.

## License

This public ASSIST module is distributed under the MIT License.
