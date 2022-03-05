#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <stdio.h>
#include <iostream>
#include <fstream>
#include <string.h>
#include <vector>
#include <ostream>
#include <qudpsocket.h>
#include <atomic>
#include <thread>

namespace sofa {

namespace opencvplugin {

namespace streamer {

/*!
* \class OpenCVNetworkStreamer
* \brief For streaming images from network
*/
class OpenCVNetworkStreamer : public BaseOpenCVStreamer {
public:

	SOFA_CLASS(OpenCVNetworkStreamer,BaseOpenCVStreamer);
	
	Data<int> d_port;
	Data<int> d_packet_size;
	DataCallback c_port;

	/*!
	* \fn static void parallel_thread(OpenCVNetworkStreamer * streamer)
	* \brief Opens a socket on selected port and reads image from datagram
	* \param[in] streamer : OpenCVNetworkStreamer pointer, contains connection parameters
	*/
	static void parallel_thread(OpenCVNetworkStreamer * streamer) {
		while (streamer->m_run) {
			qint16 port = qint16(streamer->d_port.getValue());

			if (streamer->m_socket.bind(port)) {
				int packeSZ = streamer->d_packet_size.getValue();
				streamer->m_buffer.resize(packeSZ);
				int cpysz = packeSZ - 4*sizeof(unsigned);

				while (streamer->m_socket.hasPendingDatagrams()) {
					streamer->m_socket.readDatagram(streamer->m_buffer.data(), packeSZ);

					streamer->m_row = ((unsigned*) streamer->m_buffer.data())[0];
					streamer->m_col = ((unsigned*) streamer->m_buffer.data())[1];
					streamer->m_format = ((unsigned*) streamer->m_buffer.data())[2];
					unsigned ptr = ((unsigned*) streamer->m_buffer.data())[3];

					streamer->m_data.resize(streamer->m_row*streamer->m_col*streamer->m_format);
					memcpy(streamer->m_data.data()+ptr,
						streamer->m_buffer.data() + 4*sizeof(unsigned),
						(streamer->m_data.size()-ptr<(unsigned) cpysz) ? streamer->m_data.size()-ptr : cpysz);
				}
			} else {
				std::cerr << "ERROR: socket unsuccessful " << streamer->m_socket.errorString().toStdString() <<  std::endl;
			}
		}

		streamer->m_run = true;
	}

	/*!
	* \fn OpenCVNetworkStreamer()
	* \brief consructor
	*/
	OpenCVNetworkStreamer()
	: d_port(initData(&d_port, 13002, "port", "this"))
    , d_packet_size(initData(&d_packet_size, 512, "packet_size", "this")) {
		m_col = 0;
		m_row = 0;
		m_format = 0;

        c_port.addInput(&d_port);
        c_port.addCallback(std::bind(&OpenCVNetworkStreamer::update,this));

		m_run = true;
        m_thread = new std::thread(parallel_thread,this);//.detach();
    }

	/*!
	* \fn ~OpenCVNetworkStreamer()
	* \brief destructor
	*/
	~OpenCVNetworkStreamer() {
		m_run = false;
        if (m_thread) {
            m_thread->join();
            delete m_thread;
        }
    }

	/*!
	* \fn void decodeImage(cv::Mat & img)
	* \brief decodes an image and return it in img (cv::Mat)
	* \param[out] img : cv::Mat containing decoded image
	*/
	void decodeImage(cv::Mat & img) {
		if (m_data.empty() || m_data.size() != m_col*m_row*m_format) return;
		img = cv::Mat(m_row, m_col, CV_MAKETYPE(CV_8U,m_format), m_data.data());
	}

public:
	std::vector<unsigned char> m_data;
	unsigned m_row,m_col,m_format;
	QByteArray m_buffer;
// 	OpenCVNetworkStreamer * streamer;
	QUdpSocket m_socket;
    std::thread* m_thread;
	bool m_run;
};

}

}

}
