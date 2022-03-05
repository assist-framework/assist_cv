#include <sofaPort/GraphComponent.h>
#include <sofa/core/ObjectFactory.h>
#include <sofa/helper/Factory.h>

namespace sofa {

namespace sofaPort {

SOFA_DECL_CLASS(GraphComponent)

int GraphComponentClass = core::RegisterObject("GraphComponent")
.add< GraphComponent >();



}

}
