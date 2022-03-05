#pragma once

#include <set>
#include <map>
#include <string>
#include <iostream>
#include <typeinfo>
#include <limits>
#include <math.h>
#include <iostream>

#include <sofa/type/vector.h>
#include <sofa/type/BoundingBox.h>
#include <sofa/type/Vec.h>

#include <sofa/core/objectmodel/Base.h>
#include <sofa/core/objectmodel/Data.h>
#include <sofa/core/visual/VisualParams.h>
#include <sofa/core/ExecParams.h>

namespace sofa {

namespace core {

class ObjectFactory;

namespace objectmodel {

template<class T>
class New : public T::SPtr {
    typedef typename T::SPtr SPtr;
public:
    template<class ... Args>
    New(Args&& ... args) : SPtr( new T(std::forward<Args>(args)...) ) {
        this->get()->m_className = T::decodeClassName(typeid(T));
        this->get()->m_templateName = T::decodeTemplateName(typeid(T));
    }
};

class BaseObject : public Base {
    friend class BaseData;
    friend class BaseLink;
    friend class Visitor;
    friend class Event;
    friend class RootContext;
    friend class core::ObjectFactory;

private:
    std::set<BaseData *> m_vecData;//must be declared first because it is used in the constructor of data
    std::vector<BaseLink *> m_vecLink;//must be declared first because it is used in the constructor of data

public:
    typedef std::shared_ptr<BaseObject> SPtr;

    Data<std::string> d_name;
    Data<bool> f_listening;
    Data<bool> f_printLog;

    BaseObject();

    friend inline bool operator==(const BaseObject::SPtr & lhs, const BaseObject * rhs) {
        return lhs.get() == rhs;
    }

    friend inline bool operator==(const BaseObject * lhs, const BaseObject::SPtr & rhs) {
        return lhs == rhs.get();
    }

    virtual ~BaseObject() {}

    virtual void init() {}

    virtual void bwdInit() {}

    virtual void draw(const core::visual::VisualParams * /*flag*/) {}

    virtual void computeBBox(type::BoundingBox & /*boox*/) {}

    virtual void setAttribute(const char * name, const char * value);

    BaseObject * getObject() {
        return this;
    }

    std::string getName() {
        return d_name.getValue();
    }

    Context * getContext() const {
        return m_context;
    }

    template<class T>
    inline friend std::ostream& operator << (std::ostream& out, const T*& /*a*/) {
        return out;
    }

    template<class T>
    inline friend std::istream& operator >> (std::istream& in, T*& /*a*/) {
        return in;
    }

    virtual const std::set<BaseData *> & getDataFields() const {
        return m_vecData;
    }

    /// Accessor to the vector containing all the fields of this object
    const std::vector<BaseLink *> & getLinks() const {
        return m_vecLink;
    }

    std::string getClassName() const {
        return m_className;
    }

    virtual std::string getTemplateName() const {
        return m_templateName;
    }

    void addSlave(BaseObject::SPtr o) {}

    void removeSlave(BaseObject::SPtr o) {}

    void addSlave(BaseObject * o) {}

    void removeSlave(BaseObject * o) {}

    template<class T>
    inline typename Data<T>::InitData initData(Data<T> * /*data*/, const T v, const char * name, const char * help) {
        return typename Data<T>::InitData(v,name,help,this);
    }

    template<class T>
    inline typename Data<T>::InitData initData(Data<T> * /*data*/, const char * name, const char * help) {
        return typename Data<T>::InitData(T(),name,help,this);
    }

    inline BaseLink::InitLink initLink(const char * name, const char * help) {
        return BaseLink::InitLink(name,help,this);
    }

    BaseObjectState & getComponentState() {
        return m_componentstate ;
    }

    bool isComponentStateValid() const {
        return m_componentstate.isComponentStateValid();
    }

    template<class T>
    static bool canCreate(T*& obj, core::objectmodel::BaseObjectDescription* arg) {
        return true;
    }

    void setContext(Context * c) {
        m_context = c;
    }

    BaseData * findData(const char *name);

protected:

    Context * m_context;

    void registerData(BaseData * d);

    void unregisterData(BaseData * d);

    void registerLink(BaseLink * l);

};

}

}

}
