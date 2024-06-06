#include <assist/opencv/task/filter/OpenCVInverseBlackWhite.h>

namespace assist::opencv::Filter {

int OpenCVInverseBlackWhiteClass = core::RegisterObject("OpenCVInverseBlackWhite : will transform any image into a grey one and inversing intensity of each  pixel")
.add_task<OpenCVInverseBlackWhite>();

}
