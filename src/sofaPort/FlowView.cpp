#include <sofaPort/FlowView.h>
#include <sofa/core/ObjectFactory.h>
#include <sofa/gui/qt/GenericWidget.h>

////////////////////////////////////////////////////
///Evil hack to access private members            //
///Redefine all the private members as public !!! //
////////////////////////////////////////////////////
#define private public
#define protected public

#include <sofa/core/objectmodel/BaseData.h>

#undef protected
#undef private


namespace sofa {

namespace sofaPort {

sofa::helper::Creator<sofa::gui::qt::DataWidgetFactory, GenericDataWidget< Data<FlowScene>, FlowSceneWidget > >
DWClass_FlowScene("FlowView",true);

}

}
