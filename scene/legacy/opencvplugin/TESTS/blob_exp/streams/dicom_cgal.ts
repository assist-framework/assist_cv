Generate and export a tetrahedral volume from medical segmentation data.
Load a DICOM image series, read the segmented anatomical surface, generate a
CGAL tetrahedral mesh and export VTK geometry using native ASSIST components.

@plugins:
    assist_loader, assist_gdcm, assist_image, assist_cv, assist_cgal, assist_topology
@assist:
    // The original /home/omar experimental DICOM and segmented OBJ files
    // are not distributed. These independent demonstration datasets live in
    // assist_assets; restore the originals before scientific comparison.
    DicomFrame : BufferImageData
    DicomTransform : ImageTransform
    DicomSource : GdcmDicomStreamer
        .filename = Projects/assist_sperry/Demos/Full-Simu/Shared-Control_FIX_IIWA/CASA2025/data/InVivoModels/DICOMS/pose_2
        .imageOut ~ DicomFrame
        .transform ~ DicomTransform

    DicomCV : ImageBufferToOpenCV
        .buffer ~ DicomFrame

    DicomPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    DicomPreview : TextureRendering
        .inputImage ~ DicomFrame
        .corners ~ DicomPlane.corners
        .auto_normalize_scalar = true

    // The original segmented ROI is unavailable and the archived PositionD
    // substitute has non-manifold edges. This explicitly labelled demo uses
    // a closed anatomical surface already distributed in assist_assets.
    // The original study must be restored before scientific comparison.
    SegmentedSurface : StlMeshLoader
        .filename = Assets/Mesh/parenchyma_19_manifold.stl

    MeshGenerator : MeshGenerationFromPolyhedron
        .inputPoints ~ SegmentedSurface.positions
        .inputTriangles ~ SegmentedSurface.triangles
        .facetAngle = 25
        .facetSize = 10
        .facetApproximation = 2
        .cellRatio = 2
        .cellSize = 10
        .ordering = 1
        .odt = false
        .perturb = false
        .lloyd = true
        .odt_max_it = 200

    GeneratedTetrahedra : TetrahedronTopology
        .positions ~ MeshGenerator.outputPoints
        .tetrahedra ~ MeshGenerator.outputTetras

    VTKExport : MeshExporter
        .filename = build/dicom_cgal_liver
        .format = vtk
        .position ~ MeshGenerator.outputPoints
        .tetras ~ MeshGenerator.outputTetras
