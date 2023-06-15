#include <assist/image/widget/ImageDataWidget.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/image/data/ImageData.h>

namespace assist::opencv {

int CImgDataWidgets = visual::WidgetFactory::RegisterClass()
<<<<<<< HEAD
                           .add_widget<core::DataNode<assist::opencv::OpenCVImageData>, image::ImageDataWidget<assist::opencv::OpenCVImageData> >()
=======
.add_widget<assist::opencv::OpenCVImageData, image::ImageDataWidget<assist::opencv::OpenCVImageData> >()
>>>>>>> a4aa3316d6925fa7a553131a4afe506606c2c574
;

}
