Generate a tetrahedral mesh from the original T005 validation DICOM segmentation.
Load the full medical-image series in patient coordinates, apply the historical
CGAL meshing settings, and display the source volume with its generated native
tetrahedral topology. No legacy SOFA or OpenCV plugin is required.

@plugins:
    assist_gdcm, assist_image, assist_cgal, assist_topology
@assist:
    ValidationVolume : BufferImageData
    ValidationTransform : ImageTransform
    ValidationDICOM : GdcmDicomStreamer
        .filename = ../../../../../../../../simulation/assist_pelvicregistration/scenes/T005/data/validation_dcm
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
