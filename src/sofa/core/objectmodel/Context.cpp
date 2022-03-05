#include <sofa/core/objectmodel/Context.h>
#include <sofa/simulation/Visitor.h>
#include <sofa/core/objectmodel/Event.h>

namespace sofa {

namespace core {

namespace objectmodel {

void BaseContext::execute(const core::objectmodel::Event &e) {
//    e.execute(toObject());
    for (auto it = getObjects().begin();it!=getObjects().end();it++) {
        BaseObject::SPtr obj = *it;
        e.execute(obj.get());
    }
}

void BaseContext::execute(const core::objectmodel::Event *e) {
    execute(*e);
}



}

}

}
