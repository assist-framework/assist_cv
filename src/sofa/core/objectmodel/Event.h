#pragma once

#include <string>
#include <vector>
#include <sofa/core/objectmodel/BaseObject.h>

namespace sofa {

namespace core {

namespace objectmodel {

class Event {
    friend class BaseContext;

public :
    Event() : m_continue(true) {}

    virtual ~Event() {}

    void stop() { m_continue = false; }

protected:
    void execute(BaseObject * c) const;

//    mutable std::set<const BaseObject *> m_visited;
    bool m_continue;
};

}

}

}
