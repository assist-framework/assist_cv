#include <opencvplugin/OpenCVWidget.h>

#include <opencvplugin/BaseOpenCVData.h>
#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <QLabel>
#include <ros2/flow/BaseData.h>
#include <ros2/flow/Data.h>
#include <ros2/flow/qt/Factory.h>
#include <ros2/flow/qt/SimpleDataWidget.h>
#include <ros2/flow/qt/GenericWidget.h>

namespace ros2::opencvplugin::qt {

flow::qt::Creator<flow::qt::DataWidgetFactory, flow::qt::GenericDataWidget< Data<cv::Mat> , QImageWidget > >	DWClass_graphUCImageData("ImageData",true);

flow::qt::Creator<flow::qt::DataWidgetFactory, flow::qt::GenericDataWidget< Data<TTrackBar<1> >, QTrackBarWidget<1> > >	DWClass_graphUCTrackBar1("TTrackBar<1>",true);
flow::qt::Creator<flow::qt::DataWidgetFactory, flow::qt::GenericDataWidget< Data<TTrackBar<2> >, QTrackBarWidget<2> > >	DWClass_graphUCTrackBar2("TTrackBar<2>",true);
flow::qt::Creator<flow::qt::DataWidgetFactory, flow::qt::GenericDataWidget< Data<TTrackBar<3> >, QTrackBarWidget<3> > >	DWClass_graphUCTrackBar3("TTrackBar<3>",true);

}
