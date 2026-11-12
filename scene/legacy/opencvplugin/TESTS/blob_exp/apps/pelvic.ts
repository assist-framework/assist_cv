// Pelvic segmentation (T005): native DICOM image, patient-space organ contours.
// Four independent contours: vagina, bladder, uterus, rectum. The DICOM images
// contain 16-bit segmentation labels; explicit tracker files retain the original
// manually tracked vagina and rectum rather than manufacturing missing pixels.
// T005 is the existing data source used by MRIOrgansData.ts in assist_pelvicregistration.
@plugins:
    assist_gdcm, assist_image, assist_cv
@assist:
    SegmentationFrame : BufferImageData
    SegmentationTransform : ImageTransform
    SegmentationMRI : GdcmDicomStreamer
        .filename = ../../../../../../../../simulation/assist_pelvicregistration/scenes/T005/data/outline_dcm
        .imageOut ~ SegmentationFrame
        .transform ~ SegmentationTransform

    VaginaPixels : OpenCVFileTracker
        .filename = ../../../../../../../../simulation/assist_pelvicregistration/scenes/T005/data/pt_vagina.txt
        .imageId = 0
    VaginaContour3D : OpenCV2D3DConverter
        .input ~ VaginaPixels.out
        .transform ~ SegmentationTransform

    BladderPixels : OpenCVContourTracker
        .image ~ SegmentationFrame
        .color_min = 65535
        .color_max = 65535
    BladderClusters : OpenCVClusterTracker
        .input ~ BladderPixels.out
        .distpoint = 4
    BladderContour3D : OpenCV2D3DConverter
        .input ~ BladderClusters.out
        .transform ~ SegmentationTransform

    UterusPixels : OpenCVContourTracker
        .image ~ SegmentationFrame
        .color_min = 52428
        .color_max = 52428
    UterusClusters : OpenCVClusterTracker
        .input ~ UterusPixels.out
        .distpoint = 4
    UterusContour3D : OpenCV2D3DConverter
        .input ~ UterusClusters.out
        .transform ~ SegmentationTransform

    RectumPixels : OpenCVFileTracker
        .filename = ../../../../../../../../simulation/assist_pelvicregistration/scenes/T005/data/pt_rectum.txt
        .imageId = 0
    RectumContour3D : OpenCV2D3DConverter
        .input ~ RectumPixels.out
        .transform ~ SegmentationTransform

    // A second, genuinely 3D image is required by the volume renderer;
    // the independent 2D segmentation stream above drives contour extraction.
    VolumeFrame : BufferImageData
    VolumeTransform : ImageTransform
    VolumeMRI : GdcmDicomStreamer
        .filename = ../../../../../../../../simulation/assist_pelvicregistration/scenes/T005/data/outline_dcm
        .load_volume = 1
        .imageOut ~ VolumeFrame
        .transform ~ VolumeTransform
    SegmentedPelvis : VolumeRendering
        .volume ~ VolumeFrame
        .transform ~ VolumeTransform
        .show_volume = 1
        .show_axial = 1
        .show_coronal = 0
        .show_sagittal = 0
        .axial_position = 0.5
        .opacity = 0.008

    VaginaPointsDisplay : ContourPointsRendering
        .points ~ VaginaContour3D.output
        .color = 1 0.3 0.3 1
        .point_size = 4

    BladderPointsDisplay : ContourPointsRendering
        .points ~ BladderContour3D.output
        .color = 0.3 0.85 1 1
        .point_size = 4

    UterusPointsDisplay : ContourPointsRendering
        .points ~ UterusContour3D.output
        .color = 1 0.75 0.2 1
        .point_size = 4

    RectumPointsDisplay : ContourPointsRendering
        .points ~ RectumContour3D.output
        .color = 0.45 1 0.4 1
        .point_size = 4
