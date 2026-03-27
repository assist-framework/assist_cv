#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVComputeTransformMatrix.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVOpenCVComputeTransformMatrix= core::ObjectFactory::RegisterObject()
.add<OpenCVComputeTransformMatrix>(R"(* The `OpenCVComputeTransformMatrix` node computes a 3D affine transformation
    * matrix between two sets of 3D points (minimum of 4 points). It takes as input
    * the previous and current 3D marker positions, calculates the transformation,
    * and outputs it in a ProjectionMatrixData structure for downstream use in
    * visualization or further processing.)"
);

}
