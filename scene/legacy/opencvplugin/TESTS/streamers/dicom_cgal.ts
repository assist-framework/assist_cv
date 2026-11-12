// Native migration of the historical ex-vivo DICOM/CGAL demonstration.
// Original /home/omar ex-vivo DICOM and segmented ROI are not distributed.
// The independent DICOM series and closed demonstration anatomical surface
// below are explicitly labelled substitutes; they are NOT the original study.
// Preserve DICOM ingestion, tetrahedral CGAL generation, topology, VTK export
// and image preview without historical SOFA/OpenCV/VTKDicom plugins.

@plugins:
    assist_loader, assist_gdcm, assist_image, assist_cv, assist_cgal, assist_topology
@assist:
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

    // Labelled demonstration surface: the original segmented ROI is missing.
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
        .filename = build/dicom_cgal_liver_test35
        .format = vtk
        .position ~ MeshGenerator.outputPoints
        .tetras ~ MeshGenerator.outputTetras
