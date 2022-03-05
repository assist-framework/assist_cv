#pragma once

#include <string>
#include <vector>
#include <set>
#include <sofa/helper/system/FileSystem.h>

namespace sofa {

namespace helper {

namespace system {

class FileRepository {
public:
    std::string getFullPath(const std::string & fn) {
        if (fn.empty()) return std::string("");

        std::experimental::filesystem::path path(fn);
        if (path.is_absolute()) return path;

    //    if (! target_file_name.empty()) return target_file_name.path
        //QFileInfo target_file_name(fn.c_str());
        //if (target_file_name.isFile()) return target_file_name.absoluteFilePath().toStdString();

        for (auto it = m_path.cbegin();it != m_path.cend();it++) {
            std::experimental::filesystem::path path_search(FileSystem::getParentDirectory(*it) + "/" + fn);
            if (path_search.is_absolute()) return path_search;
    //        std::string relative = FileSystem::getParentDirectory(*it) + "/" + fn;
    //        QFileInfo target_relfile_name(relative.c_str());
    //        if (target_relfile_name.isFile()) return target_relfile_name.absoluteFilePath().toStdString();
        }

        std::experimental::filesystem::path path_scene(m_scenePath + "/" + fn);
        if (path_scene.is_absolute()) return path_scene;

        return std::string("");
    }

    std::string getRelativePath(const std::string & fn) {
        if (m_scenePath.empty()) return fn;
        if (fn.empty()) return fn;

        std::string fp = getFullPath(fn);
        return std::experimental::filesystem::canonical(fp, m_scenePath);

    //    QFileInfo scene_dir(m_scenePath.c_str());
    //    std::string relative = scene_dir.absoluteDir().relativeFilePath(fn.c_str()).toStdString();

    //    if (relative.empty()) return fn;
    //    return relative;
    }

    void setScenePath(const std::string path) {
        m_path.insert(path);
        m_scenePath = path;
    }

    std::string getScenePath() {
        return m_scenePath;
    }

    void addLastPath(std::string fn) {
        m_path.insert(fn);
    }

    std::string getFile(const std::string & fn) {
        return getFullPath(fn);
    }

protected:    
    std::set<std::string> m_path;
    std::string m_scenePath;
};

extern FileRepository DataRepository;

}

}

}
