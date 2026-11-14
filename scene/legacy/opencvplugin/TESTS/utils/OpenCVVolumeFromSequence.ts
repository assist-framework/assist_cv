// Native port of OpenCVVolumeFromSequence.scn: historical GDCM DICOM input
// is represented by a typed Assist image volume.
// The original /home/omar/Data/dicom/data study is not distributed. For
// deterministic load tests this demo uses the real T005 validation-DICOM
// dataset already used by the validated OpenCV dcmstreamer scene; this
// substitution cannot reproduce the original clinical experiment.
// The original .scn remains the source of truth for the deprecated XRayViewer.
// A physical X-ray attenuation projection is NOT equivalent to volume display;
// that viewer still needs a dedicated native volume-raycasting implementation.
// A load-only PASS must not be interpreted as scientific/numerical validation.

@plugins:
    assist_gdcm, assist_image
@assist:
    DicomVolume : BufferImageData
    DicomTransform : ImageTransform

    DicomSource : GdcmDicomStreamer
        .filename = dev/simulation/assist_pelvicregistration/scenes/T005/data/validation_dcm
        .load_volume = 1
        .imageOut ~ DicomVolume
        .transform ~ DicomTransform

    // Native display of the bundled validation DICOM voxels (not an X-ray).
    // Restore the original clinical image sequence for study equivalence.
    VolumePreview : VolumeRendering
        .volume ~ DicomVolume
        .transform ~ DicomTransform
        .show_volume = 1
        .show_axial = 1
        .axial_position = 0.5
