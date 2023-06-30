#include <assist/opencv/task/TextureRendering.h>
#include <assist/core/ObjectFactory.h>
#include <assist/gl/visual/VisualFactory.h>

namespace assist::opencv {

int TextureRenderingClass = core::RegisterObject("TextureRendering")
.add_task<TextureRendering>();

int TextureRenderingGLClass = assist::gl::VisualFactory::RegisterClass()
.add_gl<TextureRendering ,TextureRenderingGL >();

}

