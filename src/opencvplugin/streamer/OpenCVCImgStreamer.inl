#pragma once

#include <opencvplugin/streamer/OpenCVCImgStreamer.h>
#include <string>
#include <stdio.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {
#ifdef NOT_COMPILING
/*!
* \fn OpenCVCImgStreamer ()
* \brief default constructor
*/
OpenCVCImgStreamer::OpenCVCImgStreamer()
: d_imageId(initData(&d_imageId, TrackBar(0,0,0,1), "imageId","image id"))
, d_seqImage(initData(&d_seqImage,type::Vec2i(0,1), "seqImage", "image sequence"))
, d_corners(initData(&d_corners, "corners", "Image corners readable by the viewer"))
, d_cimg(initData(&d_cimg, "cimg", "Input CImage"))
, d_transform(initData(&d_transform, "transform", "Input Transform"))
{
    d_cimg.setGroup("Input");
    d_transform.setGroup("Input");

    c_imageParams.addInputs({&d_cimg,&d_seqImage});
    c_imageParams.addCallback(std::bind(&OpenCVCImgStreamer::init,this));

    c_imageUpdate.addInput(&d_imageId);
    c_imageUpdate.addCallback(std::bind(&OpenCVCImgStreamer::update,this));
}


void OpenCVCImgStreamer::init() {
    TrackBar & tb = *d_imageId.beginEdit();

    double val = tb;

    int min = std::max(0,d_seqImage.getValue()[0]);
    int max = ((unsigned) d_seqImage.getValue()[1] <= 1) ?
                    d_cimg.getValue().getCImgList().size() :
                    std::min(
                        d_cimg.getValue().getCImgList().size(),
                        (unsigned) d_seqImage.getValue()[1]
                    );
    tb.setInterval(min,max,1);
    tb.setVal(val);

    d_imageId.endEdit();
}

/*!
* \fn void grabImage ()
* \brief increments the image id to grab which activates 'setImagePath' callback
*/
void OpenCVCImgStreamer::grabImage() {
    if (d_imageId.beginEdit()->inc())
        d_imageId.endEdit();
}

void OpenCVCImgStreamer::decodeImage(cv::Mat & cvimage) {
    unsigned index = d_imageId.getValue();//SHOULD BE THE TRACKBAR

    if (index >= d_cimg.getValue().getCImgList().size()) {
        msg_error() << "(CImg2OpenCV) index value out of range : " << index;
        return ;
    }

    //std::cout << "size == " << d_cimg.getValue().getCImgList().size() << std::endl ;
    const cimg_library::CImgList<uchar> & cimglist = d_cimg.getValue().getCImgList() ;
    const cimg_library::CImg<uchar> & img = cimglist.data()[index];
    //std::cout << "nchanels == " << img.spectrum() << std::endl ;

    if(img.spectrum()==4) {
        cvimage = cv::Mat::zeros(img.height(),img.width(), CV_8UC4);
        unsigned char* rgb = (unsigned char*)cvimage.data;
        const unsigned char
            *ptr_r = img.data(0,0,0,2),
            *ptr_g = img.data(0,0,0,1),
            *ptr_b = img.data(0,0,0,0),
            *ptr_a = img.data(0,0,0,3);
        for ( int siz = 0 ; siz < img.width()*img.height(); siz++) {
            *(rgb++) = *(ptr_r++) ;
            *(rgb++) = *(ptr_g++);
            *(rgb++) = *(ptr_b++);
            *(rgb++) = *(ptr_a++) ;
        }
    } else if(img.spectrum()==3) {
        cvimage = cv::Mat::zeros(img.height(),img.width(), CV_8UC3);
        unsigned char* rgb = (unsigned char*)cvimage.data;
        const unsigned char
            *ptr_r = img.data(0,0,0,2),
            *ptr_g = img.data(0,0,0,1),
            *ptr_b = img.data(0,0,0,0);
        for ( int siz = 0 ; siz < img.width()*img.height(); siz++) {
            *(rgb++) = *(ptr_r++) ;
            *(rgb++) = *(ptr_g++);
            *(rgb++) = *(ptr_b++);
        }
    } else if(img.spectrum()==2) {
        cvimage = cv::Mat::zeros(img.height(),img.width(), CV_8UC2);
        unsigned char* rgb = (unsigned char*)cvimage.data;
        const unsigned char
            *ptr_g = img.data(0,0,0,1),
            *ptr_b = img.data(0,0,0,0);
        for ( int siz = 0 ; siz < img.width()*img.height(); siz++) {
            *(rgb++) = *(ptr_g++);
            *(rgb++) = *(ptr_b++);
        }
    } else if (img.spectrum() == 1) {
        cvimage = cv::Mat::zeros(img.height(),img.width(), CV_8UC1);
        unsigned char* rgb = (unsigned char*)cvimage.data;
        const unsigned char *ptr = img.data(0,0,0,0) ;
        for ( int siz = 0 ; siz < img.width()*img.height(); siz++) {
            *(rgb++) = *(ptr++) ;
        }
    } else {
        // unsupported number of channels
        std::cerr << "(CImg2OpenCV) unsupported nchanels == " << img.spectrum() << std::endl ;
    }

    // fetch transform
    const auto & transform = d_transform.getValue() ;
    auto rot = transform.getRotation()  * (SReal)M_PI/180.0  ;
    // there should be a beter way to do this
    double normX = transform.getOffsetT(),
           normY = transform.getScaleT() ;

    type::Vector3
        X (1, 0, 0),
        Y (0, 1, 0) ;

    // reconstruct rotation vectors
    type::Quat<SReal> q = type::Quat<SReal>::fromEuler(rot[0], rot[1], rot[2]) ;
    type::Vector3
        rx = q.rotate(X) * normX ,
        ry = q.rotate(Y) * normY ;
    type::Vector3 rz = rx.cross(ry);
    auto pos = transform.getTranslation() + (rz*transform.getScale()[2]*d_imageId.getValue()*18e-6) ;

    type::Mat3x3d M (pos, rx, ry) ;
    d_corners.setValue(M);

}
#endif

}

}

}
