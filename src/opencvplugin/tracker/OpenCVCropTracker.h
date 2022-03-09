#pragma once

#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>
#include <sofa/type/RGBAColor.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

/*!
* \class OpenCVCropTracker
* \brief tracks points in a bounding box
*/
class OpenCVCropTracker : public BaseOpenCVTracker  {
public:
	
	SOFA_CLASS (OpenCVCropTracker, BaseOpenCVTracker) ;
	
    Data<type::Vector2> f_XY;
    Data<type::Vector2> f_LR;
	
    Data<std::vector<type::Vector2> > d_in;
	Data<ImageData> d_image ;
	DataCallback c_inImg;
	
	/*!
	* \fn OpenCVCropTracker()
	* \brief component's constructor
	*/
	OpenCVCropTracker()
    : f_XY( initData(&f_XY ,type::Vector2(0,100), "XY", "this"))
    , f_LR( initData(&f_LR ,type::Vector2(0,100), "f_LR", "this"))
    , d_in(initData(&d_in ,"input", "this"))
    , d_image (initData(&d_image, "image", "this")) {
        c_inImg.addInputs({&d_in,&d_image,&f_LR,&f_XY});
        c_inImg.addCallback(std::bind(&OpenCVCropTracker::update,this));
	}
	
	/*!
	 * \fn void update()
	 * \brief executes the tracker whenever a component's parameter is changed
	 */
	void update () {
		
		const cv::Mat & imageFrom = d_image.getValue().getImage() ;
        const std::vector<type::Vector2> & in = d_in.getValue() ;
        std::vector<type::Vector2> & out = *d_out.beginEdit();
		
		track (imageFrom, in, out) ;
		
		d_out.endEdit();
	}

    void track(const cv::Mat & imageFrom,const std::vector<type::Vector2> & in, std::vector<type::Vector2> & out) {
		sofa::type::RGBAColor bbox;

		bbox[0] = f_XY.getValue()[0] * imageFrom.rows / 100.0;
		bbox[1] = f_XY.getValue()[1] * imageFrom.rows / 100.0;
		bbox[2] = f_LR.getValue()[0] * imageFrom.cols / 100.0;
		bbox[3] = f_LR.getValue()[1] * imageFrom.cols / 100.0;

		out.clear();
		for (unsigned i=0;i<in.size();i++) {
			if (in[i][0]>=bbox[0] && in[i][0]<=bbox[1] &&
				in[i][1]>=bbox[0] && in[i][1]>=bbox[1]) 
				out.push_back(in[i]);
		}
	}
};

}

}

}
