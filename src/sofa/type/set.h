#pragma once

#include <set>
#include <iostream>

namespace std {

/// Read from an input stream
template<class T>
inline std::istream& operator >> ( std::istream& in, std::set<T> & /*v*/ )
{
    std::cerr << "ERROR friend inline std::istream& operator >> ( std::istream& in, helper::set<T> & v ) is not implement in set.h" << std::endl;
    return in;
}

/// Write to an output stream
template<class T>
inline std::ostream& operator << ( std::ostream& out, const std::set<T> & v )
{
    for (auto it=v.cbegin();it!=v.cend();it++)
        out << (*it) << " ";
    return out;
}

}
