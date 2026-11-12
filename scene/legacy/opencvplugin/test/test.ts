// Native migration of the historical OpenCV DICOM-sequence and STL scene.
// The source test.scn remains unchanged. Its actual model is the red dragon
// loaded from data/untitled.stl (2710 binary STL triangles).
// Historical image sequence: IM-0003-0001.dcm to IM-0003-0040.dcm,
// originally OpenCVImageSequenceDicom(seqImage="1 40"), followed by an
// OpenCVImageViewer and OpenCVScheduler. None of the 40 DICOM slices are
// distributed with this experiment, so no pixels or acquisition sequence
// may be synthesized. VTKImageDicomLoader preserves the native loading
// path once genuine DICOM slices are supplied. Interactive DICOM browsing
// and original OpenGL/SOFA rendering are not yet migrated. This is WARN,
// not a claim of visually equivalent or numerically complete reproduction.

@plugins:
    assist_vtkdicom, assist_image

@assist:
    MeshPoints : vector<assist::core::Vec<3,double>,std::allocator<assist::core::Vec<3,double>>>
    DicomVolume : assist::image::BufferImageData

    STL : VTKPolyLoader
        .filename = dev/image/assist_cimg/scenes/legacy/opencvplugin/test/data/untitled.stl
        .points ~ MeshPoints.value

    Dicom : VTKImageDicomLoader
        .filename = dev/image/assist_cimg/scenes/legacy/opencvplugin/test/data
        .image ~ DicomVolume.value

    ExperimentStatus : VTKLegacyDicomMeshStatus
        .meshFile = dev/image/assist_cimg/scenes/legacy/opencvplugin/test/data/untitled.stl
        .dicomDirectory = dev/image/assist_cimg/scenes/legacy/opencvplugin/test/data
        .seriesPrefix = IM-0003-00
        .firstSlice = 1
        .lastSlice = 40
        .meshPoints ~ MeshPoints.value
        .dicomImage ~ DicomVolume.value
