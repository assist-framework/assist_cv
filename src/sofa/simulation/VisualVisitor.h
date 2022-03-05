 #pragma once

#include <sofa/simulation/Visitor.h>
#include <sofa/simulation/Node.h>

namespace sofa {

namespace simulation {

class VisualDrawVisitor : public Visitor {
public:
    VisualDrawVisitor(const core::visual::VisualParams * f)
    : m_flag(f) {}

    virtual Result processNodeTopDown(simulation::Node* node) {
        for_each(this,node,node->object,&VisualDrawVisitor::processObject);
        return RESULT_CONTINUE;
    }

    void processObject(simulation::Node*, sofa::core::objectmodel::BaseObject* obj) {
        obj->draw(m_flag);
    }

private :
    const core::visual::VisualParams * m_flag;

};


}

}
