// Native port of OpenCVVolumeFromSequence.scn: historical GDCM DICOM input
// is now a typed Assist image volume, with the recorded dataset path retained.
// The original .scn remains the source of truth for the deprecated XRayViewer.
// A physical X-ray attenuation projection is NOT equivalent to volume display;
// that viewer still needs a dedicated native volume-raycasting implementation.
// Do not mark this scene fully validated from this source migration alone.

@plugins:
    assist_gdcm, assist_image
@assist:
    DicomVolume : BufferImageData
    DicomTransform : ImageTransform

    DicomSource : GdcmDicomStreamer
        .filename = /home/omar/Data/dicom/data
        .load_volume = 1
        .imageOut ~ DicomVolume
        .transform ~ DicomTransform

    // Native volume visualisation of the actual DICOM voxels (not an X-ray).
    // Preserve the real input dependency; never substitute arbitrary medical data.
    VolumePreview : VolumeRendering
        .volume ~ DicomVolume
        .transform ~ DicomTransform
        .show_volume = 1
        .show_axial = 1
        .axial_position = 0.5
