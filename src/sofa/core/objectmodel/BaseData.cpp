#include <sofa/core/objectmodel/BaseData.h>
#include <sofa/core/objectmodel/BaseObject.h>
#include <string>
#include <sstream>

namespace sofa {

namespace core {

namespace objectmodel {

BaseData::BaseData(const std::string & name, const std::string & help, BaseObject * o)
: m_name(name)
, m_help(help)
, m_object(o)
, m_dirty(false) {
    o->registerData(this);
}

BaseData::~BaseData() {
    m_object->unregisterData(this);
}

Base * BaseData::getOwner() const {
    return m_object;
}

Context * BaseData::getContext() {
    return m_object->getContext();
}

void BaseData::createLink(const char * path) {
    m_linkPath = path;
    std::string name(path);
    size_t pos_data = name.rfind('.');

    if (pos_data == std::string::npos) {
        std::cerr << "Error the data " << m_name << " try to create a link with path " << path << " but no . is found in the path " << std::endl;
        return;
    }

    std::string objpath = name.substr(0,pos_data);
    BaseObject::SPtr obj = getContext()->get<BaseObject>(objpath);
    if (obj == NULL) {
        getOwner()->serr << "Error the data " << m_name << " try to create a link with path " << path << " but the object " << objpath << " is not found" << getOwner()->sendl;
        return;
    }

    std::string dataname = name.substr(pos_data+1,name.length());

    for (auto it=obj->getDataFields().cbegin();it != obj->getDataFields().cend();++it) {
        BaseData * data = *it;
        if (data->getName() == dataname) {
            setParent(data);            
            return;
        }
    }

    getOwner()->serr << "Error the data " << this->getName() << " try to create a link with path " << path << " but no the object " << objpath << " does not contain a data " << dataname << getOwner()->sendl;
}

}

}

}
