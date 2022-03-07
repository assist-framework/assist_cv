#include <sofa/core/objectmodel/BaseObject.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace core {

namespace objectmodel {

BaseObject::BaseObject()
: d_name(initData(&d_name, std::string("defaultname"), "name", "Name of the component"))
, f_listening(initData(&f_listening, false, "listening", "Listening key event"))
, f_printLog(initData(&f_printLog, false, "printLog", "Listening key event"))
{}

void BaseObject::registerData(BaseData * d) {
    for (auto it = m_vecData.cbegin(); it != m_vecData.cend(); it++) {
        if ((*it)->getName() == d->getName()) {
            std::cerr << "Error the data " << d->getName() << " is already registered " << this->getName()<< std::endl;
            return;
        }
    }
    m_vecData.insert(d);
}

void BaseObject::unregisterData(BaseData * d) {
    m_vecData.erase(d);
}

BaseData * BaseObject::findData(const char * name) {
    for (auto it = getDataFields().cbegin(); it != getDataFields().cend(); it++) {
        BaseData * data = *it;

        if (data->getName() == std::string(name)) return data;
    }

    return NULL;
}

void BaseObject::setAttribute(const char * name, const char * value) {
    for (auto it = getDataFields().cbegin(); it != getDataFields().cend(); it++) {
		BaseData * data = *it;

		if (data->getName() == std::string(name)) {
            data->setValue(value);
			return;
		}
	}

	std::cerr << "Error the data " << name << " does not exist in " << getClassName() << std::endl;
}

}

}

}
