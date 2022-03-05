#include <sofa/core/objectmodel/Event.h>
#include <sofa/core/objectmodel/BaseObject.h>

namespace sofa {

namespace core {

namespace objectmodel {

void Event::execute(BaseObject * c) const {
    if (c == NULL) return;
    if (!m_continue) return;

/*
    if (m_visited.find(c) != m_visited.end()) return;
    m_visited.insert(c);
*/

    c->handleEvent((Event*) this);

    if (Context * ctx =dynamic_cast<Context*>(c)) ctx->execute(this);
}

}

}

}
