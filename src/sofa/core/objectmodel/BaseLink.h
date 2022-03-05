#pragma once

#include <iostream>
#include <sstream>

namespace sofa {

namespace core {

namespace objectmodel {

class Context;
class BaseObject;

class BaseLink {
public :
    enum LinkFlagsEnum
    {
        FLAG_NONE       = 0,
        FLAG_MULTILINK  = 1 << 0, ///< True if link is an array
        FLAG_STRONGLINK = 1 << 1, ///< True if link has ownership of linked object(s)
        FLAG_DOUBLELINK = 1 << 2, ///< True if link has a reciprocal link in linked object(s)
        FLAG_DATALINK   = 1 << 3, ///< True if link points to a Data
        FLAG_DUPLICATE  = 1 << 4, ///< True if link duplicates another one (possibly with a different/specialized DestType)
        FLAG_STOREPATH  = 1 << 5, ///< True if link requires a path string in order to be created
    };

    class InitLink {
    public:
        const std::string m_name;
        const std::string m_link;
        const std::string m_help;
        core::objectmodel::BaseObject * m_object;

        InitLink(const std::string & name, const std::string & help, core::objectmodel::BaseObject * o) : m_name(name),  m_help(help), m_object(o) {}

        InitLink(const std::string & name, const std::string & link, const std::string & help, core::objectmodel::BaseObject * o) : m_name(name),  m_link(link), m_help(help), m_object(o) {}
    };

    BaseLink(std::string name, BaseObject * o);

    std::string getName() {
        return m_name;
    }

    virtual std::string getPath() = 0;

    virtual void setPath(std::string path) = 0;

    virtual std::string getLinkedName() = 0;

    virtual bool updateLinks() = 0;

    virtual bool isValid() = 0;

protected:
    std::string m_name;
    BaseObject * m_owner;
};

}

}

using BaseLink=core::objectmodel::BaseLink;

}
