// Native migration of the historical OpenCV DICOM-sequence and STL scene.
// The source test.scn remains unchanged. Its actual model is the red dragon
// loaded from data/untitled.stl (2710 binary STL triangles).
// Historical image sequence: IM-0003-0001.dcm to IM-0003-0040.dcm,
// originally OpenCVImageSequenceDicom(seqImage="1 40"), followed by an
// OpenCVImageViewer and OpenCVScheduler. All 40 authentic DICOM slices
// were recovered byte-for-byte from sofa/opencvplugin/scenes/test/data.
// The separate dicom directory prevents VTK from parsing the STL as DICOM.
// No pixel values or acquisition measurements were synthesized.
// VTKImageDicomLoader preserves the native DICOM loading path.
// Interactive DICOM browsing
// and original OpenGL/SOFA rendering are not yet migrated. A successful
// load-only test does not establish visual or numerical equivalence.

@plugins:
    assist_vtkdicom, assist_image

@assist:
    MeshPoints : vector<assist::core::Vec<3,double>,std::allocator<assist::core::Vec<3,double>>>
    DicomVolume : assist::image::BufferImageData

    STL : VTKPolyLoader
        .filename = dev/lib/assist_assets/assets/OpenCV/legacy/opencvplugin/test/data/untitled.stl
        .points ~ MeshPoints.value

    Dicom : VTKImageDicomLoader
        .filename = dev/lib/assist_assets/assets/OpenCV/legacy/opencvplugin/test/data/dicom
        .image ~ DicomVolume.value

    ExperimentStatus : VTKLegacyDicomMeshStatus
        .meshFile = dev/lib/assist_assets/assets/OpenCV/legacy/opencvplugin/test/data/untitled.stl
        .dicomDirectory = dev/lib/assist_assets/assets/OpenCV/legacy/opencvplugin/test/data/dicom
        .seriesPrefix = IM-0003-00
        .firstSlice = 1
        .lastSlice = 40
        .meshPoints ~ MeshPoints.value
        .dicomImage ~ DicomVolume.value
