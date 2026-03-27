#include <assist/opencv/task/filter/OpenCVDilateMask.h>

namespace assist::opencv::filter {

int OpenCVDilateMaskClass = core::ObjectFactory::RegisterObject()
.add<OpenCVDilateMask>(R"(* The `OpenCVDilateMask` component performs morphological dilation on a binarized
     input mask. It expands the white regions of the mask according to a user-defined
     elliptical kernel size, effectively enlarging features and filling small gaps
     in the mask. This is commonly used in image preprocessing to strengthen detected
     regions.)"
);

}
