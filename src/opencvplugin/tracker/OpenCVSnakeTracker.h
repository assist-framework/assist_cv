// #include <opencvplugin/BaseOpenCVTracker.h>
// #include <opencv2/highgui/highgui.hpp>
// #include <opencv2/core/core.hpp>
// #include <opencv2/imgproc/imgproc.hpp>
// #include <sofa/core/ObjectFactory.h>
// 
// #if CV_MAJOR_VERSION < 3
// #include <opencv2/legacy/legacy.hpp>
// #endif
// 
// namespace sofa {
// 
// namespace opencvplugin {
// 
// namespace tracker {
// 
// class OpenCVSnakeTracker : public BaseOpenCVTracker {
// public:
// 	Data<type::Vec2i> d_size;
// 	Data<TrackBar3> f_params;
// 	Data<int> f_iter;
// 	Data<double> f_threshold;
// 
// 	Data<ImageData> d_image;
//    Data<sofa::type::vector<type::Vector2> > d_in;
// 
//    DataCallback c_allcallback;
// 
// 	OpenCVSnakeTracker()
// 	: d_size( initData(&d_size,type::Vec2i(3,3), "winsize", "this"))
// 	, f_params(initData(&f_params,TrackBar3(type::Vector3(0.1,0.4,0.5),1,0,100), "params", "this"))
// 	, f_iter( initData(&f_iter,1000, "iter", "this"))
// 	, f_threshold( initData(&f_threshold, 0.1, "threshold", "this"))
// 	, d_image(initData(&d_image, "image", "this"))
//    , d_in(initData(&d_in, "in", "this")) {
//        c_allcallback.addInputs({&f_params, &d_size,&f_iter,&f_threshold,&d_image,&d_in});
//        c_allcallback.addCallback(std::bind(&OpenCVSnakeTracker::update,this));
// 	}
// 
// 	void update() {
// 		std::vector<type::Vector2> & out = *d_out.beginEdit();
// 		out.clear();
// 
// 		const std::vector<type::Vector2> & in = d_in.getValue();
// 		if (in.empty()) {
// 			d_out.endEdit();
// 			return;
// 		}
// 
// 		cv::Mat imageDest;
// 		copyToGray(d_image.getValue().getImage(),imageDest);
// 		IplImage img(imageDest);
// 
// 		std::vector<CvPoint> contour_points;
// 		for(unsigned int i = 0; i < in.size(); ++i) contour_points.push_back(cvPoint((int) in[i][0],(int) in[i][1]));
// 
// //        float alpha = f_params.getValue()[0];
// //        float beta = f_params.getValue()[1];
// //        float gama = f_params.getValue()[2];
// 
// 		int sx = d_size.getValue()[0];
// 		int sy = d_size.getValue()[1];
// 		if (sx%2 == 0) sx++;
// 		if (sy%2 == 0) sy++;
// 
// 		cv::Size size(sx, sy);
// 
// 		cv::TermCriteria criteria(CV_TERMCRIT_ITER, f_iter.getValue(), f_threshold.getValue());
// 
// #if CV_MAJOR_VERSION < 3
// 		cvSnakeImage(&img, &contour_points[0], contour_points.size(), &alpha, &beta, &gama, CV_VALUE, size, criteria, 2);
// #endif
// 
// 		for(unsigned int i = 0; i < contour_points.size(); ++i) out.push_back(type::Vector2(contour_points[i].x,contour_points[i].y));
// 
// 		d_out.endEdit();
// 	}
// 
// };
// 
// SOFA_DECL_CLASS(OpenCVSnakeTracker)
// 
// int OpenCVSnakeTrackerClass = core::RegisterObject("OpenCVSnakeTracker")
// .add<OpenCVSnakeTracker>();
// 
// }
// 
// }
// 
// }
