#include <ros2/image/ImageDataWidget.h>
#include <ros2/opencvplugin/data/OpenCVImageData.h>
#include <ros2/flow/visual/WidgetFactory.h>
#include <ros2/image/ImageData.h>

namespace ros2::flow::visual {

int CImgDataWidgets = WidgetFactory::RegisterClass()
                           .add<flow::DataNode<ros2::image::OpenCVImageData>, ImageDataWidget<ros2::image::OpenCVImageData> >()
;

}
