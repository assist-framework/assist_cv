#include <opencvplugin/utils/OpenCVProjectionComposite.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

SOFA_DECL_CLASS( OpenCVProjectionComposite)

int OpenCVProjectionCompositeClass = core::RegisterObject("OpenCVProjectionComposite")
.add< OpenCVProjectionComposite >();


} // namespace controller

} // namespace component

} // namespace sofa

