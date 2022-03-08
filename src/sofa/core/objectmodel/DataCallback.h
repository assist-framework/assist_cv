#pragma once

#include <functional>
#include <sofa/core/objectmodel/BaseData.h>

namespace sofa
{

namespace core
{

namespace objectmodel
{

/// Private namespace declaration, this allows to
/// have in this namespace as much as alias we want and not having
/// them leacking into the public ones.
namespace _datacallback_
{

/// Import the long names into the private namespace so we
/// can write directly Base, BaseData and DDGNode
using sofa::core::objectmodel::Base;
using sofa::core::objectmodel::BaseData;
using sofa::core::objectmodel::DDGNode;

/// Associate to a set of data a set of callback
///
/// The callbacks are called when one of the input is changed.
///
/// Example of use:
///   Data<int> a;
///   Data<int> b;
///   DataCallback cb;
///
///   In constructor:
///   cb.addCallback([&a,&b](DataCallback*){
///                     std::cout << "sum is:" << a.getValue()+b.getValue() << std::endl;
///                   });
///
///   cb.addInputs({&a,&b});  or cb.addInput(&a);  cb.addInput(&b);
///
///   a.setValue(5);       /// should print: "sum is 5"
///   b.setValue(6);       /// should print: "sum is 11"
class DataCallback : public DDGNode
{
public:
    /// Create a DataCallback object associated with multiple Data.
    void addInputs(std::initializer_list<BaseData*> datas);

    void addInput(BaseData * d) {
        d->addOutput(this);
    }

    /// Register a new callback function to this DataCallback
    void addCallback(std::function<void(void)>);

    /// The trick is here, this function is called as soon as the input data changes
    /// and can then trigger the callback
    void notifyEndEdit() override ;

    void setDirty() override;

    const std::string& getName() const ;

    bool setLink(DDGNode * /*in*/) override { return true; }

    void delLink() override {}

private:
    bool m_updating {false};
    std::vector<std::function<void()>> m_callbacks;
};

} /// namespace _datacallback_

/// Import DataCallback from its private namespace into the public one.
using _datacallback_::DataCallback;

}

}

}

