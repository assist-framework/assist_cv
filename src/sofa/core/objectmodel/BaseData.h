#pragma once

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <typeinfo>
#include <set>
#include <sofa/core/objectmodel/Context.h>
#include <memory>
#include <sofa/core/ExecParams.h>
#include <sstream>
#include <vector>

namespace std {

/// Read from an input stream
template<class T>
inline std::istream& operator >> ( std::istream& in, std::vector<T> & v )
{
    for (unsigned i=0;i<v.size();i++) in >> v[i];
    return in;
}

/// Write to an output stream
template<class T>
inline std::ostream& operator << ( std::ostream& out, const std::vector<T> & v )
{
    for (unsigned i=0;i<v.size();i++) out << v[i] << " ";
    return out;
}

}

namespace sofa {

namespace core {

namespace objectmodel {

class Base;

class DDGNode {
public :

    virtual ~DDGNode() {
        for (auto it=m_output.cbegin();it!=m_output.cend();it++) {
            (*it)->m_input.erase(this);
        }

        for (auto it=m_input.cbegin();it!=m_input.cend();it++) {
            (*it)->m_output.erase(this);
        }
    }


    void addInput(DDGNode * in) {
        m_input.insert(in);
        in->m_output.insert(this);
    }

    void addOutput(DDGNode * out) {
        m_output.insert(out);
        out->m_input.insert(this);
        out->setLink(this);
    }

    void delInput(DDGNode * in) {
        m_input.erase(in);
        in->m_output.erase(this);
    }

    virtual void update() = 0;

    void updateLinks() {
        for (auto it=m_output.cbegin();it!=m_output.cend();it++) {
            (*it)->setLink(this);
        }
    }

    virtual void cleanDirtyOutputsOfInputs(const core::ExecParams * /*params*/) {
        updateLinks();
    }

    std::set<DDGNode *> & getInputs() {
        return m_input;
    }

    std::set<DDGNode *> & getOutputs() {
        return m_output;
    }


    virtual Base * getOwner() const = 0;

    virtual void notifyEndEdit(const core::ExecParams* params) {
        for(auto it=m_output.begin(); it!=m_output.end(); ++it)
            (*it)->notifyEndEdit(params);
    }

protected:
    std::set<DDGNode *> m_output;
    std::set<DDGNode *> m_input;

    virtual void setLink(DDGNode * /*in*/) {
        update();
    }

};

class BaseData : public DDGNode {
public:
    class BaseInitData {
    public:
        const std::string m_name;
        const std::string m_help;
        core::objectmodel::BaseObject * m_object;

        BaseInitData(const std::string & name, const std::string & help, core::objectmodel::BaseObject * o) : m_name(name),  m_help(help), m_object(o) {}
    };

    BaseData(const BaseInitData & init) : BaseData(init.m_name, init.m_help, init.m_object) {}

    BaseData(const std::string & name, const std::string & help, BaseObject * o);

    virtual ~BaseData();

    inline const std::string & getName() const {
        return m_name;
    }

    virtual void setValue( const char *) = 0;

    virtual std::string toString() const = 0;

    Base * getOwner() const;

    Context * getContext();

    virtual void endEdit() = 0;

    virtual void virtualEndEdit() {
        endEdit();
    }

    bool isDirty() {
        return m_dirty;
    }

    virtual std::string getValueString() = 0;

    virtual std::string getValueTypeString() = 0;

    virtual const char * getWidget() = 0;

    virtual void setWidget(const char * widgetName) = 0;

    virtual void setParent(BaseData * data_link) = 0;

    virtual bool validParent(BaseData * data_link) = 0;

    void setGroup(const std::string & group) {
        m_group = group;
    }

    virtual const void * getValueVoidPtr() = 0;

    virtual bool isLinked() = 0;

    std::string getLinkPath() const {
        return m_linkPath;
    }

    void createLink(const char * name);

protected:
    const std::string m_name;
    const std::string m_help;
    std::string m_group;
    std::string m_linkPath;
    BaseObject * m_object;
    bool m_dirty;


};

template<class Type>
class LinkTraitsPtrCasts
{
public:
    static sofa::core::objectmodel::Base* getBase(sofa::core::objectmodel::Base* b) { return b; }
    static sofa::core::objectmodel::Base* getBase(sofa::core::objectmodel::BaseData* d) { return d->getOwner(); }
    static sofa::core::objectmodel::BaseData* getData(sofa::core::objectmodel::Base* /*b*/) { return nullptr; }
    static sofa::core::objectmodel::BaseData* getData(sofa::core::objectmodel::BaseData* d) { return d; }
};

}

}

}
