#pragma once

#include <string>
#include <vector>
#include <sofa/core/objectmodel/BaseObject.h>

namespace sofa {

namespace simulation {

class Visitor {
    friend class core::objectmodel::BaseContext;
public :

    enum SEARCH_DIRECTION { SEARCH_DOWN, SEARCH_LOCAL } ;
    enum VISITOR_ACTION { VISITOR_STOP, VISITOR_CONTINUE } ;
    enum Result { RESULT_CONTINUE, RESULT_PRUNE };

    //Main constructor of Visitor, c indicates if subtrees will be processed by the visitor
    Visitor(const core::ExecParams * /*exec*/ = core::ExecParams::defaultInstance(),SEARCH_DIRECTION dir = SEARCH_DOWN) : m_dir(dir) {}

    virtual const char* getClassName() const { return "Visitor"; }

    virtual Result processNodeTopDown(simulation::Node* node) = 0;/*{
        return RESULT_CONTINUE;
    }*/

    template < class Visit, class VContext, class Container, class Object >
    void for_each(Visit* visitor, VContext* ctx, const Container& list, void (Visit::*fn)(VContext*, Object*)) {
        for (typename Container::iterator it=list.begin(); it != list.end(); ++it) {
            auto * ptr = &*(*it);
            if(testTags(ptr)) {
                (visitor->*fn)(ctx, ptr);
            }
        }
    }

    bool testTags(core::objectmodel::BaseObject* obj) {
//        if(subsetsToManage.empty())
            return true;
//        if (obj->getTags().includes(subsetsToManage)) // all tags in subsetsToManage must be included in the list of tags of the object
//            return true;
//        return false;
    }

protected:
    const SEARCH_DIRECTION m_dir;
};

}

}
