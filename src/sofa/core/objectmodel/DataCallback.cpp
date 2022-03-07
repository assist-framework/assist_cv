#include <sofa/core/objectmodel/DataCallback.h>
#include <sofa/helper/logging/Messaging.h>

namespace sofa
{

namespace core
{

namespace objectmodel
{

void DataCallback::addInputs(std::initializer_list<BaseData*> data)
{
    for(BaseData* d : data)
    {
        addInput(d);
    }
}

void DataCallback::addCallback(std::function<void(void)> f)
{
    m_callbacks.push_back(f);
}

void DataCallback::notifyEndEdit(const core::ExecParams* params)
{
    if (!m_updating)
    {
        m_updating = true;
        for (auto& callback : m_callbacks)
            callback();

        sofa::core::objectmodel::DDGNode::notifyEndEdit(params);
        m_updating = false;
    }
    else
    {
        msg_warning("DataCallback") << "A DataCallback seems to have a circular dependency, please fix it to remove this warning.";
    }
}

const std::string& DataCallback::getName() const
{
    static std::string s="";
    return s;
}

sofa::core::objectmodel::Base* DataCallback::getOwner() const
{
    return nullptr;
}

sofa::core::objectmodel::BaseData* DataCallback::getData() const
{
    return nullptr;
}

void DataCallback::setDirty()
{
    notifyEndEdit(core::ExecParams::defaultInstance());
}

}

}

}


