#pragma once

#include <string>
#include <vector>
#include <limits>
#include <sofa/type/vector.h>
#include <sofa/core/objectmodel/Data.h>
#include <sofa/type/set.h>
#include <memory>

namespace sofa {

namespace core {


enum VecIdType {
    V_COORD,
    V_DERIV
};

class VecId {
private:

    //Internal Class used to store indexes of vid in a shared_ptr
    class VecIdPtr {
    public :

        typedef std::shared_ptr<VecIdPtr> SPtr;

        virtual ~VecIdPtr() {
            getAllocId().erase(m_id);
        }

        const char * getName() const {
            if (m_name != NULL) return m_name;
            return (std::string("vec_") + std::to_string(m_id)).c_str();
        }

        static SPtr vAlloc(const char * name = NULL) {
            std::set<unsigned> & m_availId = getAllocId();

            unsigned id=0;
            while (m_availId.find(id) != m_availId.end()) {
                id++;
            }

            getAllocId().insert(id);
            return SPtr(new VecIdPtr(id,name));
        }

        unsigned id() {
            return m_id;
        }

    protected:
        const char * m_name;
        unsigned m_id;

        static std::set<unsigned> & getAllocId() {
            static std::set<unsigned> m_availId;
            return m_availId;
        }

    private :

        VecIdPtr(unsigned id, const char * name)
        : m_name(name)
        , m_id(id){}
    };

public:

    typedef VecIdPtr::SPtr VecIdSPtr;

    VecId(VecIdType t) : m_vid(null()), m_type(t) {}

    VecId(VecId v, VecIdType t) : m_vid(v.m_vid), m_type(t) {}

    VecId(VecIdPtr::SPtr v, VecIdType t) : m_vid(v), m_type(t) {}

    static VecIdPtr::SPtr vAlloc(const char * name = NULL) {
        return VecIdPtr::vAlloc(name);
    }

    static VecIdSPtr null();

    VecIdType getType() const {
        return m_type;
    }

    VecIdPtr::SPtr getId() const {
        return m_vid;
    }

    bool isNull() {
        return m_vid == null();
    }

    /// Write to an output stream
    friend inline std::ostream& operator << ( std::ostream& out, const VecId & v )
    {
        out << v.m_vid->getName() << ((v.m_type == V_COORD) ? "(COORD)" : "(DERIV)");
        return out;
    }

    bool operator==(VecId b) {
        return m_vid == b.m_vid;
    }

    const char * getName() {
        return m_vid->getName();
    }

    void alloc() {
        if (! isNull()) return;
        m_vid = VecIdPtr::vAlloc();
    }

    operator unsigned() {
        return m_vid->id();
    }

protected:
    VecIdPtr::SPtr m_vid;
    VecIdType m_type;

};

typedef VecId ConstVecId;

class VecCoordId {
public :

    VecCoordId() : m_vid(VecId::null()) {}

    VecCoordId(VecId::VecIdSPtr v) : m_vid(v) {}

    static VecCoordId null();

    static VecCoordId position();

    static VecCoordId freePosition();

    static VecCoordId restPosition();

    VecId getId() {
        return VecId(m_vid,V_COORD);
    }

    operator unsigned() {
        return m_vid->id();
    }

    operator VecId() {
        return getId();
    }

private:
    VecId::VecIdSPtr m_vid;
};

class VecDerivId {
public :

    VecDerivId() : m_vid(VecId::null()) {}

    VecDerivId(VecId::VecIdSPtr v) : m_vid(v) {}

    static VecDerivId null();

    static VecDerivId force();

    static VecDerivId velocity();

    static VecDerivId freeVelocity();

    static VecDerivId dx();

    VecId getId() {
        return VecId(m_vid,V_DERIV);
    }

    operator unsigned() {
        return m_vid->id();
    }

    operator VecId() {
        return getId();
    }

private:
    VecId::VecIdSPtr m_vid;

};

}

namespace helper {

template<class DATA>
class ReadAccessor {
public:
    typedef typename DATA::TVal TVal;

    inline size_t size() const {
        return m_dataVal.size();
    }

    inline const typename TVal::Data & operator[](int i) const {
        return m_dataVal[i];
    }

    inline bool empty() const {
        return size() == 0;
    }

    ReadAccessor(const core::ExecParams* /*params*/, const DATA & data)
    : ReadAccessor(data){}

    ReadAccessor(const DATA & data)
    : m_dataVal(data.getValue()) {}

    /// Write to an output stream
    friend inline std::ostream& operator << ( std::ostream& out, const ReadAccessor<DATA > & v )
    {
        out << v.m_dataVal << std::endl;
        return out;
    }

    const TVal & ref() const {
        return m_dataVal;
    }

private:
    const TVal & m_dataVal;
};

template<class DATA>
class WriteAccessor {
public:
    typedef typename DATA::TVal TVal;


    WriteAccessor(const core::ExecParams* /*params*/, DATA & data)
    : WriteAccessor(data){}

    WriteAccessor(DATA & data)
    : m_data(data)
    , m_dataVal(*m_data.beginEdit()) {}

    virtual ~WriteAccessor() {
        m_data.endEdit();
    }

    inline size_t size() {
        return m_dataVal.size();
    }

    inline typename TVal::Data & operator[](int i) {
        return m_dataVal[i];
    }

    inline bool empty() const {
        return size() == 0;
    }

private:
    DATA & m_data;
    TVal & m_dataVal;
};


/// Easy syntax for getting read/write access to a Data using operator ->. Example: write(someFlagData)->setFlagValue(true);
template<class DATA>
inline WriteAccessor<DATA> write(DATA & data, const core::ExecParams* params)
{
    return WriteAccessor<DATA>(params,data);
}


}

}
