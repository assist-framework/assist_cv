#include <assist/opencv/task/filter/OpenCVPointMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVPointMaskFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVPointMaskFilter>(R"(* The `OpenCVPointMaskFilter` class is an OpenCV-based image filter that applies a mask around a
   * set of 2D points. The filter allows customization of the mask radius (`p_dist`), fade factors
   * (`p_decrease` and `p_increase`), and colors for pixels inside (`p_colorInside`) and outside
   * (`p_colorOutside`) the mask. The main `apply` method copies the source image to the destination,
   * then iterates over the defined mask points and colors pixels within a circular region around
   * each point. Pixels outside the mask are left unchanged or could be modified via `p_colorOutside`.
   * This class integrates easily with the Assist OpenCV filter framework and provides real-time
   * adjustable parameters via trackbars.)"
);

}
