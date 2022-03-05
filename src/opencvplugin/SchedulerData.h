#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <sofa/core/objectmodel/DataCallback.h>
#include <sofa/defaulttype/DataTypeInfo.h>


using DataCallback = sofa::core::objectmodel::DataCallback ;

namespace sofa {

namespace opencvplugin {

class SchedulerData {
public:

    enum EventType { NONE_EVENT, GRAB_EVENT, UPDATE_EVENT };

    SchedulerData() : m_event(NONE_EVENT) {}

    SchedulerData(EventType t) : m_event(t) {}

    EventType getEvent() const { return m_event; }

    friend std::istream& operator >> ( std::istream& in, SchedulerData & /*d*/) { return in; }

    friend std::ostream& operator << ( std::ostream& out, const SchedulerData & /*d*/) { return out; }
private:
    EventType m_event;
};

}

//namespace defaulttype {

//template<class TDataType>
//struct SchedulerTypeInfo
//{
//    typedef TDataType DataType;
//    typedef typename DataType::T BaseType;
//    typedef DataTypeInfo<BaseType> BaseTypeInfo;
//    typedef typename BaseTypeInfo::ValueType ValueType;
//    typedef DataTypeInfo<ValueType> ValueTypeInfo;

//    enum { ValidInfo       = BaseTypeInfo::ValidInfo       }; ///< 1 if this type has valid infos
//    enum { FixedSize       = 1                             }; ///< 1 if this type has a fixed size  -> always 1 Image
//    enum { ZeroConstructor = 0                             }; ///< 1 if the constructor is equivalent to setting memory to 0  -> I guess so, a default Image is initialzed with nothing
//    enum { SimpleCopy      = 0                             }; ///< 1 if copying the data can be done with a memcpy
//    enum { SimpleLayout    = 0                             }; ///< 1 if the layout in memory is simply N values of the same base type
//    enum { Integer         = 0                             }; ///< 1 if this type uses integer values
//    enum { Scalar          = 0                             }; ///< 1 if this type uses scalar values
//    enum { Text            = 0                             }; ///< 1 if this type uses text values
//    enum { CopyOnWrite     = 1                             }; ///< 1 if this type uses copy-on-write -> it seems to be THE important option not to perform too many copies
//    enum { Container       = 0                             }; ///< 1 if this type is a container

//    enum { Size = 1 }; ///< largest known fixed size for this type, as returned by size()

//    static size_t size() { return 1; }
//    static size_t byteSize() { return 1; }

//    static size_t size(const DataType& /*data*/) { return 1; }

//    static bool setSize(DataType& /*data*/, size_t /*size*/) { return false; }

//    template <typename T>
//    static void getValue(const DataType &/*data*/, size_t /*index*/, T& /*value*/)
//    {
//        return;
//    }

//    template<typename T>
//    static void setValue(DataType &/*data*/, size_t /*index*/, const T& /*value*/ )
//    {
//        return;
//    }

//    static void getValueString(const DataType &data, size_t index, std::string& value)
//    {
//        if (index != 0) return;
//        std::ostringstream o; o << data; value = o.str();
//    }

//    static void setValueString(DataType &data, size_t index, const std::string& value )
//    {
//        if (index != 0) return;
//        std::istringstream i(value); i >> data;
//    }

//    static const void* getValuePtr(const DataType&)
//    {
//        return nullptr;
//    }

//    static void* getValuePtr(DataType&)
//    {
//        return nullptr;
//    }
//};

//template<>
//struct DataTypeInfo< sofascheduler::SchedulerData > : public SchedulerTypeInfo< sofascheduler::SchedulerData >
//{
//    static std::string name() { std::ostringstream o; o << "SchedulerData"; return o.str(); }
//};

//}

}
