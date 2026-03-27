#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/utils/OpenCVCropImage.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::utils  {

int OpenCVCropImageClass= core::ObjectFactory::RegisterObject()
.add<OpenCVCropImage>(R"(* The `OpenCVCropImage` component crops a given input image between two user-defined
     * points. It outputs the resulting image while ensuring the crop region stays within
     * the original image bounds. This node dynamically updates the output whenever the
     * input image or cropping points change.)"
);
}
