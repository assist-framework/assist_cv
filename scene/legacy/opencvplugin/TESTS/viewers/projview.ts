// Display a real DICOM sequence using native Assist image components.
// Migrated from OpenCVPlugin's DICOM streamer and projective viewer.
// The historical IM-0003 series is available in assist_assets; do not
// substitute an unrelated validation study for this scene.
// TODO: Restore the historical perspective camera, projection scaling, and
// screen-space overlay with native projection components; the current preview
// displays the selected DICOM slice on a planar image surface.

@plugins:
    assist_gdcm, assist_image
@assist:
    DicomFrame : BufferImageData

    DicomStream : GdcmDicomStreamer
        .filename = Assets/OpenCV/legacy/opencvplugin/test/data/dicom
        .selected_slices = 4 16
        .imageOut ~ DicomFrame

    ImagePlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    DicomPreview : TextureRendering
        .inputImage ~ DicomFrame
        .corners ~ ImagePlane.corners
        .auto_normalize_scalar = true
