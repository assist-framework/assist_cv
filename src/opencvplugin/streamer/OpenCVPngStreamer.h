#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <sofa/core/objectmodel/DataFileName.h>
#include <sofa/helper/system/FileSystem.h>
#include <sofa/helper/system/FileRepository.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>

namespace sofa {

namespace opencvplugin {

namespace streamer {

/*!
* \class OpenCVPngStreamer
* \brief Streams PNG files. inherits from OpenCVPngStreamer, a generic class for image streaming
*/
class OpenCVPngStreamer : public BaseOpenCVStreamer {

public:

    SOFA_CLASS(OpenCVPngStreamer,BaseOpenCVStreamer);

    Data<std::string> d_filename;
    Data<TrackBar> d_imageId;
    Data<type::Vec2i> d_seqImage;
    Data<std::string> d_file;
    DataCallback c_init;
    DataCallback c_imageId;

    /*!
    * \fn OpenCVPngStreamer ()
    * \brief Class constructor
    */
    OpenCVPngStreamer()
    : d_filename(initData(&d_filename, "filename","filename"))
    , d_imageId(initData(&d_imageId,"imageId","image id"))
    , d_seqImage(initData(&d_seqImage,type::Vec2i(0,1), "seqImage", "image sequence"))
    , d_file(initData(&d_file,"file", "Current Filename ")) {
        c_init.addInputs({&d_filename,&d_seqImage});
        c_init.addCallback(std::bind(&OpenCVPngStreamer::computeImagePath,this));

        c_imageId.addInput(&d_imageId);
        c_imageId.addCallback(std::bind(&OpenCVPngStreamer::setImagePath,this));
    }

    void decodeImage(cv::Mat & img);

    /*!
    * \fn void setImagePath ()
    * \brief sets image path to d_imageId index in m_path list and decodes image
    */
    void setImagePath() {
        if (d_imageId.getValue() >= m_path.size()) return;

        d_file.setValue(m_path[d_imageId.getValue()]);
        decodeImage(*d_image.beginEdit());
        d_image.endEdit();
    }

    /*!
    * \fn void grabImage ()
    * \brief increments the image id to grab which activates 'setImagePath' callback
    */
    void grabImage() {
        if (d_imageId.beginEdit()->inc())
            d_imageId.endEdit();
    }


    /*!
    * \fn void getImageAt ()
    * \brief get an image at the i-th index (without changing d_imageId)
    */
    void getImageAt(const unsigned int& i, cv::Mat& image) {
        const std::string& previousFile = d_file.getValue();
        if(i < m_path.size())
        {
            d_file.setValue(m_path[i]);
            decodeImage(image);
            d_image.endEdit();
        }
        d_file.setValue(previousFile);
    }

    /*!
    * \fn void getImageAt ()
    * \brief get an image at the i-th index (without changing d_imageId)
    */
    size_t getNbImages() const {
        return m_path.size();
    }

    /*!
    * \fn void computeImagePath()
    * \brief gets a list of image paths, called by init (filename and vec2i_sequence callback func)
    */
    void computeImagePath() {
        //d_seqImage is always void (0, 0) at first call and provokes a seg fault
        //m_path needs to contain at least one element
        m_path.clear();

        if (d_seqImage.getValue()[0] == 0 && d_seqImage.getValue()[1] == 0) {
            d_imageId.beginEdit()->setInterval(0,0,1);
            d_imageId.endEdit();
            return ;
        }

        std::string filename = d_filename.getValue();

        size_t posqm = filename.find(std::string("?"));

        if (posqm == std::string::npos) {
            //No ? in the filename ==> we return the filename

            if (sofa::helper::system::FileSystem::isDirectory(filename)) {
                std::vector<std::string> fn;
                sofa::helper::system::FileSystem::listDirectory(filename,fn);
                for (unsigned i=0;i<fn.size();i++) {
                    m_path.push_back(filename+"/"+fn[i]);
                }
            } else {
                std::string name = sofa::helper::system::DataRepository.getFile(filename);
                if (! name.empty()) m_path.push_back(name);
            }
        } else {
            // We need to replace the ?? by the corresponding numbers in the sequence

            size_t endqm = posqm;
            while (filename[endqm]=='?') endqm++;

            std::string begin=filename.substr(0,posqm);
            std::string end=filename.substr(endqm,filename.length());

            int pad = endqm - posqm;

            for (int id=d_seqImage.getValue()[0];id<d_seqImage.getValue()[1];id++) {

                std::string padedNumber = std::to_string (id) ; // And append zeros
                padedNumber = std::string (pad-padedNumber.length(), '0') + padedNumber ;

                std::string name = sofa::helper::system::DataRepository.getFile(begin + padedNumber + end);
                if (! name.empty()) m_path.push_back(name);
            }
        }
        std::sort (m_path.begin(), m_path.end()) ;
        d_imageId.beginEdit()->setInterval(0,m_path.size(),1);
        d_imageId.endEdit(); // callback setImagePath
    }

protected:
    std::vector<std::string> m_path;



};

}

}

}
