#include <assist/opencv/task/filter/OpenCVThresholdFilter.h>

namespace assist::opencv::filter {

int OpenCVThresholdFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVThresholdFilter>(R"(* The `OpenCVThresholdFilter` class is an OpenCV-based image filter that applies a threshold
   * operation to convert a grayscale image into a binary image. Users can set the threshold
   * value (`p_threshold_value`) and the thresholding type (`p_threshold_type`) via parameters.
   * Supported threshold types include binary, binary inverted, truncation, tozero, and tozero
   * inverted (OpenCV types). The `apply` method first converts the input image to grayscale
   * (if needed) and then applies the selected threshold, producing a binary output where pixel
   * values are either zero or the maximum value (255), depending on the threshold logic. This
   * filter is compatible with Assist's OpenCV filter framework and supports dynamic parameter
   * updates.)");

}
