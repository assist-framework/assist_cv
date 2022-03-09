#include <ros2cv/Ros2ImagePubliser.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa::ros2cv {

SOFA_DECL_CLASS(Ros2ImagePubliser)

int Ros2ImagePubliserClass = core::RegisterObject("Ros2ImagePubliser")
.add<Ros2ImagePubliser>();

}
