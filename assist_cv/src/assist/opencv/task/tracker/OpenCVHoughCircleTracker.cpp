#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVHoughCircleTracker.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVHoughCircleTrackerClass= core::ObjectFactory::RegisterObject()
.add<OpenCVHoughCircleTracker>("OpenCVHoughCircleTracker: detects circular markers in an input image using "
                                    "the Hough Circle Transform. Outputs the detected circle centers and a "
                                    "visualization image with drawn circles. Parameters allow tuning the "
                                    "Canny thresholds, min/max radius, and minimum distance between centers.");

}
