#pragma once

#include <string>
#include <vector>

namespace sofa {

namespace helper {

namespace system {

class SetDirectory {
public:
    static std::string GetCurrentDir() {
        return DataRepository.getScenePath();
    }
};

}

}

}

