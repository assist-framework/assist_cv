#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <ros2/flow/type/Mat.h>

namespace ros2::opencvplugin::streamer {

#ifdef NOT_COMPILING
/*!
* \class OpenCVCImgStreamer
* \brief For Dicom files streaming
*/
class OpenCVCImgStreamer : public BaseOpenCVStreamer {
public:
	
    typedef ImageLPTransform<SReal> TransformType;
//    typedef std::vector<Mat3x3d > TransformType;
    typedef Mat3x3d ImagePosition;
    typedef std::vector<Mat3x3d> ImagePositions ;

    Data<TrackBar> d_imageId;
    Data<Vec2i> d_seqImage;
    Data<ImagePosition> d_corners;

    Data<ImageUC> d_cimg ;
    Data<TransformType> d_transform ;

    DataCallback c_imageParams;
    DataCallback c_imageUpdate;

    OpenCVCImgStreamer();

    void grabImage();

	void decodeImage(cv::Mat & img);

    void init();

};
#endif

}
