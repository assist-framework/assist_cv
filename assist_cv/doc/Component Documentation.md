<p>This page is generated automatically.</p><p>Here you can find all the components listed in the factory for the plugin <strong>assist_cv</strong>.</p>

 + Data<\ref DataDataassistopencvOpenCVImageData>

 + Data<\ref DataDataassistutilsButton>

 + \ref ComponentassistopencvfilterOpenCVColorFilter

 + \ref ComponentassistopencvfilterOpenCVDiffFilter

 + \ref ComponentassistopencvfilterOpenCVDilateMask

 + \ref ComponentassistopencvfilterOpenCVDiskFilter

 + \ref ComponentassistopencvcalibrationOpenCVStereoCalibrator

 + \ref ComponentassistopencvfilterOpenCVApplyMaskFilter

 + \ref ComponentassistopencvfilterOpenCVBoxFilter

 + \ref ComponentassistopencvfilterOpenCVCannyFilter

 + \ref ComponentassistopencvfilterOpenCVFlipper

 + \ref ComponentassistopencvfilterOpenCVGaussianFilter

 + \ref ComponentassistopencvcalibrationOpenCV2D3DCalibrator

 + \ref ComponentassistopencvfilterOpenCVGreyFilter

 + \ref ComponentassistopencvfilterOpenCVLinearTransform

 + \ref ComponentassistopencvfilterOpenCVImageMaskFilter

 + \ref ComponentassistopencvfilterOpenCVPointMaskFilter

 + \ref ComponentassistopencvToolsOpenCVStdVectortoCvImage

 + \ref ComponentassistopencvLiverMarkerTrackerOpenCVTrackerTest

 + \ref ComponentassistopencvutilsOpenCV2D3DTriangulation

 + \ref ComponentassistopencvutilsOpenCVCropImage

 + \ref ComponentassistopencvarucoArucoDetection

 + \ref ComponentassistopencvcomputeTransformationComputeTransformation

 + \ref ComponentassistopencvLiverMarkerTrackerOpenCVComputeTransformMatrix

 + \ref ComponentassistopencvLiverMarkerTrackerOpenCVComputeTransformMatrix2D2D

 + \ref ComponentassistopencvLiverMarkerTrackerOpenCVHoughCircleTracker

 + \ref ComponentassistopencvOpenCVOpticalFlowTracker

 + \ref ComponentassistopencvLiverMarkerTrackerOpenCVPrintMarkers

 + \ref ComponentassistopencvcalibrationHandEyeCalibration

 + \ref ComponentassistopencvloaderOpenCVImageLoader

 + \ref ComponentassistopencvrecorderOpenCVImageRecorder

 + \ref ComponentassistopencvrecorderOpenCVPNGExporter

 + \ref ComponentassistopencvrecorderOpenCVVideoRecorder

 + \ref ComponentassistopencvfilterOpenCVFilter2D

 + \ref ComponentassistopencvstreamerOpenCVCameraStreamer

 + \ref ComponentassistopencvstreamerOpenCVPngStreamer

 + \ref ComponentassistopencvstreamerOpenCVVideoStreamer

 + \ref ComponentassistopencvfilterOpenCVSharpeningFilter

 + \ref ComponentassistopencvfilterOpenCVSobelFilter

 + \ref ComponentassistopencvfilterOpenCVThresholdFilter

 + \ref ComponentassistopencvfilterOpenCVErodeMask

 + \ref ComponentassistopencvutilsOpenCVDefaultIntrinsicMatrix

 + \ref ComponentassistopencvOpenCVTrackerDebug


\defgroup Component Component


\defgroup Componentassist assist
\ingroup Component


\defgroup Componentassistopencv assist::opencv
\ingroup Componentassist


\defgroup ComponentassistopencvLiverMarkerTracker assist::opencv::LiverMarkerTracker
\ingroup Componentassistopencv


\defgroup ComponentassistopencvLiverMarkerTrackerOpenCVComputeTransformMatrix OpenCVComputeTransformMatrix
\ingroup ComponentassistopencvLiverMarkerTracker
<h2>Description:</h2>
<p>* The `OpenCVComputeTransformMatrix` node computes a 3D affine transformation
    * matrix between two sets of 3D points (minimum of 4 points). It takes as input
    * the previous and current 3D marker positions, calculates the transformation,
    * and outputs it in a ProjectionMatrixData structure for downstream use in
    * visualization or further processing.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>Old 3D positions</strong>: First set of positions in 3D</li><li><strong>New 3D positions</strong>: Second set of positions in 3D</li></ul><h3>Output Links:</h3><ul><li><strong>Transform Matrix</strong>: Output of the 3D transformation matrix</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVComputeTransformMatrix` node computes a 3D affine transformation
    * matrix between two sets of 3D points (minimum of 4 points). It takes as input
    * the previous and current 3D marker positions, calculates the transformation,
    * and outputs it in a ProjectionMatrixData structure for downstream use in
    * visualization or further processing.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[Old 3D positions New 3D positions Transform Matrix ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>Old 3D positions</b> : First set of positions in 3D</li>
<li><b>New 3D positions</b> : Second set of positions in 3D</li>
<li><b>Transform Matrix</b> : Output of the 3D transformation matrix</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvLiverMarkerTrackerOpenCVComputeTransformMatrix2D2D OpenCVComputeTransformMatrix2D2D
\ingroup ComponentassistopencvLiverMarkerTracker
<h2>Description:</h2>
<p>* The `OpenCVComputeTransformMatrix2D2D` component computes a 2D affine transformation matrix
     that maps points from one 2D coordinate system (A) to another (B).
     It takes two sets of corresponding 2D points as input, calculates the affine transformation
     using a pseudo-inverse approach, and outputs the transform in multiple formats:
     as a flat vector, as a classic 3x4 matrix, and applies it to the input points to produce
     transformed points. This allows downstream tasks to directly use the computed transform for
     image or marker registration.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>Position in A</strong>: 2D positions in referential A</li><li><strong>Position in B</strong>: 2D positions in referential B</li></ul><h3>Output Links:</h3><ul><li><strong>Transform Matrix A->B</strong>: Affine transform from A to B as vector</li><li><strong>Transform Matrix</strong>: Affine transform in classic matrix format</li><li><strong>Std::Vector Output</strong>: Transformed 2D points</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVComputeTransformMatrix2D2D` component computes a 2D affine transformation matrix
     that maps points from one 2D coordinate system (A) to another (B).
     It takes two sets of corresponding 2D points as input, calculates the affine transformation
     using a pseudo-inverse approach, and outputs the transform in multiple formats:
     as a flat vector, as a classic 3x4 matrix, and applies it to the input points to produce
     transformed points. This allows downstream tasks to directly use the computed transform for
     image or marker registration.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[Position in A Position in B ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>Position in A</b> : 2D positions in referential A</li>
<li><b>Position in B</b> : 2D positions in referential B</li>
<li><b>Transform Matrix A->B</b> : Affine transform from A to B as vector</li>
<li><b>Transform Matrix</b> : Affine transform in classic matrix format</li>
<li><b>Std::Vector Output</b> : Transformed 2D points</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvLiverMarkerTrackerOpenCVHoughCircleTracker OpenCVHoughCircleTracker
\ingroup ComponentassistopencvLiverMarkerTracker
<h2>Description:</h2>
<p>OpenCVHoughCircleTracker: detects circular markers in an input image using the Hough Circle Transform. Outputs the detected circle centers and a visualization image with drawn circles. Parameters allow tuning the Canny thresholds, min/max radius, and minimum distance between centers.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>distpoint</strong> (<em>double</em>): Minimum distance between detected centers</li><li><strong>cany</strong> (<em>double</em>): Upper threshold for the internal Canny edge detector</li><li><strong>center</strong> (<em>double</em>): Threshold for center detection.</li><li><strong>minradius</strong> (<em>double</em>): Minimum radio to be detected. If unknown, put 1.0 as default.</li><li><strong>maxradius</strong> (<em>double</em>): Maximum radius to be detected. If unknown, put 10.0 as default</li></ul><h3>Input Links:</h3><ul><li><strong>image</strong>: image on which circles shoud be tracked</li></ul><h3>Output Links:</h3><ul><li><strong>out</strong>: Output 2D positions of the tracker</li><li><strong>circimg</strong>: image with hough circles on it</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: OpenCVHoughCircleTracker: detects circular markers in an input image using the Hough Circle Transform. Outputs the detected circle centers and a visualization image with drawn circles. Parameters allow tuning the Canny thresholds, min/max radius, and minimum distance between centers.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image out circimg ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>out</b> : Output 2D positions of the tracker</li>
<li><b>image</b> : image on which circles shoud be tracked</li>
<li><b>circimg</b> : image with hough circles on it</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>distpoint</b> : Minimum distance between detected centers</li>
<li><b>cany</b> : Upper threshold for the internal Canny edge detector</li>
<li><b>center</b> : Threshold for center detection.</li>
<li><b>minradius</b> : Minimum radio to be detected. If unknown, put 1.0 as default.</li>
<li><b>maxradius</b> : Maximum radius to be detected. If unknown, put 10.0 as default</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvLiverMarkerTrackerOpenCVPrintMarkers OpenCVPrintMarkers
\ingroup ComponentassistopencvLiverMarkerTracker
<h2>Description:</h2>
<p>* The `OpenCVPrintMarkers` component draws two sets of markers—real and tracked—onto
     * an input image, annotating them with distinct colors and index numbers. The resulting
     * image is output for visualization, updating automatically when the input image or
     * marker sets change.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>RealMarkers</strong>: Positions of the real markers</li><li><strong>TrackerMarkers</strong>: Positions of the tracked markers</li><li><strong>imageIn</strong>: Input image from tracker</li></ul><h3>Output Links:</h3><ul><li><strong>imageOut</strong>: Output image with drawn markers</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVPrintMarkers` component draws two sets of markers—real and tracked—onto
     * an input image, annotating them with distinct colors and index numbers. The resulting
     * image is output for visualization, updating automatically when the input image or
     * marker sets change.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[RealMarkers TrackerMarkers imageIn imageOut ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>RealMarkers</b> : Positions of the real markers</li>
<li><b>TrackerMarkers</b> : Positions of the tracked markers</li>
<li><b>imageIn</b> : Input image from tracker</li>
<li><b>imageOut</b> : Output image with drawn markers</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvLiverMarkerTrackerOpenCVTrackerTest OpenCVTrackerTest
\ingroup ComponentassistopencvLiverMarkerTracker
<h2>Description:</h2>
<p>* The OpenCVTrackerTest node simulates and/or overlays moving markers onto an image.
* It accepts an optional input image and produces an output OpenCV image with
* drawn markers. If no input image is connected it will create a blank image using
* configured image size. Marker count, size, speed, travel distance and intensity are
* configurable via parameters. The node reacts to a scheduler real-time event and
* to task validation events to update marker positions and render them each tick. *</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>Image_Size</strong> (<em>assist::core::Vec<4, unsigned int></em>): Image size as Vec4u: [xmin,ymin,width,height] (use to create image when no input provided)</li><li><strong>Number_of_Markers</strong> (<em>int</em>): Number of markers to simulate/draw</li><li><strong>Size_Markers</strong> (<em>int</em>): Radius of each marker in pixels</li><li><strong>Speed_Markers</strong> (<em>int</em>): Maximum per-tick movement magnitude for markers</li><li><strong>Distance_Markers</strong> (<em>int</em>): Range for time-between-direction-change for markers</li><li><strong>Intensity</strong> (<em>int</em>): Grayscale intensity value used to draw markers</li></ul><h3>Input Links:</h3><ul><li><strong>imageIn</strong>: Optional input image to draw markers on</li></ul><h3>Output Links:</h3><ul><li><strong>imageOut</strong>: Image output (single-channel OpenCV image used as output)</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The OpenCVTrackerTest node simulates and/or overlays moving markers onto an image.
* It accepts an optional input image and produces an output OpenCV image with
* drawn markers. If no input image is connected it will create a blank image using
* configured image size. Marker count, size, speed, travel distance and intensity are
* configurable via parameters. The node reacts to a scheduler real-time event and
* to task validation events to update marker positions and render them each tick. *<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[imageOut ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>imageOut</b> : Image output (single-channel OpenCV image used as output)</li>
<li><b>imageIn</b> : Optional input image to draw markers on</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>Image_Size</b> : Image size as Vec4u: [xmin,ymin,width,height] (use to create image when no input provided)</li>
<li><b>Number_of_Markers</b> : Number of markers to simulate/draw</li>
<li><b>Size_Markers</b> : Radius of each marker in pixels</li>
<li><b>Speed_Markers</b> : Maximum per-tick movement magnitude for markers</li>
<li><b>Distance_Markers</b> : Range for time-between-direction-change for markers</li>
<li><b>Intensity</b> : Grayscale intensity value used to draw markers</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvOpenCVOpticalFlowTracker OpenCVOpticalFlowTracker
\ingroup Componentassistopencv
<h2>Description:</h2>
<p>* The `OpenCVOpticalFlowTracker` component performs pyramidal Lucas–Kanade optical flow tracking
     * between an initial image and a current image. It accepts a list of input 2D points to track,
     * configurable window size, iteration count and pyramid levels, and outputs the tracked point
     * positions as well as a visual output image with tracked features highlighted. The component
     * validates inputs, keeps internal grayscale buffers for processing, and produces robust per-frame
     * tracking results suitable for real-time video or sequence processing.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>winsize</strong> (<em>assist::core::TRange<2, int></em>): this</li><li><strong>iter</strong> (<em>int</em>): this</li><li><strong>level</strong> (<em>int</em>): this</li><li><strong>draw_pts</strong> (<em>bool</em>): draw tracked points</li></ul><h3>Input Links:</h3><ul><li><strong>imageCurr</strong>: Current image</li><li><strong>imagePrev</strong>: Initial image</li><li><strong>in</strong>: input position</li></ul><h3>Output Links:</h3><ul><li><strong>out</strong>: Output 2D positions of the tracker</li><li><strong>outImage</strong>: Output image</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVOpticalFlowTracker` component performs pyramidal Lucas–Kanade optical flow tracking
     * between an initial image and a current image. It accepts a list of input 2D points to track,
     * configurable window size, iteration count and pyramid levels, and outputs the tracked point
     * positions as well as a visual output image with tracked features highlighted. The component
     * validates inputs, keeps internal grayscale buffers for processing, and produces robust per-frame
     * tracking results suitable for real-time video or sequence processing.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[imageCurr imagePrev in out ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>out</b> : Output 2D positions of the tracker</li>
<li><b>imageCurr</b> : Current image</li>
<li><b>imagePrev</b> : Initial image</li>
<li><b>outImage</b> : Output image</li>
<li><b>in</b> : input position</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>winsize</b> : this</li>
<li><b>iter</b> : this</li>
<li><b>level</b> : this</li>
<li><b>draw_pts</b> : draw tracked points</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvOpenCVTrackerDebug OpenCVTrackerDebug
\ingroup Componentassistopencv
<h2>Description:</h2>
<p>* The OpenCVTrackerDebug node visualizes tracked positions on an input image.
* It draws small blue circles at each position from a vector of 2D points.
* The node reacts to modifications of the input image or tracked positions, and
* also executes on task validation, producing an annotated OpenCVImageData output.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>image</strong>: Input image for tracker visualization</li><li><strong>in</strong>: Positions of the tracked points</li></ul><h3>Output Links:</h3><ul><li><strong>debugImage</strong>: Output image with tracker debug circles</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The OpenCVTrackerDebug node visualizes tracked positions on an input image.
* It draws small blue circles at each position from a vector of 2D points.
* The node reacts to modifications of the input image or tracked positions, and
* also executes on task validation, producing an annotated OpenCVImageData output.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image in debugImage ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Input image for tracker visualization</li>
<li><b>debugImage</b> : Output image with tracker debug circles</li>
<li><b>in</b> : Positions of the tracked points</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvTools assist::opencv::Tools
\ingroup Componentassistopencv


\defgroup ComponentassistopencvToolsOpenCVStdVectortoCvImage OpenCVStdVectortoCvImage
\ingroup ComponentassistopencvTools
<h2>Description:</h2>
<p>* The OpenCVStdVectortoCvImage node converts a std::vector<double> containing
* image pixel values into an OpenCV image. It supports optional transposition,
* normalization to 0–255, and resizing to a target resolution. The node reacts to
* modifications of the input vector and parameter changes (resolution/size/transposition/normalization)
* as well as task validation events, producing an OpenCVImageData output for downstream processing.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>Transpose</strong> (<em>bool</em>): Transpose the output image</li><li><strong>Normalization</strong> (<em>bool</em>): Normalize values to 0-255 for output</li><li><strong>Resolution</strong> (<em>assist::core::Vec<2, unsigned int></em>): Target resolution; used to resize output</li><li><strong>Size</strong> (<em>assist::core::Vec<2, unsigned int></em>): Original size of the input vector as Vec2u: [rows,cols]</li></ul><h3>Input Links:</h3><ul><li><strong>Std::Vector Input</strong>: Input std::vector<double> representing image pixels (row-major)</li></ul><h3>Output Links:</h3><ul><li><strong>imageOut</strong>: Image output (OpenCV single/double-channel matrix)</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The OpenCVStdVectortoCvImage node converts a std::vector<double> containing
* image pixel values into an OpenCV image. It supports optional transposition,
* normalization to 0–255, and resizing to a target resolution. The node reacts to
* modifications of the input vector and parameter changes (resolution/size/transposition/normalization)
* as well as task validation events, producing an OpenCVImageData output for downstream processing.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[Std::Vector Input imageOut ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>Std::Vector Input</b> : Input std::vector<double> representing image pixels (row-major)</li>
<li><b>imageOut</b> : Image output (OpenCV single/double-channel matrix)</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>Transpose</b> : Transpose the output image</li>
<li><b>Normalization</b> : Normalize values to 0-255 for output</li>
<li><b>Resolution</b> : Target resolution; used to resize output</li>
<li><b>Size</b> : Original size of the input vector as Vec2u: [rows,cols]</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup Componentassistopencvaruco assist::opencv::aruco
\ingroup Componentassistopencv


\defgroup ComponentassistopencvarucoArucoDetection ArucoDetection
\ingroup Componentassistopencvaruco
<h2>Description:</h2>
<p>* The `ArucoDetection` node detects Aruco and Charuco markers in an input image,
    * optionally draws detected markers, tracks a specified marker, and computes the
    * Charuco board pose. It supports both manual and automatic calibration modes
    * for the camera intrinsic parameters and outputs rotation, translation, and
    * number of detected corners.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>drawMarkers</strong> (<em>bool</em>): Enable drawing of detected markers</li><li><strong>computeCalibration</strong> (<em>bool</em>): Enable Charuco board calibration</li><li><strong>takePicture</strong> (<em>bool</em>): Take a picture for calibration</li><li><strong>idToTrack</strong> (<em>int</em>): ID of the marker to track</li><li><strong>thresholdCharuco</strong> (<em>double</em>): Pixel difference threshold for charuco detection</li></ul><h3>Input Links:</h3><ul><li><strong>inputImage</strong>: Input image for Aruco/Charuco detection</li><li><strong>drawCircleCoordinates</strong>: Coordinates for drawing circles on markers</li><li><strong>transformationMatrix</strong>: Transformation matrix input</li></ul><h3>Output Links:</h3><ul><li><strong>rotationBoard</strong>: Rotation vector of detected board</li><li><strong>translationBoard</strong>: Translation vector of detected board</li><li><strong>numberOfDetectedCorners</strong>: Number of detected charuco corners</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ArucoDetection` node detects Aruco and Charuco markers in an input image,
    * optionally draws detected markers, tracks a specified marker, and computes the
    * Charuco board pose. It supports both manual and automatic calibration modes
    * for the camera intrinsic parameters and outputs rotation, translation, and
    * number of detected corners.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[inputImage ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>inputImage</b> : Input image for Aruco/Charuco detection</li>
<li><b>drawCircleCoordinates</b> : Coordinates for drawing circles on markers</li>
<li><b>transformationMatrix</b> : Transformation matrix input</li>
<li><b>rotationBoard</b> : Rotation vector of detected board</li>
<li><b>translationBoard</b> : Translation vector of detected board</li>
<li><b>numberOfDetectedCorners</b> : Number of detected charuco corners</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>drawMarkers</b> : Enable drawing of detected markers</li>
<li><b>computeCalibration</b> : Enable Charuco board calibration</li>
<li><b>takePicture</b> : Take a picture for calibration</li>
<li><b>idToTrack</b> : ID of the marker to track</li>
<li><b>thresholdCharuco</b> : Pixel difference threshold for charuco detection</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup Componentassistopencvcalibration assist::opencv::calibration
\ingroup Componentassistopencv


\defgroup ComponentassistopencvcalibrationHandEyeCalibration HandEyeCalibration
\ingroup Componentassistopencvcalibration
<h2>Description:</h2>
<p>* The `HandEyeCalibration` component computes the hand-eye calibration transform between
     * a robot end effector and an optical marker system. It takes multiple samples of rigid
     * transformations from both the robot and optical system, performs calibration using
     * OpenCV's `calibrateHandEye`, and outputs the resulting rigid transformation for
     * downstream tasks.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>robotBase_endEffector</strong>: Vector of Rigid transforms from robot base to end effector samples</li><li><strong>opticalBase_marker</strong>: Vector of Rigid transforms from optical base to optical marker</li></ul><h3>Output Links:</h3><ul><li><strong>outTransform</strong>: Output transform computed from calibration</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `HandEyeCalibration` component computes the hand-eye calibration transform between
     * a robot end effector and an optical marker system. It takes multiple samples of rigid
     * transformations from both the robot and optical system, performs calibration using
     * OpenCV's `calibrateHandEye`, and outputs the resulting rigid transformation for
     * downstream tasks.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[robotBase_endEffector opticalBase_marker outTransform ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>robotBase_endEffector</b> : Vector of Rigid transforms from robot base to end effector samples</li>
<li><b>opticalBase_marker</b> : Vector of Rigid transforms from optical base to optical marker</li>
<li><b>outTransform</b> : Output transform computed from calibration</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvcalibrationOpenCV2D3DCalibrator OpenCV2D3DCalibrator
\ingroup Componentassistopencvcalibration
<h2>Description:</h2>
<p>* The `OpenCV2D3DCalibrator` component computes the extrinsic camera matrix (pose)
     * from a set of 3D points and their corresponding 2D image points using OpenCV's
     * solvePnP algorithm. It requires the camera intrinsic matrix and outputs the
     * extrinsic matrix representing the camera's position and orientation in the scene.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>markers3D</strong>: 3D points to match with 2D points</li><li><strong>markers2D</strong>: 2D points corresponding to 3D points</li><li><strong>intrinsicMatrix</strong>: Camera intrinsic matrix</li></ul><h3>Output Links:</h3><ul><li><strong>extrinsicMatrix</strong>: Output extrinsic camera matrix</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCV2D3DCalibrator` component computes the extrinsic camera matrix (pose)
     * from a set of 3D points and their corresponding 2D image points using OpenCV's
     * solvePnP algorithm. It requires the camera intrinsic matrix and outputs the
     * extrinsic matrix representing the camera's position and orientation in the scene.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[markers3D markers2D intrinsicMatrix ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>markers3D</b> : 3D points to match with 2D points</li>
<li><b>markers2D</b> : 2D points corresponding to 3D points</li>
<li><b>intrinsicMatrix</b> : Camera intrinsic matrix</li>
<li><b>extrinsicMatrix</b> : Output extrinsic camera matrix</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvcalibrationOpenCVStereoCalibrator OpenCVStereoCalibrator
\ingroup Componentassistopencvcalibration
<h2>Description:</h2>
<p>* The `OpenCVStereoCalibrator` node performs stereo calibration between two cameras.
     * It takes 3D object points and corresponding 2D points from both cameras, along
     * with intrinsic and distortion parameters. It computes the relative pose (R, T),
     * the fundamental matrix, and the essential matrix, making the data available for
     * downstream stereo vision processing within the task graph.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>obj_points</strong>: 3D positions in object coordinates</li><li><strong>cam1_points</strong>: List of 2D points from camera 1</li><li><strong>cam2_points</strong>: List of 2D points from camera 2</li><li><strong>cam1_intrinsicMatrix</strong>: Camera 1 intrinsic matrix</li><li><strong>cam2_intrinsicMatrix</strong>: Camera 2 intrinsic matrix</li><li><strong>cam1_distortionCoefficients</strong>: Camera 1 distortion coefficients</li><li><strong>cam2_distortionCoefficients</strong>: Camera 2 distortion coefficients</li><li><strong>resolution</strong>: Image resolution</li></ul><h3>Output Links:</h3><ul><li><strong>T_12</strong>: Pose transformation camera 1 -> 2</li><li><strong>fundamentalMatrix</strong>: Fundamental matrix camera 1 -> 2</li><li><strong>essentialMatrix</strong>: Essential matrix camera 1 -> 2</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVStereoCalibrator` node performs stereo calibration between two cameras.
     * It takes 3D object points and corresponding 2D points from both cameras, along
     * with intrinsic and distortion parameters. It computes the relative pose (R, T),
     * the fundamental matrix, and the essential matrix, making the data available for
     * downstream stereo vision processing within the task graph.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[obj_points cam1_points cam2_points cam1_intrinsicMatrix cam2_intrinsicMatrix cam1_distortionCoefficients cam2_distortionCoefficients resolution ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>obj_points</b> : 3D positions in object coordinates</li>
<li><b>cam1_points</b> : List of 2D points from camera 1</li>
<li><b>cam2_points</b> : List of 2D points from camera 2</li>
<li><b>cam1_intrinsicMatrix</b> : Camera 1 intrinsic matrix</li>
<li><b>cam2_intrinsicMatrix</b> : Camera 2 intrinsic matrix</li>
<li><b>cam1_distortionCoefficients</b> : Camera 1 distortion coefficients</li>
<li><b>cam2_distortionCoefficients</b> : Camera 2 distortion coefficients</li>
<li><b>resolution</b> : Image resolution</li>
<li><b>T_12</b> : Pose transformation camera 1 -> 2</li>
<li><b>fundamentalMatrix</b> : Fundamental matrix camera 1 -> 2</li>
<li><b>essentialMatrix</b> : Essential matrix camera 1 -> 2</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvcomputeTransformation assist::opencv::computeTransformation
\ingroup Componentassistopencv


\defgroup ComponentassistopencvcomputeTransformationComputeTransformation ComputeTransformation
\ingroup ComponentassistopencvcomputeTransformation
<h2>Description:</h2>
<p>* The `ComputeTransformation` node captures base and target poses to compute
    * a homogeneous transformation matrix for hand-eye calibration. It can operate
    * in automatic mode, periodically checking pose stability, or in button-triggered
    * mode. The node outputs the computed transformation matrix and supports
    * manual triggering of the hand-eye calibration procedure.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>computeTransfo</strong> (<em>bool</em>): Enable computation of transformation</li><li><strong>capturePosition</strong> (<em>bool</em>): Enable capture of current position</li><li><strong>computeHandEye</strong> (<em>bool</em>): Trigger hand-eye calibration computation</li></ul><h3>Input Links:</h3><ul><li><strong>rotationBase</strong>: Base rotation vector for calibration</li><li><strong>translationBase</strong>: Base translation vector for calibration</li><li><strong>numberOfDetectedCorners</strong>: Number of corners detected in current frame</li><li><strong>poseTarget</strong>: Target poses for calibration</li></ul><h3>Output Links:</h3><ul><li><strong>transformationMatrix</strong>: Output homogeneous transformation matrix</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `ComputeTransformation` node captures base and target poses to compute
    * a homogeneous transformation matrix for hand-eye calibration. It can operate
    * in automatic mode, periodically checking pose stability, or in button-triggered
    * mode. The node outputs the computed transformation matrix and supports
    * manual triggering of the hand-eye calibration procedure.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[rotationBase translationBase ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>rotationBase</b> : Base rotation vector for calibration</li>
<li><b>translationBase</b> : Base translation vector for calibration</li>
<li><b>numberOfDetectedCorners</b> : Number of corners detected in current frame</li>
<li><b>poseTarget</b> : Target poses for calibration</li>
<li><b>transformationMatrix</b> : Output homogeneous transformation matrix</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>computeTransfo</b> : Enable computation of transformation</li>
<li><b>capturePosition</b> : Enable capture of current position</li>
<li><b>computeHandEye</b> : Trigger hand-eye calibration computation</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup Componentassistopencvfilter assist::opencv::filter
\ingroup Componentassistopencv


\defgroup ComponentassistopencvfilterOpenCVApplyMaskFilter OpenCVApplyMaskFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVApplyMaskFilter` component applies a single-channel mask to an input image.
     For each pixel, the image intensity is multiplied by the corresponding mask value
     (normalized between 0 and 1), effectively keeping only the masked regions and
     setting other areas to zero. This is commonly used to isolate regions of interest
     in an image for further processing.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li><li><strong>mask</strong>: masked image</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVApplyMaskFilter` component applies a single-channel mask to an input image.
     For each pixel, the image intensity is multiplied by the corresponding mask value
     (normalized between 0 and 1), effectively keeping only the masked regions and
     setting other areas to zero. This is commonly used to isolate regions of interest
     in an image for further processing.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in mask ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>mask</b> : masked image</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVBoxFilter OpenCVBoxFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVBoxFilter` component filters an input image by only keeping pixels that lie within
     * specified rectangular boxes. Pixels outside the defined boxes are set to zero. The boxes are
     * defined as a vector of `Vec4i` representing their coordinates, enabling selective masking of
     * regions of interest in images for downstream processing.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>boxes</strong> (<em>std::vector<assist::core::Vec<4, int>, std::allocator<assist::core::Vec<4, int> > ></em>): boxes coordinates</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVBoxFilter` component filters an input image by only keeping pixels that lie within
     * specified rectangular boxes. Pixels outside the defined boxes are set to zero. The boxes are
     * defined as a vector of `Vec4i` representing their coordinates, enabling selective masking of
     * regions of interest in images for downstream processing.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>boxes</b> : boxes coordinates</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVCannyFilter OpenCVCannyFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVCannyFilter` component applies the Canny edge detection algorithm to an input image.
     * It first converts the image to grayscale if necessary, and then detects edges using the
     * lower and upper thresholds specified by the `d_cannyRangeThreshold` parameter. The output
     * image highlights detected edges as white lines on a black background.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>range</strong> (<em>assist::opencv::TTrackBar<2></em>): range of canny filter</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVCannyFilter` component applies the Canny edge detection algorithm to an input image.
     * It first converts the image to grayscale if necessary, and then detects edges using the
     * lower and upper thresholds specified by the `d_cannyRangeThreshold` parameter. The output
     * image highlights detected edges as white lines on a black background.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>range</b> : range of canny filter</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVColorFilter OpenCVColorFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVColorFilter` component performs color-based filtering on input images.
     * It allows defining minimum and maximum color thresholds, and optionally modifies pixels
     * that are inside or outside this color range. The component supports 1, 3, and 4 channel images,
     * enabling selective color replacement or masking for downstream image processing tasks.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>color_min</strong> (<em>assist::opencv::TTrackBar<3></em>): </li><li><strong>color_max</strong> (<em>assist::opencv::TTrackBar<3></em>): </li><li><strong>changeInside</strong> (<em>bool</em>): </li><li><strong>colorInside</strong> (<em>assist::core::Vec<4, int></em>): </li><li><strong>changeOutside</strong> (<em>bool</em>): </li><li><strong>colorOutside</strong> (<em>assist::core::Vec<4, int></em>): </li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVColorFilter` component performs color-based filtering on input images.
     * It allows defining minimum and maximum color thresholds, and optionally modifies pixels
     * that are inside or outside this color range. The component supports 1, 3, and 4 channel images,
     * enabling selective color replacement or masking for downstream image processing tasks.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>color_min</b> : </li>
<li><b>color_max</b> : </li>
<li><b>changeInside</b> : </li>
<li><b>colorInside</b> : </li>
<li><b>changeOutside</b> : </li>
<li><b>colorOutside</b> : </li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVDiffFilter OpenCVDiffFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVDiffFilter` component computes the per-pixel absolute difference between
     two images. It takes a primary input image and a secondary input image (`d_diff`),
     converts them to RGB if necessary, and produces an output image highlighting the
     differences. This filter is useful for motion detection, change detection, or any
     application that requires visualizing differences between two frames.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li><li><strong>image2</strong>: second image</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVDiffFilter` component computes the per-pixel absolute difference between
     two images. It takes a primary input image and a secondary input image (`d_diff`),
     converts them to RGB if necessary, and produces an output image highlighting the
     differences. This filter is useful for motion detection, change detection, or any
     application that requires visualizing differences between two frames.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in image2 ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>image2</b> : second image</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVDilateMask OpenCVDilateMask
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVDilateMask` component performs morphological dilation on a binarized
     input mask. It expands the white regions of the mask according to a user-defined
     elliptical kernel size, effectively enlarging features and filling small gaps
     in the mask. This is commonly used in image preprocessing to strengthen detected
     regions.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>kernel</strong> (<em>unsigned long</em>): kernel size</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVDilateMask` component performs morphological dilation on a binarized
     input mask. It expands the white regions of the mask according to a user-defined
     elliptical kernel size, effectively enlarging features and filling small gaps
     in the mask. This is commonly used in image preprocessing to strengthen detected
     regions.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>kernel</b> : kernel size</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVDiskFilter OpenCVDiskFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVDiskFilter` class is an OpenCV-based image filter that masks an image outside
   * specified circular regions (disks). Users define the disk centers (`p_diskCenters`) and a
   * radius (`p_diskRadius`) which is applied to all disks if a single value is provided. During
   * the `apply` method, each pixel is checked against all disks using the `inDisk` function, and
   * pixels outside all disks are set to zero (black). This allows selective filtering of image
   * areas while preserving the content inside defined disks. The filter integrates with Assist's
   * OpenCV filter framework and supports dynamic updates through parameter modifications.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>diskCenters</strong> (<em>std::vector<assist::core::Vec<2, int>, std::allocator<assist::core::Vec<2, int> > ></em>): disk coordinates</li><li><strong>diskRadius</strong> (<em>double</em>): disk radius, the first one is used for every disk if #radius != #coordinates</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVDiskFilter` class is an OpenCV-based image filter that masks an image outside
   * specified circular regions (disks). Users define the disk centers (`p_diskCenters`) and a
   * radius (`p_diskRadius`) which is applied to all disks if a single value is provided. During
   * the `apply` method, each pixel is checked against all disks using the `inDisk` function, and
   * pixels outside all disks are set to zero (black). This allows selective filtering of image
   * areas while preserving the content inside defined disks. The filter integrates with Assist's
   * OpenCV filter framework and supports dynamic updates through parameter modifications.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>diskCenters</b> : disk coordinates</li>
<li><b>diskRadius</b> : disk radius, the first one is used for every disk if #radius != #coordinates</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVErodeMask OpenCVErodeMask
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVErodeMask` component applies an erosion operation to a binary input mask.
     * It uses a structuring element of configurable kernel size to erode the mask, effectively
     * shrinking white regions and removing small noise. The kernel size can be adjusted via the
     * `p_kernel_size` parameter.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>kernel</strong> (<em>unsigned long</em>): kernel size</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVErodeMask` component applies an erosion operation to a binary input mask.
     * It uses a structuring element of configurable kernel size to erode the mask, effectively
     * shrinking white regions and removing small noise. The kernel size can be adjusted via the
     * `p_kernel_size` parameter.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>kernel</b> : kernel size</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVFilter2D OpenCVFilter2D
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVFilter2D` component performs signal enhancement on an input image using a custom
     * 2D convolution kernel. The kernel size is configurable, and the filter is applied via OpenCV's
     * `filter2D` function. This component emphasizes central pixels while suppressing surrounding ones,
     * effectively enhancing image features.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>kernelsize</strong> (<em>int</em>): size of convolution kernel</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVFilter2D` component performs signal enhancement on an input image using a custom
     * 2D convolution kernel. The kernel size is configurable, and the filter is applied via OpenCV's
     * `filter2D` function. This component emphasizes central pixels while suppressing surrounding ones,
     * effectively enhancing image features.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>kernelsize</b> : size of convolution kernel</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVFlipper OpenCVFlipper
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVDiskFilter` class is an OpenCV-based image filter that masks an image outside
   * specified circular regions (disks). Users define the disk centers (`p_diskCenters`) and a
   * radius (`p_diskRadius`) which is applied to all disks if a single value is provided. During
   * the `apply` method, each pixel is checked against all disks using the `inDisk` function, and
   * pixels outside all disks are set to zero (black). This allows selective filtering of image
   * areas while preserving the content inside defined disks. The filter integrates with Assist's
   * OpenCV filter framework and supports dynamic updates through parameter modifications.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>axis</strong> (<em>int</em>): axis to flip [-1 .. 1]</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVDiskFilter` class is an OpenCV-based image filter that masks an image outside
   * specified circular regions (disks). Users define the disk centers (`p_diskCenters`) and a
   * radius (`p_diskRadius`) which is applied to all disks if a single value is provided. During
   * the `apply` method, each pixel is checked against all disks using the `inDisk` function, and
   * pixels outside all disks are set to zero (black). This allows selective filtering of image
   * areas while preserving the content inside defined disks. The filter integrates with Assist's
   * OpenCV filter framework and supports dynamic updates through parameter modifications.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>axis</b> : axis to flip [-1 .. 1]</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVGaussianFilter OpenCVGaussianFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVGaussianFilter` class is an OpenCV-based image filter that applies a Gaussian blur
   * to smooth or reduce noise in an image. The filter's kernel size is controlled by the parameter
   * `p_gaussianSize`, which specifies the width and height of the Gaussian window. If the provided
   * dimensions are even, they are automatically incremented to the nearest odd number to satisfy
   * OpenCV requirements. The `apply` method performs the Gaussian blur on the input image and
   * outputs the smoothed result. This filter integrates seamlessly with Assist's OpenCV filter
   * framework and supports dynamic parameter adjustments.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>winsize</strong> (<em>assist::opencv::TTrackBar<2></em>): window size of the filter</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVGaussianFilter` class is an OpenCV-based image filter that applies a Gaussian blur
   * to smooth or reduce noise in an image. The filter's kernel size is controlled by the parameter
   * `p_gaussianSize`, which specifies the width and height of the Gaussian window. If the provided
   * dimensions are even, they are automatically incremented to the nearest odd number to satisfy
   * OpenCV requirements. The `apply` method performs the Gaussian blur on the input image and
   * outputs the smoothed result. This filter integrates seamlessly with Assist's OpenCV filter
   * framework and supports dynamic parameter adjustments.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>winsize</b> : window size of the filter</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVGreyFilter OpenCVGreyFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVGreyFilter` component converts input images to grayscale, optionally
     * normalizing the pixel values and inverting black/white. For single-channel images,
     * it can convert them to 3-channel color. The task automatically reacts to parameter
     * modifications and applies the filter when triggered.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>Normalization</strong> (<em>bool</em>): Normalize the output image</li><li><strong>Inverse</strong> (<em>bool</em>): Inverse black and white</li><li><strong>Color</strong> (<em>bool</em>): if image input is grey, will change it into color</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVGreyFilter` component converts input images to grayscale, optionally
     * normalizing the pixel values and inverting black/white. For single-channel images,
     * it can convert them to 3-channel color. The task automatically reacts to parameter
     * modifications and applies the filter when triggered.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>Normalization</b> : Normalize the output image</li>
<li><b>Inverse</b> : Inverse black and white</li>
<li><b>Color</b> : if image input is grey, will change it into color</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVImageMaskFilter OpenCVImageMaskFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVImageMaskFilter` component applies a color-based mask to an input image.
     * It uses a reference mask image to identify pixels of a specified color and replaces all other
     * pixels with a defined replacement color. This enables selective masking of image regions
     * based on color, effectively filtering out unwanted parts of the image for further processing.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>color</strong> (<em>assist::core::Vec<4, int></em>): color of the mask</li><li><strong>colorReplace</strong> (<em>assist::core::Vec<4, int></em>): color replaced</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li><li><strong>mask</strong>: masked image</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVImageMaskFilter` component applies a color-based mask to an input image.
     * It uses a reference mask image to identify pixels of a specified color and replaces all other
     * pixels with a defined replacement color. This enables selective masking of image regions
     * based on color, effectively filtering out unwanted parts of the image for further processing.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in mask ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>mask</b> : masked image</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>color</b> : color of the mask</li>
<li><b>colorReplace</b> : color replaced</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVLinearTransform OpenCVLinearTransform
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVLinearTransform` component applies a linear intensity transformation to an image.
     Each pixel is adjusted using the formula `out(i,j) = contrast * in(i,j) + brightness`,
     where `contrast` and `brightness` are controlled via the corresponding TrackBar parameters.
     This allows dynamic adjustment of image contrast and brightness for visualization or preprocessing purposes.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>contrast</strong> (<em>assist::opencv::TTrackBar<1></em>): contrast</li><li><strong>brightness</strong> (<em>assist::opencv::TTrackBar<1></em>): brightness</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVLinearTransform` component applies a linear intensity transformation to an image.
     Each pixel is adjusted using the formula `out(i,j) = contrast * in(i,j) + brightness`,
     where `contrast` and `brightness` are controlled via the corresponding TrackBar parameters.
     This allows dynamic adjustment of image contrast and brightness for visualization or preprocessing purposes.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>contrast</b> : contrast</li>
<li><b>brightness</b> : brightness</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVPointMaskFilter OpenCVPointMaskFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVPointMaskFilter` class is an OpenCV-based image filter that applies a mask around a
   * set of 2D points. The filter allows customization of the mask radius (`p_dist`), fade factors
   * (`p_decrease` and `p_increase`), and colors for pixels inside (`p_colorInside`) and outside
   * (`p_colorOutside`) the mask. The main `apply` method copies the source image to the destination,
   * then iterates over the defined mask points and colors pixels within a circular region around
   * each point. Pixels outside the mask are left unchanged or could be modified via `p_colorOutside`.
   * This class integrates easily with the Assist OpenCV filter framework and provides real-time
   * adjustable parameters via trackbars.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>dist</strong> (<em>assist::opencv::TTrackBar<1></em>): distance between points</li><li><strong>decrease</strong> (<em>assist::opencv::TTrackBar<1></em>): decrease fade factor</li><li><strong>increase</strong> (<em>assist::opencv::TTrackBar<1></em>): increase fade factor</li><li><strong>colorInside</strong> (<em>assist::opencv::TTrackBar<3></em>): change color inside mask</li><li><strong>colorOutside</strong> (<em>assist::opencv::TTrackBar<3></em>): change color outsidemask</li><li><strong>points</strong> (<em>std::vector<assist::core::Vec<2, double>, std::allocator<assist::core::Vec<2, double> > ></em>): list of mask points</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVPointMaskFilter` class is an OpenCV-based image filter that applies a mask around a
   * set of 2D points. The filter allows customization of the mask radius (`p_dist`), fade factors
   * (`p_decrease` and `p_increase`), and colors for pixels inside (`p_colorInside`) and outside
   * (`p_colorOutside`) the mask. The main `apply` method copies the source image to the destination,
   * then iterates over the defined mask points and colors pixels within a circular region around
   * each point. Pixels outside the mask are left unchanged or could be modified via `p_colorOutside`.
   * This class integrates easily with the Assist OpenCV filter framework and provides real-time
   * adjustable parameters via trackbars.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>dist</b> : distance between points</li>
<li><b>decrease</b> : decrease fade factor</li>
<li><b>increase</b> : increase fade factor</li>
<li><b>colorInside</b> : change color inside mask</li>
<li><b>colorOutside</b> : change color outsidemask</li>
<li><b>points</b> : list of mask points</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVSharpeningFilter OpenCVSharpeningFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVSharpeningFilter` component sharpens an image using a Laplacian-based
     kernel. It converts the input image to grayscale, applies a convolution with a
     user-selectable Laplacian kernel, and enhances edges by subtracting the Laplacian
     from the original image. The resulting image has accentuated details and improved
     contrast along edges.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>kernel</strong> (<em>assist::opencv::TTrackBar<1></em>): this</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVSharpeningFilter` component sharpens an image using a Laplacian-based
     kernel. It converts the input image to grayscale, applies a convolution with a
     user-selectable Laplacian kernel, and enhances edges by subtracting the Laplacian
     from the original image. The resulting image has accentuated details and improved
     contrast along edges.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>kernel</b> : this</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVSobelFilter OpenCVSobelFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVSobelFilter` component applies the Sobel operator to an input image to approximate
     * its derivatives in the horizontal and vertical directions. It first converts the image to
     * grayscale, computes the gradients along X and Y axes using Sobel, converts them to absolute
     * values, and then combines them to produce an output image that highlights edges and intensity
     * changes.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVSobelFilter` component applies the Sobel operator to an input image to approximate
     * its derivatives in the horizontal and vertical directions. It first converts the image to
     * grayscale, computes the gradients along X and Y axes using Sobel, converts them to absolute
     * values, and then combines them to produce an output image that highlights edges and intensity
     * changes.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvfilterOpenCVThresholdFilter OpenCVThresholdFilter
\ingroup Componentassistopencvfilter
<h2>Description:</h2>
<p>* The `OpenCVThresholdFilter` class is an OpenCV-based image filter that applies a threshold
   * operation to convert a grayscale image into a binary image. Users can set the threshold
   * value (`p_threshold_value`) and the thresholding type (`p_threshold_type`) via parameters.
   * Supported threshold types include binary, binary inverted, truncation, tozero, and tozero
   * inverted (OpenCV types). The `apply` method first converts the input image to grayscale
   * (if needed) and then applies the selected threshold, producing a binary output where pixel
   * values are either zero or the maximum value (255), depending on the threshold logic. This
   * filter is compatible with Assist's OpenCV filter framework and supports dynamic parameter
   * updates.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>value</strong> (<em>assist::opencv::TTrackBar<1></em>): threshold value</li><li><strong>threshold_type</strong> (<em>assist::opencv::TTrackBar<1></em>): threshold type</li></ul><h3>Input Links:</h3><ul><li><strong>in</strong>: Input image for filtering</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVThresholdFilter` class is an OpenCV-based image filter that applies a threshold
   * operation to convert a grayscale image into a binary image. Users can set the threshold
   * value (`p_threshold_value`) and the thresholding type (`p_threshold_type`) via parameters.
   * Supported threshold types include binary, binary inverted, truncation, tozero, and tozero
   * inverted (OpenCV types). The `apply` method first converts the input image to grayscale
   * (if needed) and then applies the selected threshold, producing a binary output where pixel
   * values are either zero or the maximum value (255), depending on the threshold logic. This
   * filter is compatible with Assist's OpenCV filter framework and supports dynamic parameter
   * updates.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>in</b> : Input image for filtering</li>
<li><b>out</b> : Output filtered image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>value</b> : threshold value</li>
<li><b>threshold_type</b> : threshold type</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup Componentassistopencvloader assist::opencv::loader
\ingroup Componentassistopencv


\defgroup ComponentassistopencvloaderOpenCVImageLoader OpenCVImageLoader
\ingroup Componentassistopencvloader
<h2>Description:</h2>
<p>* The `OpenCVImageLoader` component provides a base class for loading images
     * from a file source. It optionally converts images from BGR to RGB and
     * streams them as OpenCV matrices for further processing in the task graph.
     * Inputs include the filename and a parameter controlling BGR-to-RGB conversion.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>BGRtoRGB</strong> (<em>bool</em>): Convert BGR image to RGB</li></ul><h3>Input Links:</h3><ul><li><strong>Filename</strong>: Name of the file to load</li></ul><h3>Output Links:</h3><ul><li><strong>image</strong>: Image output link</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVImageLoader` component provides a base class for loading images
     * from a file source. It optionally converts images from BGR to RGB and
     * streams them as OpenCV matrices for further processing in the task graph.
     * Inputs include the filename and a parameter controlling BGR-to-RGB conversion.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[Filename image ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Image output link</li>
<li><b>Filename</b> : Name of the file to load</li>
<li><b>resolution</b> : Image resolution (width, height)</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>BGRtoRGB</b> : Convert BGR image to RGB</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup Componentassistopencvrecorder assist::opencv::recorder
\ingroup Componentassistopencv


\defgroup ComponentassistopencvrecorderOpenCVImageRecorder OpenCVImageRecorder
\ingroup Componentassistopencvrecorder
<h2>Description:</h2>
<p>* The `OpenCVImageRecorder` node saves input images to disk when a button is pressed.
     * It takes an image, a filename, and a trigger button as inputs. When the button
     * is activated, it validates the filename and writes the image to disk using OpenCV,
     * providing a simple mechanism to capture and store images within the task graph.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>image_in</strong>: Input image to save</li><li><strong>filename</strong>: Name of the file to save, e.g., /home/.../image.jpg</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVImageRecorder` node saves input images to disk when a button is pressed.
     * It takes an image, a filename, and a trigger button as inputs. When the button
     * is activated, it validates the filename and writes the image to disk using OpenCV,
     * providing a simple mechanism to capture and store images within the task graph.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image_in filename ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image_in</b> : Input image to save</li>
<li><b>filename</b> : Name of the file to save, e.g., /home/.../image.jpg</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvrecorderOpenCVPNGExporter OpenCVPNGExporter
\ingroup Componentassistopencvrecorder
<h2>Description:</h2>
<p>* The `OpenCVPNGExporter` class exports incoming OpenCV images as PNG files.
     * It optionally resizes images, converts them to RGB, and saves them using a filename prefix.
     * The task is triggered via a scheduler signal, and saving is controlled with a boolean parameter.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>Save</strong> (<em>bool</em>): True to save image, False to skip</li><li><strong>resolution</strong> (<em>assist::core::Vec<2, unsigned int></em>): Resize image to this resolution, {0,0} to keep original</li></ul><h3>Input Links:</h3><ul><li><strong>image in</strong>: Input image to export</li><li><strong>Filename</strong>: Output filename prefix for exported PNG</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVPNGExporter` class exports incoming OpenCV images as PNG files.
     * It optionally resizes images, converts them to RGB, and saves them using a filename prefix.
     * The task is triggered via a scheduler signal, and saving is controlled with a boolean parameter.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image in Filename ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image in</b> : Input image to export</li>
<li><b>Filename</b> : Output filename prefix for exported PNG</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>Save</b> : True to save image, False to skip</li>
<li><b>resolution</b> : Resize image to this resolution, {0,0} to keep original</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvrecorderOpenCVVideoRecorder OpenCVVideoRecorder
\ingroup Componentassistopencvrecorder
<h2>Description:</h2>
<p>* The `OpenCVVideoRecorder` component streams images from an input source, records them to disk as individual frames,
     * and compiles them into a video file upon user request. It supports starting, saving, or discarding the recording
     * using button inputs, handles optional resolution resizing, and computes the video frame rate for output.
     * The scheduler signal drives the recording process within the task graph.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>Filename</strong> (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): Output filename for the recorded video</li><li><strong>resolution</strong> (<em>assist::core::Vec<2, unsigned int></em>): Resolution of video, {0,0} to keep input image size</li><li><strong>Save</strong> (<em>assist::utils::Button</em>): Click once to start recording, second time to save video</li><li><strong>Discard</strong> (<em>assist::utils::Button</em>): Click to cancel recording and delete current frames</li></ul><h3>Input Links:</h3><ul><li><strong>image in</strong>: Input image for video recording</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVVideoRecorder` component streams images from an input source, records them to disk as individual frames,
     * and compiles them into a video file upon user request. It supports starting, saving, or discarding the recording
     * using button inputs, handles optional resolution resizing, and computes the video frame rate for output.
     * The scheduler signal drives the recording process within the task graph.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[image in ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image in</b> : Input image for video recording</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>Filename</b> : Output filename for the recorded video</li>
<li><b>resolution</b> : Resolution of video, {0,0} to keep input image size</li>
<li><b>Save</b> : Click once to start recording, second time to save video</li>
<li><b>Discard</b> : Click to cancel recording and delete current frames</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup Componentassistopencvstreamer assist::opencv::streamer
\ingroup Componentassistopencv


\defgroup ComponentassistopencvstreamerOpenCVCameraStreamer OpenCVCameraStreamer
\ingroup Componentassistopencvstreamer
<h2>Description:</h2>
<p>* The `OpenCVCameraStreamer` component streams images from a connected camera using OpenCV.
     It allows configuration of camera ID, resolution (width and height), autofocus, and color space conversion.
     Internally, it runs a separate thread to continuously grab frames from the camera.
     The `decodeImage` method retrieves the latest frame, optionally converting its color space,
     providing downstream components with real-time video input for further processing.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>cameraID</strong> (<em>int</em>): this</li><li><strong>autofocusOff</strong> (<em>bool</em>): disable autofocus</li><li><strong>colorSpaceConvert</strong> (<em>int</em>): color Space Convert</li><li><strong>Height</strong> (<em>int</em>): Height of the image</li><li><strong>Width</strong> (<em>int</em>): Width of the image</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVCameraStreamer` component streams images from a connected camera using OpenCV.
     It allows configuration of camera ID, resolution (width and height), autofocus, and color space conversion.
     Internally, it runs a separate thread to continuously grab frames from the camera.
     The `decodeImage` method retrieves the latest frame, optionally converting its color space,
     providing downstream components with real-time video input for further processing.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Image output for streaming</li>
<li><b>resolution</b> : Image resolution (width, height)</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>cameraID</b> : this</li>
<li><b>autofocusOff</b> : disable autofocus</li>
<li><b>colorSpaceConvert</b> : color Space Convert</li>
<li><b>Height</b> : Height of the image</li>
<li><b>Width</b> : Width of the image</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvstreamerOpenCVPngStreamer OpenCVPngStreamer
\ingroup Componentassistopencvstreamer
<h2>Description:</h2>
<p>* The `OpenCVPngStreamer` component streams PNG images from a specified directory,
     * optionally filtered by a filename prefix and sequence range. It supports large
     * collections using filenames or smaller collections using in-memory images, converting
     * them to RGB format before streaming. The node updates the image output dynamically
     * based on the scheduler signal.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>directory</strong> (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): Directory name containing PNG images</li><li><strong>seqImage</strong> (<em>assist::core::Vec<2, unsigned int></em>): Range of image sequence to stream</li><li><strong>extremum</strong> (<em>assist::core::Vec<2, unsigned int></em>): Min and max of image sequence</li><li><strong>file</strong> (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): Base name of the current file sequence</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVPngStreamer` component streams PNG images from a specified directory,
     * optionally filtered by a filename prefix and sequence range. It supports large
     * collections using filenames or smaller collections using in-memory images, converting
     * them to RGB format before streaming. The node updates the image output dynamically
     * based on the scheduler signal.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Image output for streaming</li>
<li><b>resolution</b> : Image resolution (width, height)</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>directory</b> : Directory name containing PNG images</li>
<li><b>seqImage</b> : Range of image sequence to stream</li>
<li><b>extremum</b> : Min and max of image sequence</li>
<li><b>file</b> : Base name of the current file sequence</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvstreamerOpenCVVideoStreamer OpenCVVideoStreamer
\ingroup Componentassistopencvstreamer
<h2>Description:</h2>
<p>* The `OpenCVVideoStreamer` component streams images from a video file using OpenCV.
     It supports both small and large videos: for small videos, it caches frames in memory for fast replay,
     while for large videos it reads frames sequentially to avoid memory overflow.
     The component automatically handles reopening the file when the end is reached and provides the latest frame
     via the `decodeImage` method. The video file path is set through the `Filename` parameter.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>Filename</strong> (<em>assist::core::Filename</em>): Name of your file</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVVideoStreamer` component streams images from a video file using OpenCV.
     It supports both small and large videos: for small videos, it caches frames in memory for fast replay,
     while for large videos it reads frames sequentially to avoid memory overflow.
     The component automatically handles reopening the file when the end is reached and provides the latest frame
     via the `decodeImage` method. The video file path is set through the `Filename` parameter.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li><li><em>TaskInput_OnTaskValidation</em>: {<strong>TaskInput_OnTaskValidation</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>image</b> : Image output for streaming</li>
<li><b>resolution</b> : Image resolution (width, height)</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>Filename</b> : Name of your file</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup Componentassistopencvutils assist::opencv::utils
\ingroup Componentassistopencv


\defgroup ComponentassistopencvutilsOpenCV2D3DTriangulation OpenCV2D3DTriangulation
\ingroup Componentassistopencvutils
<h2>Description:</h2>
<p>* The OpenCV2D3DTriangulation node triangulates corresponding 2D points from two camera views
* into 3D coordinates. It takes two sets of 2D points and their respective projection matrices,
* performs homogeneous coordinate triangulation using OpenCV, and outputs a vector of 3D points
* suitable for downstream processing in a 3D reconstruction or tracking pipeline.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>cam1_points</strong>: 2D positions from camera 1</li><li><strong>cam2_points</strong>: 2D positions from camera 2</li><li><strong>projectionMatrix1</strong>: Projection matrix of camera 1</li><li><strong>projectionMatrix2</strong>: Projection matrix of camera 2</li></ul><h3>Output Links:</h3><ul><li><strong>output</strong>: Output 3D positions</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The OpenCV2D3DTriangulation node triangulates corresponding 2D points from two camera views
* into 3D coordinates. It takes two sets of 2D points and their respective projection matrices,
* performs homogeneous coordinate triangulation using OpenCV, and outputs a vector of 3D points
* suitable for downstream processing in a 3D reconstruction or tracking pipeline.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[cam1_points cam2_points projectionMatrix1 projectionMatrix2 output ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>cam1_points</b> : 2D positions from camera 1</li>
<li><b>cam2_points</b> : 2D positions from camera 2</li>
<li><b>projectionMatrix1</b> : Projection matrix of camera 1</li>
<li><b>projectionMatrix2</b> : Projection matrix of camera 2</li>
<li><b>output</b> : Output 3D positions</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvutilsOpenCVCropImage OpenCVCropImage
\ingroup Componentassistopencvutils
<h2>Description:</h2>
<p>* The `OpenCVCropImage` component crops a given input image between two user-defined
     * points. It outputs the resulting image while ensuring the crop region stays within
     * the original image bounds. This node dynamically updates the output whenever the
     * input image or cropping points change.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>imageIn</strong>: Input image to crop</li><li><strong>FirstPoint</strong>: Top-left corner of cropping region</li><li><strong>SecondPoint</strong>: Bottom-right corner of cropping region</li></ul><h3>Output Links:</h3><ul><li><strong>imageOut</strong>: Cropped output image</li></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: * The `OpenCVCropImage` component crops a given input image between two user-defined
     * points. It outputs the resulting image while ensuring the crop region stays within
     * the original image bounds. This node dynamically updates the output whenever the
     * input image or cropping points change.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[imageIn FirstPoint SecondPoint imageOut ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>imageIn</b> : Input image to crop</li>
<li><b>FirstPoint</b> : Top-left corner of cropping region</li>
<li><b>SecondPoint</b> : Bottom-right corner of cropping region</li>
<li><b>imageOut</b> : Cropped output image</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistopencvutilsOpenCVDefaultIntrinsicMatrix OpenCVDefaultIntrinsicMatrix
\ingroup Componentassistopencvutils
<h2>Description:</h2>
<p>
The `OpenCVDefaultIntrinsicMatrix` node computes a basic camera intrinsic matrix
either from an image resolution or directly from an input OpenCV image.
It updates the output intrinsic matrix whenever the resolution or image changes,
using centered principal points and focal lengths proportional to the image size.
</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul><h3>Input Links:</h3><ul><li><strong>Resolution Point</strong>: Resolution</li><li><strong>Image In</strong>: Image In</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong>setFromResolution</strong>: set Intrinsics Matrix with Resolution<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[Resolution Point ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li></ul></li></ul></li><li> <strong>setFromImage</strong>: set Intrinsics Matrix with Image<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[Image In ]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnModification</em>: {<strong>[]</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>Resolution Point</b> : Resolution</li>
<li><b>Image In</b> : Image In</li>
<li><b>imageIn</b> : Image input</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup Data Data


\defgroup DataDataassistopencvOpenCVImageData Data<assist::opencv::OpenCVImageData>
\ingroup Data
<h2>Description:</h2>
<p>* The `OpenCVImageData` class wraps an `cv::Mat` to provide a `BaseImageData`-compatible
   * image container. It supports construction and copying from raw data buffers, `BufferImageData`,
   * other `BaseImageData` instances, or another `OpenCVImageData`. The class handles multi-channel
   * images, standard pixel depths (8-bit, 16-bit, 32-bit float), and volumetric data by copying
   * only the first slice when `volumeDepth > 1`. Standard image properties such as width, height,
   * channels, depth, and volumeDepth are exposed, and the raw pixel data can be accessed as a
   * contiguous unsigned char array. Users can also access the underlying OpenCV `cv::Mat` directly
   * through `asCVMat()`. This class integrates OpenCV images into frameworks expecting `BaseImageData` objects.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>connect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>disconnect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>get_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>print(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>set_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
</ul>
</details>


\defgroup DataDataassistutilsButton Data<assist::utils::Button>
\ingroup Data
<h2>Description:</h2>
<p>* The `Button` class provides a simple utility object identified by a
                 * customizable name. It offers basic setters and getters for the button’s
                 * label, and defines minimal stream operators for integration within the
                 * framework’s data handling system.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>connect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>disconnect(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Connect to a node</li>
<li><b>get_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>print(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
<li><b>set_value_str(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get an object from the graph</li>
</ul>
</details>


