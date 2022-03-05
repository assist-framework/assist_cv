#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <sofa/type/Mat.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {

#ifdef NOT_COMPILING
/*!
* \class OpenCVCImgStreamer
* \brief For Dicom files streaming
*/
class OpenCVCImgStreamer : public BaseOpenCVStreamer {
public:
	
    SOFA_CLASS (OpenCVCImgStreamer, BaseOpenCVStreamer) ;

    typedef sofa::defaulttype::ImageLPTransform<SReal> TransformType;
//    typedef sofa::type::vector<type::Mat3x3d > TransformType;
	typedef type::Mat3x3d ImagePosition;
    typedef sofa::type::vector<type::Mat3x3d> ImagePositions ;

    Data<TrackBar> d_imageId;
    Data<type::Vec2i> d_seqImage;
    Data<ImagePosition> d_corners;

    Data<defaulttype::ImageUC> d_cimg ;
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

}

}
