#pragma once

#include <string>
#include <vector>
#include <experimental/filesystem>

namespace sofa {

namespace helper {

namespace system {

class FileSystem {
public:

    static inline std::string getParentDirectory(const std::string & fn) {
        if (fn.empty()) return std::string("");

        std::experimental::filesystem::path target_file_name(fn);
        return target_file_name.parent_path();

    //    QFileInfo target_file_name(fn.c_str());
    //    return target_file_name.absoluteDir().absolutePath().toStdString();
    }

    static inline bool isDirectory(const std::string & fn) {
        return std::experimental::filesystem::is_directory(fn);
    //    return QDir(fn.c_str()).exists();
    }

    static inline void listDirectory(const std::string & fn,std::vector<std::string> & list) {
        for (const auto & entry : std::experimental::filesystem::directory_iterator(fn))
            list.push_back(entry.path());

    //    QDir dir(fn.c_str());
    //    QStringList entry = dir.entryList();
    //    for (int i=0;i<entry.size();i++) list.push_back(entry[i].toStdString());
    }
};

}

}

}

