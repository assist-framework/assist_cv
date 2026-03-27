#include <assist/opencv/task/filter/OpenCVLinearTransform.h>

namespace assist::opencv::filter {

int OpenCVLinearTransformClass = core::ObjectFactory::RegisterObject()
.add<OpenCVLinearTransform>(R"(* The `OpenCVLinearTransform` component applies a linear intensity transformation to an image.
     Each pixel is adjusted using the formula `out(i,j) = contrast * in(i,j) + brightness`,
     where `contrast` and `brightness` are controlled via the corresponding TrackBar parameters.
     This allows dynamic adjustment of image contrast and brightness for visualization or preprocessing purposes.)"
);

}
