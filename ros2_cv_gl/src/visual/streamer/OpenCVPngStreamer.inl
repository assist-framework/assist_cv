#pragma once

#include "OpenCVPngStreamer.h"
#include <string>
#include <stdio.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {

/*!
* \fn void decodeImage(cv::Mat & img)
* \brief decodes an image and stores it in img cv::Mat
* \param[out] img : contains decoded image
*/
void OpenCVPngStreamer::decodeImage(cv::Mat & img) {
	img = cv::imread(d_file.getValue());
//    d_image.getValue().setImage(image,cv::COLOR_RGB2RGBA);
}

}

}

}
