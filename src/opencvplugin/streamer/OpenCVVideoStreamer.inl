#pragma once

#include "OpenCVVideoStreamer.h"
#include <string>
#include <stdio.h>
#include <istream>
#include <iostream>
#include <fstream>


namespace sofa {

namespace opencvplugin {

namespace streamer {

/*!
* \fn OpenCVVideoStreamer ()
* \brief default constructor
*/
OpenCVVideoStreamer::OpenCVVideoStreamer()
: d_imageId(initData(&d_imageId,"imageId","this"))
, d_filename(initData(&d_filename,"filename","this")) {

    c_setImage.addInput(&d_imageId);
    c_setImage.addCallback(std::bind(&OpenCVVideoStreamer::setImage,this));

    c_changeFile.addInput(&d_filename);
    c_changeFile.addCallback(std::bind(&OpenCVVideoStreamer::changeFile,this));

    m_thread = NULL;
    m_cap = NULL;
}

/*COMPUTE SIZE*/
/*!
 * \brief parallel_thread
 * \param streamer
 * Used to compute video size in frames
 */
static void parallel_thread(OpenCVVideoStreamer * streamer) {
    try {
        cv::VideoCapture cap(streamer->getFilename().c_str());

        if (cap.isOpened()) {
            unsigned size = 0;
            while (cap.grab()) size++;
            streamer->setSize(size);
        }
    } catch (...) {}
}

void OpenCVVideoStreamer::setSize(unsigned size) {
    msg_info("OpenCVVideoStreamer") << "Set video size to " << size;
    d_imageId.getValue().setInterval(0, size, 1);
}

void OpenCVVideoStreamer::deleteThread() {
    if (m_thread) {
        m_thread->join();
        delete m_thread;
        m_thread = NULL;
    }
}

void OpenCVVideoStreamer::changeFile() {
    m_filename = d_filename.getFullPath();

    if (m_filename.empty()) return;

    resetVideo();

    //wait for previous computation of the size
    deleteThread();

    m_thread = new std::thread(parallel_thread,this);
}

/*!
* \fn ~OpenCVVideoStreamer () 
* \brief destructor
*/
OpenCVVideoStreamer::~OpenCVVideoStreamer() {
	if (m_cap != NULL) delete m_cap;
	m_cap = NULL;

    //wait for previous computation of the size
    deleteThread();
}

/*!
* \fn void grabImage ()
* \brief grab an image without saving it. 
	Basically streams through video file
*/
void OpenCVVideoStreamer::grabImage() {
    if (m_cap == NULL) return;

    if (m_cap->grab()) m_imageId++;

    //set the trackbar to m_image id
    if (d_imageId.getValue().max() <= m_imageId) {
        d_imageId.getValue().setInterval(0,m_imageId,1); // eventually resize the trackbar
    }
}

/*!
* \fn void decodeImage()
* \brief decodes the current image
*/
void OpenCVVideoStreamer::decodeImage(cv::Mat & /*img*/) {
    if (m_cap == NULL) return;

//    d_imageId.beginEdit();
    d_imageId.beginEdit()->setVal(m_imageId); // set the it to the current id
    d_imageId.endEdit(); // call the callback with current id

//    d_imageId.endEdit(); // call the callback (should do nothing i.e. same id)
}

/*!
* \fn void setImage ()
* \brief retrieve image whose id is d_imageId
*/
void OpenCVVideoStreamer::setImage() {
    if (m_cap == NULL) return;
    if (! m_cap->isOpened()) return;

    unsigned userId = (unsigned) d_imageId.getValue() ;
    if (userId < m_imageId) {
        std::cout << "(OpenCVVideoStreamer) ReInit Video : " << userId << " " <<  m_imageId << std::endl;
        resetVideo(); // specific case if we want to return to the begining of the video
        grabImage();
    }

    if (m_cap == NULL) return;

    while (m_imageId<userId) grabImage(); // specific case if the user has advanced the video

    m_cap->retrieve(d_image.beginEdit()->getImage());
    d_image.endEdit();
}

/*!
* \fn void resetVideo()
* \brief reset video streaming to the first image
*/
void OpenCVVideoStreamer::resetVideo() {
	if (m_cap != NULL) delete m_cap;
    m_imageId = 0;

    try {
        m_cap = new cv::VideoCapture(m_filename.c_str());
    } catch (...) {}

    if (m_cap == NULL) return;

    if (! m_cap->isOpened()) {
        std::cerr << "cannot open the video " << m_filename.c_str() << std::endl;
		delete m_cap;
		m_cap = NULL;
		return;
    }
}

}

}

}
