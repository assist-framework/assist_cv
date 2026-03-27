#include <assist/opencv/task/filter/OpenCVFilter2D.h>

namespace assist::opencv::filter {

int OpenCVFilter2DClass = core::ObjectFactory::RegisterObject()
.add<OpenCVFilter2D>(R"(* The `OpenCVFilter2D` component performs signal enhancement on an input image using a custom
     * 2D convolution kernel. The kernel size is configurable, and the filter is applied via OpenCV's
     * `filter2D` function. This component emphasizes central pixels while suppressing surrounding ones,
     * effectively enhancing image features.)"
);

}
