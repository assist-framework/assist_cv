#pragma once

namespace sofa {

namespace core {

class ExecParams {
public:

    static inline const ExecParams * defaultInstance() {
        static ExecParams defaultInstance;
        return &defaultInstance;
    }
};

}

}
