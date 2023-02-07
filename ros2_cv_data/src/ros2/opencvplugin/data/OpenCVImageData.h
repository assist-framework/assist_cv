#pragma once
#include <ros2/image/ImageData.h>
#include <ros2/opencvplugin/data/BaseOpenCVData.h>

namespace ros2::opencvplugin
{

class OpenCVImageData : public image::BaseImageData {
public:



    OpenCVImageData() {}

    OpenCVImageData(const OpenCVImageData& d)
	{
		m_data_cv = d.m_data_cv;
	}

    OpenCVImageData(unsigned width,unsigned height,unsigned channel,unsigned depth,const unsigned char *  data)
	{
		copyFrom(width,height,channel,depth,data);
    }

    OpenCVImageData(const image::BufferImageData & in)
    {
		copyFrom(in.width(),in.height(),in.channels(),in.depth(),in.data());
	}

	virtual inline void copyFrom(unsigned width,unsigned height,unsigned channel,unsigned depth,const unsigned char *  data ) override
	{
		if (channel==1)
			m_data_cv = cv::Mat(height,width,CV_8UC1);
		else if (channel==2)
			m_data_cv = cv::Mat(height,width,CV_8UC2);
		else if (channel==3)
			m_data_cv = cv::Mat(height,width,CV_8UC3);
		else if (channel==4)
			m_data_cv = cv::Mat(height,width,CV_8UC4);

		memcpy(m_data_cv.data,
			   data,
			   width*height*channel*sizeof(unsigned char));
	}

    unsigned width() const override { return m_data_cv.cols; }

    unsigned height() const override { return m_data_cv.rows; }

    unsigned channels() const override { return m_data_cv.channels(); }

    unsigned depth() const override { return 1; }

    const unsigned char * data() const override { return m_data_cv.data; }

    const unsigned char * data(unsigned i) const { return BaseImageData::data(i); }

	const cv::Mat & asCVMat() const {return m_data_cv;}

	cv::Mat & asCVMat() {return m_data_cv;}

    inline OpenCVImageData& operator = (const OpenCVImageData& in)
    {
        m_data_cv = in.m_data_cv;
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
