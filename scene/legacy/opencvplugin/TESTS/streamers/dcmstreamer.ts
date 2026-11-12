// Native migration of the historical VTKDicom/OpenCVCImgStreamer demo.
// Preserve T005 validation-DICOM ingestion, CGAL image meshing parameters,
// tetrahedral topology and volume visualization. Original private medical
// files must be present for meaningful reconstruction; no fabricated DICOM.

@plugins:
    assist_gdcm, assist_image, assist_cgal, assist_topology
@assist:
    ValidationVolume : BufferImageData
    ValidationTransform : ImageTransform
    ValidationDICOM : GdcmDicomStreamer
        .filename = ../../../../../../../simulation/assist_pelvicregistration/scenes/T005/data/validation_dcm
        .load_volume = 1
        .imageOut ~ ValidationVolume
        .transform ~ ValidationTransform

    MeshGenerator : MeshGenerationFromImage
        .image ~ ValidationVolume
        .transform ~ ValidationTransform
        .facetAngle = 25
        .facetSize = 3.5
        .facetApproximation = 2
        .cellRatio = 2
        .cellSize = 15
        .ordering = 1
        .odt = 0
        .perturb = 0
        .lloyd = 1
        .lloyd_max_it = 200
        .label = 1
        .labelCellSize = 150
        .labelCellData = 15

    GeneratedTetrahedra : TetrahedronTopology
        .positions ~ MeshGenerator.outputPoints
        .tetrahedra ~ MeshGenerator.outputTetras

    ValidationVolumeDisplay : VolumeRendering
        .volume ~ ValidationVolume
        .transform ~ ValidationTransform
        .show_volume = 1
        .show_axial = 1
        .axial_position = 0.5
