#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVComputeTransformMatrix2D2D.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVOpenCVComputeTransformMatrix2D2D= core::ObjectFactory::RegisterObject()
.add<OpenCVComputeTransformMatrix2D2D>(R"(* The `OpenCVComputeTransformMatrix2D2D` component computes a 2D affine transformation matrix
     that maps points from one 2D coordinate system (A) to another (B).
     It takes two sets of corresponding 2D points as input, calculates the affine transformation
     using a pseudo-inverse approach, and outputs the transform in multiple formats:
     as a flat vector, as a classic 3x4 matrix, and applies it to the input points to produce
     transformed points. This allows downstream tasks to directly use the computed transform for
     image or marker registration.)"
);

}
