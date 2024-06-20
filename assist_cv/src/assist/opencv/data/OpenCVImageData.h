#pragma once
#include <assist/image/data/ImageData.h>
#include <assist/opencv/data/BaseOpenCVData.h>

namespace assist::opencv
{

class OpenCVImageData : public image::BaseImageData {
public:



    OpenCVImageData() {m_data_cv = cv::Mat();}

    OpenCVImageData(const OpenCVImageData& d) {
		m_data_cv = d.m_data_cv;
	}

    OpenCVImageData(const BaseImageData & d) {
        copyFrom(d.width(),
                 d.height(),
                 d.channels(),
                 d.depth(),
                 d.data());
    }

    OpenCVImageData(unsigned width,unsigned height,unsigned channel,unsigned depth,const unsigned char *  data)
	{
		copyFrom(width,height,channel,depth,data);
    }

    void copyFrom(const BaseImageData & d) {
        copyFrom(d.width(),
                 d.height(),
                 d.channels(),
                 d.depth(),
                 d.data());
    }

    OpenCVImageData(const image::BufferImageData & in)
    {
		copyFrom(in.width(),in.height(),in.channels(),in.depth(),in.data());
	}

    inline void copyFrom(unsigned width,unsigned height,unsigned channel,unsigned depth,const unsigned char *  data ) {
		if (channel==1)
			m_data_cv = cv::Mat(height*depth,width,CV_8UC1);
		else if (channel==2)
			m_data_cv = cv::Mat(height*depth,width,CV_8UC2);
		else if (channel==3)
			m_data_cv = cv::Mat(height*depth,width,CV_8UC3);
		else if (channel==4)
			m_data_cv = cv::Mat(height*depth,width,CV_8UC4);

//        std::cout<<"height : "<<height;
//        std::cout<<" width : "  <<width ;
//        std::cout<<" channel : "<<channel;
//        std::cout<<" depth : "  <<depth <<std::endl;

//        m_data_cv.resize(width*height*channel*depth);
//        std::cout<<"TOTO" <<std::endl;

		memcpy(m_data_cv.data,
			   data,
			   width*height*channel*depth*sizeof(unsigned char));
	}

    virtual unsigned width() const override { return m_data_cv.cols; }

    virtual unsigned height() const override { return m_data_cv.rows; }

    virtual unsigned channels() const override { return m_data_cv.channels(); }

	virtual unsigned depth() const override { return 1; }

    unsigned char * data() override { return m_data_cv.data; }

    const unsigned char * data() const override { return m_data_cv.data; }

	const cv::Mat & asCVMat() const {return m_data_cv;}

	cv::Mat & asCVMat() {return m_data_cv;}

    inline OpenCVImageData& operator = (const OpenCVImageData& in)
    {
		copyFrom(in.width(),in.height(),in.channels(),in.depth(),in.data());
        return *this;
    }


    inline std::istream& operator >> ( std::istream& in)
    {
        return in;
    }

    inline std::ostream& operator << (std::ostream& out)
    {
        return out;
    }

private:
    cv::Mat m_data_cv;
};

}
