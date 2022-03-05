#pragma once

#include <iostream>
#include <memory>

namespace sofa {

namespace core {

namespace objectmodel {

class BaseObject;

template<class T>
using sptr=std::shared_ptr<T>;

//template<class T>
//class sptr {
//public:
//    sptr() : m_ptr(NULL) {}

//    sptr(std::shared_ptr<T> ptr) : m_ptr(ptr) {}

////    operator std::shared_ptr<T>() const { return m_ptr;}

////    operator std::shared_ptr<BaseObject>() const { return m_ptr;}

////    operator const T*() const { return this->get();}

//    operator T*() { return this->get();}

//    T* operator->() {
//        return m_ptr.get();
//    }

////    const T* operator->() const {
////        return m_ptr.get();
////    }

//    T* get() {
//        return m_ptr.get();
//    }

//    const T* get() const {
//        return m_ptr.get();
//    }

//    std::shared_ptr<T> operator=(T * p) {
//        return m_ptr = p;
//    }

//    std::shared_ptr<T> m_ptr;
//};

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

//template<class T>
//class SPtr_dynamic_cast : public T::SPtr
//{
//public:
//    template<class UPtr>
//    SPtr_dynamic_cast(UPtr p) : T::SPtr(dynamic_cast<T*>(p.get())) {}
//};

}

}

}
