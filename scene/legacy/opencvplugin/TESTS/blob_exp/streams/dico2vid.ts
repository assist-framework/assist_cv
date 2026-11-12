Convert an ordered DICOM image series into a recorded video stream.
Read medical image frames, preview them in OpenCV, and export the sequence
for downstream video-based imaging workflows.

@plugins:
    assist_gdcm, assist_image, assist_cv
@assist:
    // The original /home/omar DICOM directory is unavailable.
    // Demonstration series supplied by assist_assets; replace this path
    // when the original experimental DICOM series becomes available.
    Clock : RTScheduler
        .ellapsed = 1000

    DicomFrame : BufferImageData

    DicomStream : GdcmDicomStreamer
        .filename = Projects/assist_sperry/Demos/Full-Simu/Shared-Control_FIX_IIWA/CASA2025/data/InVivoModels/DICOMS/pose_2
        .imageOut ~ DicomFrame
        .scheduler ~ Clock.signal

    FrameCV : ImageBufferToOpenCV
        .buffer ~ DicomFrame

    ImagePlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    DicomPreview : TextureRendering
        .inputImage ~ DicomFrame
        .corners ~ ImagePlane.corners
        .auto_normalize_scalar = true

    VideoExport : OpenCVVideoFileExport
        .in ~ FrameCV.image
        .filename = build/dico2vid.mp4
        .fps = 1
        .save = true
        .scheduler ~ Clock.signal
