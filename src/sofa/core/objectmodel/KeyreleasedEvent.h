#pragma once

#include <sofa/core/objectmodel/Event.h>

namespace sofa {

namespace core {

namespace objectmodel {

class KeyreleasedEvent : public Event {
public:

    int getKey() {
        return k;
    }

    KeyreleasedEvent(int _k) : k(_k) {}

private:
    const int k;
};

}

}

}
