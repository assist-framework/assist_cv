// Generate a tetrahedral liver volume from a closed anatomical surface mesh.
// Demonstrate CGAL tetrahedral meshing and validate surface-to-volume conversion.

@plugins:
    assist_loader, assist_cgal
@assist:
    Surface : StlMeshLoader
        .filename = Assets/Mesh/parenchyma_19_manifold.stl

    Volume : MeshGenerationFromPolyhedron
        .inputPoints ~ Surface.positions
        .inputTriangles ~ Surface.triangles
        .facetAngle = 20
        .facetSize = 25
        .facetApproximation = 5
        .cellRatio = 2
        .cellSize = 45
        .odt = false
        .perturb = false
