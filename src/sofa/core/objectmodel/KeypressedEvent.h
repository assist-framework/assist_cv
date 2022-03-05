#pragma once

#include <sofa/core/objectmodel/Event.h>

namespace sofa {

namespace core {

namespace objectmodel {

class KeypressedEvent : public Event {
public:

    int getKey() {
        return k;
    }

    KeypressedEvent(int _k) : k(_k) {}

private:
    const int k;
};

}

}

}
