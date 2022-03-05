#include <opencvplugin/OpenCVWidget.h>

#include <opencvplugin/BaseOpenCVData.h>
#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <QLabel>
#include <sofa/core/objectmodel/BaseData.h>
#include <sofa/core/objectmodel/Data.h>
#include <sofa/core/objectmodel/MouseEvent.h>
#include <sofa/helper/Factory.h>
#include <sofa/gui/qt/SimpleDataWidget.h>


namespace sofa {

namespace opencvplugin {

sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, sofa::gui::qt::GenericDataWidget< Data<ImageData> , QImageWidget > >	DWClass_graphUCImageData("ImageData",true);

sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, sofa::gui::qt::GenericDataWidget< Data<TTrackBar<1> >, QTrackBarWidget<1> > >	DWClass_graphUCTrackBar1("TTrackBar<1>",true);
sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, sofa::gui::qt::GenericDataWidget< Data<TTrackBar<2> >, QTrackBarWidget<2> > >	DWClass_graphUCTrackBar2("TTrackBar<2>",true);
sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, sofa::gui::qt::GenericDataWidget< Data<TTrackBar<3> >, QTrackBarWidget<3> > >	DWClass_graphUCTrackBar3("TTrackBar<3>",true);

}

}
