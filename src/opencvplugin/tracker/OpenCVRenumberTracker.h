#pragma once

#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

class OpenCVRenumberTracker : public BaseOpenCVTracker {
public:
	
	SOFA_CLASS (OpenCVRenumberTracker, BaseOpenCVTracker) ;
	
	Data<sofa::type::vector<type::Vector2> > d_in;

    Data<type::Vector2> d_init;
	
	DataCallback c_in ;
	
	OpenCVRenumberTracker()
	: d_in(initData(&d_in ,"input", "this"))
    , d_init(initData(&d_init ,type::Vector2(0,0), "init", "Initial position (x,y) in the image. The closest point whill be the first point")) {
        c_in.addInput(&d_in);
        c_in.addCallback (std::bind(&OpenCVRenumberTracker::update,this));
	}
	
	void update () {
		const std::vector<type::Vector2> & in = d_in.getValue() ;
		std::vector<type::Vector2> & out = *d_out.beginEdit();
		
		track (in, out) ;
		
		d_out.endEdit();
		
	}

	void track(const std::vector<type::Vector2> & in, std::vector<type::Vector2> & out) {
		if (in.empty()) return;

		std::vector<bool> used;

		used.resize(in.size());
		out.clear();

		//select the bottom left point to start
		int curId = 0;
        double dist = std::numeric_limits<double>::max();

		for (unsigned i=0;i<in.size();i++) {
            double d = (in[i] - d_init.getValue()).norm();
            if (d < dist) {
				curId = i;
                dist = d;
            }
		}


		// connec point using their closest point
		for (unsigned i=0;i<in.size();i++) {
			used[curId] = true;
			out.push_back(in[curId]);

			type::Vector2 P = type::Vector2(in[curId][0],in[curId][1]);

			int min_id = -1;
			double dist;

			for (unsigned j=0;j<in.size();j++) {
				if (used[j]) continue; //we dont take point already taken

				type::Vector2 Q = in[j] ;//type::Vector2(in[j][0],in[j][1]);
				double norm = (P-Q).norm();

				if ((min_id == -1 || (norm<dist))) {
					min_id = j;
					dist = norm;
				}
			}

			curId = min_id;
		}
	}

};

}

}

}
