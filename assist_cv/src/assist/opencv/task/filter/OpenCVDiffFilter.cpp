#include <assist/opencv/task/filter/OpenCVDiffFilter.h>

namespace assist::opencv::filter {

int OpenCVDiffFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVDiffFilter>(R"(* The `OpenCVDiffFilter` component computes the per-pixel absolute difference between
     two images. It takes a primary input image and a secondary input image (`d_diff`),
     converts them to RGB if necessary, and produces an output image highlighting the
     differences. This filter is useful for motion detection, change detection, or any
     application that requires visualizing differences between two frames.)"
);

}
