#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/opencv/data/BaseOpenCVData.h>
#include <opencv2/core.hpp>
#include <iostream>

namespace assist::opencv {

class OpenCVImageData : public image::BaseImageData {
public:
    static const char* getDescription() {
        return "OpenCV-backed image data storing image pixels and channel format for use in Assist graph components.";
    }

    OpenCVImageData()
    : m_volumeDepth(1)
    {}

    OpenCVImageData(const OpenCVImageData& other)
        : m_data_cv(other.m_data_cv)
        , m_volumeDepth(other.m_volumeDepth)
    {}

    OpenCVImageData(const BaseImageData& other) {
        copyFrom(other);
    }

    OpenCVImageData(unsigned width,
                    unsigned height,
                    unsigned channels,
                    unsigned depth,
                    unsigned volumeDepth,
                    const unsigned char* data)
    {
        copyFrom(width, height, channels, depth, volumeDepth, data);
    }

    OpenCVImageData(const image::BufferImageData& in)
    {
        copyFrom(in);
    }

    virtual ~OpenCVImageData() {}

    void copyFrom(const BaseImageData& other) {
        copyFrom(other.width(),
                 other.height(),
                 other.channels(),
                 other.depth(),
                 other.volumeDepth(),
                 other.data());
    }

    void copyFrom(unsigned width,
                  unsigned height,
                  unsigned channels,
                  unsigned depth,
                  unsigned volumeDepth,
                  const unsigned char* data)
    {
        // A missing image (for example a failed historical file/camera source)
        // must not be passed to memcpy or to CV_MAKETYPE with zero channels.
        if (!data || !width || !height || !channels) {
            m_data_cv.release();
            m_volumeDepth = 1;
            return;
        }
        if (volumeDepth > 1) {
            std::cerr << "[OpenCVImageData] Warning: volumeDepth > 1 not supported. Only first slice will be copied.\n";
        }

        m_volumeDepth = 1;

        int cvDepthType;
        switch (depth) {
        case 1: cvDepthType = CV_8U; break;
        case 2: cvDepthType = CV_16U; break;
        case 4: cvDepthType = CV_32F; break;
        default:
            std::cerr << "[OpenCVImageData] Unsupported pixel depth (bytes per channel): " << depth << "\n";
            m_data_cv.release();
            return;
        }

        int cvType = CV_MAKETYPE(cvDepthType, channels);
        m_data_cv = cv::Mat(height, width, cvType);

        size_t bytesPerSlice = width * height * channels * depth;
        std::memcpy(m_data_cv.data, data, bytesPerSlice);
    }

    // --- Implémentations de BaseImageData ---

    unsigned width() const override {
        return m_data_cv.cols;
    }

    unsigned height() const override {
        return m_data_cv.rows;
    }

    unsigned channels() const override {
        return m_data_cv.channels();
    }

    unsigned depth() const override {
        return CV_ELEM_SIZE1(m_data_cv.type());
    }

    unsigned volumeDepth() const override {
        return m_volumeDepth;
    }

    unsigned char* data() override {
        return m_data_cv.data;
    }

    const unsigned char* data() const override {
        return m_data_cv.data;
    }

    // --- Spécifique à OpenCV ---

    const cv::Mat& asCVMat() const {
        return m_data_cv;
    }

    cv::Mat& asCVMat() {
        return m_data_cv;
    }

    // --- Affectation ---

    OpenCVImageData& operator=(const OpenCVImageData& in) {
        m_data_cv = in.m_data_cv;
        m_volumeDepth = in.m_volumeDepth;
        return *this;
    }

private:
    cv::Mat m_data_cv;
    unsigned m_volumeDepth = 1;
};

} // namespace assist::opencv
