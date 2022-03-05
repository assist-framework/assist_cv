#pragma once

#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

/*!
* \class OpenCVClusterTracker
* \brief component for tracking a cluster of points
*/
class OpenCVClusterTracker : public BaseOpenCVTracker {
public:
	
	SOFA_CLASS (OpenCVClusterTracker, BaseOpenCVTracker) ;

	Data<TrackBar> d_distpoint;
	Data<sofa::type::vector<type::Vector2> > d_in;
	DataCallback c_in;

	/*!
	* \fn OpenCVClusterTracker()
	* \brief Component constructor
	*/
	OpenCVClusterTracker()
	: d_distpoint(initData(&d_distpoint ,"distpoint", "this"))
    , d_in(initData(&d_in ,"input", "this")) {
        c_in.addInputs({&d_in,&d_distpoint});
        c_in.addCallback(std::bind(&OpenCVClusterTracker::update,this));
	}

	/*!
	* \fn void addPoint (type::Vector2 p)
	* \brief adds a point p to the tracked points cloud
	* \param[in] p : 2-vector as point
	*/ 
	void addPoint(type::Vector2 p) {
		for (unsigned i=0;i<pmasterPoints.size();i++) {
			type::Vector2 pmaster = pmasterPoints[i];

			if ((pmaster-p).norm()<d_distpoint.getValue()) {
				pradiusPoints[i] += p;
				pnumberPoints[i]++;
				return;
			}
		}

		pmasterPoints.push_back(p);
		pradiusPoints.push_back(p);
		pnumberPoints.push_back(1);
	}

	/*!
	* \fn type::Vector2 getAveragePoint(unsigned i)
	* \brief computes the centroid of a points cloud
	* \param[in] i : id of the concerned cluster
	*/
	type::Vector2 getAveragePoint(unsigned i) {
		return pradiusPoints[i] * 1.0/pnumberPoints[i];
	}

	/*!
	* \fn void update ()
	* \brief updates the clusters with each point added or cluster's radius changed
	*/
	void update() {
		pmasterPoints.clear();
		pradiusPoints.clear();
		pnumberPoints.clear();

		const std::vector<type::Vector2> & in = d_in.getValue();
		std::vector<type::Vector2> & out = *d_out.beginEdit();

		for (unsigned i=0;i<in.size();i++) addPoint(in[i]);

		out.clear();
		for (unsigned i=0;i<pmasterPoints.size();i++) {
			out.push_back(getAveragePoint(i));
        }

		d_out.endEdit();
	}

	std::vector<type::Vector2 > pmasterPoints;
	std::vector<type::Vector2 > pradiusPoints;
	std::vector<int > pnumberPoints;

};

}

}

}
