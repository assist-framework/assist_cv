#include <assist/opencv/task/TextureRendering.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

int TextureRenderingClass = core::RegisterObject("TextureRendering")
.add_task<TextureRendering>();

}

