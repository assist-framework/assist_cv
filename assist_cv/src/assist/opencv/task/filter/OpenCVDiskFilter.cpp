#include <assist/opencv/task/filter/OpenCVDiskFilter.h>

namespace assist::opencv::filter {

int OpenCVDiskFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVDiskFilter>(R"(* The `OpenCVDiskFilter` class is an OpenCV-based image filter that masks an image outside
   * specified circular regions (disks). Users define the disk centers (`p_diskCenters`) and a
   * radius (`p_diskRadius`) which is applied to all disks if a single value is provided. During
   * the `apply` method, each pixel is checked against all disks using the `inDisk` function, and
   * pixels outside all disks are set to zero (black). This allows selective filtering of image
   * areas while preserving the content inside defined disks. The filter integrates with Assist's
   * OpenCV filter framework and supports dynamic updates through parameter modifications.)"
);

}
