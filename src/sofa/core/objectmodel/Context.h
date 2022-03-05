#pragma once

#include <sofa/defaulttype/BoundingBox.h>
#include <sofa/core/objectmodel/SPtr.h>
#include <map>
#include <set>

namespace sofa {

namespace simulation {

class Visitor;
class Node;
class RootContext;
class Simulation;

}

namespace core {

namespace objectmodel {

class Event;
class BaseObject;
class BaseData;
class Context;

class BaseContext {
public :

    virtual ~BaseContext() {}

    virtual void addObject(sptr<BaseObject> obj) = 0;

    virtual void removeObject(sptr<BaseObject> obj) = 0;

    virtual sofa::core::objectmodel::BaseContext * getRootContext() = 0;

    virtual std::string getName() = 0;

    virtual void setParent(Context * p) = 0;

    virtual Context * getParent() = 0;

    template<class T>
    inline typename T::SPtr get() {
        for (auto it = getObjects().cbegin();it != getObjects().cend();++it) {
            if (typename T::SPtr obj = std::dynamic_pointer_cast<T>(*it)) return obj;
        }
        return NULL;
    }

    template<class T>
    inline typename T::SPtr get(T *& obj) {
        typename T::SPtr res = get<T>();
        obj = res;
        return res;
    }

    template<class T>
    inline typename T::SPtr get(typename T::SPtr & obj) {
        return obj = get<T>();
    }

    // specific cas to get the smart pointer from a pointer
    template<class T>
    inline typename T::SPtr get(typename T::SPtr & sobj, const T * obj) {
        for (auto it = getObjects().cbegin();it != getObjects().cend();++it) {
            if (obj == (*it).get()) return sobj = std::dynamic_pointer_cast<T>(*it);
        }

        return NULL;
    }

    virtual double getDt() = 0;

    virtual double getTime() = 0;

    virtual const type::Vector3 getGravity() = 0;

    void execute(const core::objectmodel::Event &v);

    void execute(const core::objectmodel::Event *v);

    virtual void executeVisitor(simulation::Visitor *v) = 0;

    virtual const std::set<sptr<BaseObject> > & getObjects() const = 0;

};

class Context : public BaseContext {
    friend class BaseObject;
    friend class RootContext;
    friend class sofa::simulation::Node;
    friend class sofa::simulation::Simulation;

public:
    template<class T>
    inline typename T::SPtr get() {
        for (auto it = getObjects().cbegin();it != getObjects().cend();++it) {
            if (typename T::SPtr obj = std::dynamic_pointer_cast<T>(*it)) return obj;
        }
        return NULL;
    }

    template<class T>
    inline typename T::SPtr get(T *& obj) {
        typename T::SPtr res = get<T>();
        obj = res;
        return res;
    }

    template<class T>
    inline typename T::SPtr get(typename core::objectmodel::sptr<T> & obj) {
        return obj = get<T>();
    }

    // specific cas to get the smart pointer from a pointer
    template<class T>
    inline typename T::SPtr get(typename T::SPtr & sobj,const  T * obj) {
        for (auto it = getObjects().cbegin();it != getObjects().cend();++it) {
            if (obj == (*it).get()) return sobj = std::dynamic_pointer_cast<T>(*it);
        }

        return NULL;
    }

    template<class T>
    inline typename T::SPtr get(const std::string & name) {
        if (name.empty())
            return get<T>();
        if (name == ".")
            return get<T>();
        if (name == "..")
            return getParent()->get<T>();
        if (name.substr(0,1) == "@")
            return get<T>(name.substr(1));
        if (name.substr(0,2) == "./")
            return get<T>(name.substr(2));
        if (name.substr(0,3) == "../")
            return getParent()->get<T>(name.substr(3));


        size_t pos = name.find('/');

        if (pos == std::string::npos) return std::dynamic_pointer_cast<T>(getObject(name));
        else {
            std::string ctx_name = name.substr(0,pos);
            std::string path_name = name.substr(pos+1,name.size());
            Context * ctx = getContext(ctx_name);
            if (ctx) return ctx->get<T>(path_name);
        }

        return typename T::SPtr();
    }

    template<class T>
    inline typename T::SPtr  get(T *& obj, std::string path) {
        typename T::SPtr res = get<T>(path);
        obj = res;
        return res;
    }

protected:

    virtual sptr<BaseObject> getObject(std::string c_name) = 0;

    virtual Context * getContext(const std::string & name) = 0;
};

}

}

}
