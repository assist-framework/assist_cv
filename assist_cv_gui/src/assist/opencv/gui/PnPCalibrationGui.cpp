#include <assist/opencv/gui/PnPCalibrationGui.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

int PnPCalibrationGuiClass =visual::CustomGUIFactory::RegisterClass()
.add<PnPCalibrationGui>("PnPCalibrationGuiClass");

}
