#include <opencvplugin/OpenCVWidget.h>

#include <opencvplugin/BaseOpenCVData.h>
#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <QLabel>
#include <ros2/flow/data/BaseData.h>
#include <ros2/flow/data/Data.h>
#include <ros2/flow/qt/DataWidgetFactory.h>
#include <ros2/flow/qt/SimpleDataWidget.h>
#include <ros2/flow/qt/GenericWidget.h>

namespace ros2::opencvplugin::qt {

int regcvWidgets = flow::qt::DataWidgetFactory::RegisterClass()
.add<Data<cv::Mat> , QImageWidget>()
.add<Data<TTrackBar<1>> , QTrackBarWidget<1> >()
.add<Data<TTrackBar<2>> , QTrackBarWidget<2> >()
.add<Data<TTrackBar<3>> , QTrackBarWidget<3> >()
;

}
