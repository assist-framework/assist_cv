#pragma once

#include <sofa/helper/Factory.h>

namespace sofa {

namespace helper {

template<typename TKey, class TObject, typename TArgument>
Factory<TKey,TObject,TArgument> * Factory<TKey,TObject,TArgument>::getInstance() {
    static Factory<Key, Object, Argument> instance;
    return &instance;
}

}

}
