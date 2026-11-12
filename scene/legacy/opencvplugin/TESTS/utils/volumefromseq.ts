// Native TS replacement for the active GdcmDicomLoader -> CImgList2Volume
// -> MeshGenerationFromImage -> TetrahedronSetTopologyContainer XML pipeline.
// This operates on the original DICOM voxel volume with its saved transform;
// it does not fabricate medical images, mesh elements or numerical results.
// The original .scn retains the historical SOFA MechanicalObject, Sphere and
// XRayViewer. These are NOT recreated by the volume preview below; a native
// X-ray projection and a mechanical-state consumer remain to be migrated.
// The original study data must be restored before functional validation.

@plugins:
    assist_gdcm, assist_image, assist_cgal, assist_topology
@assist:
    DicomVolume : BufferImageData
    DicomTransform : ImageTransform

    DicomSource : GdcmDicomStreamer
        .filename = /home/omar/projects/plugins/pelvicregplugin/scenes/T005/data/validation_dcm
        .load_volume = 1
        .imageOut ~ DicomVolume
        .transform ~ DicomTransform

    // DicomSource already produces a 3D image volume, replacing the
    // historical GdcmDicomLoader + CImgList2Volume intermediate conversion.
    MeshGenerator : MeshGenerationFromImage
        .image ~ DicomVolume
        .transform ~ DicomTransform
        .cellSize = 15
        .facetAngle = 25
        .facetSize = 13.5
        .cellRatio = 2
        .facetApproximation = 2
        .ordering = 1
        .label = 1
        .labelCellSize = 150
        .labelCellData = 15
        .perturb = false
        .odt = false
        .lloyd = true

    GeneratedTetrahedra : TetrahedronTopology
        .positions ~ MeshGenerator.outputPoints
        .tetrahedra ~ MeshGenerator.outputTetras

    // Visual diagnostic of the generated source volume, NOT a replacement
    // for the historical attenuation-based XRayViewer.
    VolumePreview : VolumeRendering
        .volume ~ DicomVolume
        .transform ~ DicomTransform
        .show_volume = 1
        .show_axial = 1
        .axial_position = 0.5
