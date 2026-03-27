#include "OpenCV2D3DCalibrator.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::calibration {

int OpenCV2D3DCalibratorClass = core::ObjectFactory::RegisterObject()
.add<OpenCV2D3DCalibrator>(R"(* The `OpenCV2D3DCalibrator` component computes the extrinsic camera matrix (pose)
     * from a set of 3D points and their corresponding 2D image points using OpenCV's
     * solvePnP algorithm. It requires the camera intrinsic matrix and outputs the
     * extrinsic matrix representing the camera's position and orientation in the scene.)"
);

}
