#pragma once

#include <sofa/core/objectmodel/Event.h>

namespace sofa {

namespace core {

namespace objectmodel {

class MouseEvent : public Event {
public:
    typedef enum {
        Undef = 0,
        Move = 1<<1,
        LeftPressed = 1<<2,
        LeftReleased = 1<<3,
        RightPressed = 1<<4,
        RightReleased = 1<<5,
        WheelMove = 1<<6,
        WheelPresed = 1<<7,
        WheelReleased = 1<<8,
    } MouseState;

    MouseState getState() {
        return type;
    }

    int getPosX() {
        return x;
    }

    int getPosY() {
        return y;
    }

    MouseEvent(MouseState _t, int _x, int _y) : x(_x) , y(_y), type(_t) {}

private:
    const int x,y;
    const MouseState type;
};

}

}

}
