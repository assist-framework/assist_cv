#include <sofa/core/VecId.h>

namespace sofa {

namespace core {

static VecId::VecIdSPtr v_null(VecId::vAlloc("null"));
static VecId::VecIdSPtr v_position(VecId::vAlloc("position"));
static VecId::VecIdSPtr v_restPosition(VecId::vAlloc("restPosition"));
static VecId::VecIdSPtr v_freePosition(VecId::vAlloc("freePosition"));
static VecId::VecIdSPtr v_force(VecId::vAlloc("force"));
static VecId::VecIdSPtr v_velocity(VecId::vAlloc("velocity"));
static VecId::VecIdSPtr v_freeVelocity(VecId::vAlloc("freeVelocity"));
static VecId::VecIdSPtr v_dx(VecId::vAlloc("dx"));

VecId::VecIdSPtr VecId::null() {
    return v_null;
}

VecCoordId VecCoordId::null() {
    return VecCoordId(v_null);
}

VecCoordId VecCoordId::position() {
    return VecCoordId(v_position);
}

VecCoordId VecCoordId::freePosition() {
    return VecCoordId(v_freePosition);
}

VecCoordId VecCoordId::restPosition() {
    return VecCoordId(v_restPosition);
}

VecDerivId VecDerivId::null() {
    return VecDerivId(v_null);
}

VecDerivId VecDerivId::force() {
    return VecDerivId(v_force);
}

VecDerivId VecDerivId::velocity() {
    return VecDerivId(v_velocity);
}

VecDerivId VecDerivId::freeVelocity() {
    return VecDerivId(v_freeVelocity);
}

VecDerivId VecDerivId::dx() {
    return VecDerivId(v_dx);
}

}

}
