#pragma once

#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::tracker {

class OpenCVNoiseTracker : public BaseOpenCVTracker {
public:

	Data<TrackBar> f_range;

    Data<std::vector<Vector2> > d_in;
	
	DataCallback c_inOutRange ;
	

	OpenCVNoiseTracker()
	: f_range(initData(&f_range, "range", "this"))
    , d_in(initData(&d_in ,"input", "this")){
        c_inOutRange.addInputs({&f_range,&d_in});
        c_inOutRange.addCallback(std::bind(&OpenCVNoiseTracker::update,this));
	}
	
	void update () {
        const std::vector<Vector2> & in = d_in.getValue() ;
        std::vector<Vector2> & out = *d_out.beginEdit();
		track (in, out) ;		
		d_out.endEdit();		
	}

	double gaussianNoise() {
		static double V1, V2, S;
		static int phase = 0;
		double X;

		if(phase == 0) {
			do {
				double U1 = (double)rand() / RAND_MAX;
				double U2 = (double)rand() / RAND_MAX;

				V1 = 2 * U1 - 1;
				V2 = 2 * U2 - 1;
				S = V1 * V1 + V2 * V2;
				} while(S >= 1 || S == 0);

			X = V1 * sqrt(-2 * log(S) / S);
		} else
			X = V2 * sqrt(-2 * log(S) / S);

		phase = 1 - phase;

		return X * f_range.getValue();
	}

    void track(const std::vector<Vector2> & in,std::vector<Vector2> & out) {
		// find the contours in both the loaded image and the canny filtered image
		for (unsigned i=0;i<in.size();i++) {
			out.push_back(
                Vector2(
					in[i][0] + gaussianNoise(),
					in[i][1] + gaussianNoise()
				)
			);
		}
	}
};

}
