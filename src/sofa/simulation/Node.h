#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <sofa/core/objectmodel/Context.h>
#include <fstream>

namespace sofa {

namespace simulation {

class Node : public core::objectmodel::BaseObject, public core::objectmodel::Context {
public:
    SOFA_CLASS(Node,core::objectmodel::BaseObject);

    virtual sofa::core::objectmodel::BaseContext * getRootContext() override {
        return m_context->getRootContext();
    }

    virtual std::string getName() override {
        return BaseObject::getName();
    }

    void setParent(Context * p) override {
        m_context = p;
    }

    Context * getParent() override {
        return m_context;
    }

    void executeVisitor(simulation::Visitor *v) override;

    virtual void addObject(BaseObject::SPtr obj) = 0;

    virtual void removeObject(BaseObject::SPtr obj) = 0;

    void init() {
        for (auto it = getObjects().cbegin();it!=getObjects().cend();it++) {
            if ((*it)->isComponentStateValid()) (*it)->init();
        }
    }

    void bwdInit() {
        for (auto it = getObjects().cbegin();it!=getObjects().cend();it++) {
            if ((*it)->isComponentStateValid()) (*it)->bwdInit();
        }
    }

    virtual double getDt() {
        return getRootContext()->getDt();
    }

    virtual double getTime() {
        return getRootContext()->getTime();
    }

    virtual const type::Vector3 getGravity() {
        return getRootContext()->getGravity();
    }

    virtual BaseObject::SPtr getObject(std::string c_name) override {
        for (auto it = object.cbegin();it != object.cend();++it) {
            BaseObject::SPtr obj = (*it);
            if (obj->getName() == c_name) return obj;
        }
        return NULL;
    }

    virtual Context * getContext(const std::string & name) override {
        for (auto it = nodes.cbegin();it != nodes.cend();++it) {
            Context* ctx = dynamic_cast<Context*>((*it).get());
            if (ctx->getName() == name) return ctx;
        }
        return NULL;
    }

    const std::set<core::objectmodel::sptr<BaseObject> > & getObjects() const override {
        return object;
    }

    std::set<core::objectmodel::sptr<BaseObject> > object;
    std::set<core::objectmodel::sptr<Node> > nodes;
};

}

}
