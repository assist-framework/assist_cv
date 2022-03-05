#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <sofa/simulation/Visitor.h>
#include <sofa/core/VecId.h>

namespace sofa {

namespace core {

namespace visual {

class VisualManager : public core::objectmodel::BaseObject {
public:
    SOFA_ABSTRACT_CLASS(VisualManager,core::objectmodel::BaseObject);

};

}

}

}
