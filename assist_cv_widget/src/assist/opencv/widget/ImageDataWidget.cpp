#include <assist/image/widget/ImageDataWidget.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/image/data/ImageData.h>

namespace assist::opencv {

int CImgDataWidgets = visual::WidgetFactory::RegisterObject()
.add<image::ImageDataWidget<assist::opencv::OpenCVImageData> >()

;

}
