#include <opencvplugin/scheduler/RTScheduler.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa::opencvplugin {

SOFA_DECL_CLASS(RTScheduler)

int RTSchedulerClass = core::RegisterObject("RTScheduler")
.add<RTScheduler>();

}
