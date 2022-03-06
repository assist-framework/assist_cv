#pragma once

#include <QtCore/QString>
#include <sofa/core/ObjectFactory.h>
#include <sofa/helper/system/FileRepository.h>
#include <sofa/helper/system/FileSystem.h>
#include <sofa/core/objectmodel/DataFileName.h>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QJsonArray>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QFile>

namespace sofa {

namespace sofaPort {

enum DataStatus { HIDDEN, EXPORTED, VISIBLE};

class FlowListener {
public:

    virtual void componentCreated(sofa::core::objectmodel::BaseObject::SPtr) = 0;

    virtual void connectionCreated(core::objectmodel::BaseData * in,core::objectmodel::BaseData * out) = 0;

    virtual void componentMoved(sofa::core::objectmodel::BaseObject *, int x, int y) = 0;

    virtual void componentResized(sofa::core::objectmodel::BaseObject *, int w, int h) = 0;

    virtual void componentDeleted(sofa::core::objectmodel::BaseObject *) = 0;

    virtual void connectionDeleted(core::objectmodel::BaseData * in, core::objectmodel::BaseData * out) = 0;

    virtual void dataStatusChanged(sofa::core::objectmodel::BaseObject *, const std::string & name, DataStatus status) = 0;

};

class FlowScene {
public:

    inline friend std::istream& operator >> ( std::istream& in, FlowScene& d) {
        in >> d.m_path;
        return in;
    }

    friend std::ostream& operator << ( std::ostream& out, const FlowScene& d) {
        out << d.m_path;
        return out;
    }

    sofa::core::objectmodel::BaseObject * createObject(sofa::core::objectmodel::BaseObjectDescription arg) const {
        sofa::core::objectmodel::BaseObject::SPtr obj = sofa::core::ObjectFactory::getInstance()->createObject(&arg);

        if (obj == NULL) return NULL;

        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->componentCreated(obj);

        obj->init();
        obj->bwdInit();

        return obj.get();
    }

    void createConnection(core::objectmodel::BaseData * in,core::objectmodel::BaseData * out) const {
        if (! in->validParent(out)) {
            std::cerr << "Cannot set link between " << in->getName() << " and " << out->getName() << std::endl;
            return;
        }

        in->setParent(out);
        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->connectionCreated(in,out);
    }

    void moveObject(sofa::core::objectmodel::BaseObject * obj,int x, int y) const {
        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->componentMoved(obj,x,y);
    }

    void resizeObject(sofa::core::objectmodel::BaseObject * obj,int w, int h) const {
        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->componentResized(obj,w,h);
    }

    void deleteComponent(sofa::core::objectmodel::BaseObject * obj) const {
        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->componentDeleted(obj);
    }

    void deleteConnection(core::objectmodel::BaseData * in,core::objectmodel::BaseData * out) const {
        in->delInput(out);
//        out->delOutput(in);
        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->connectionDeleted(in,out);
    }

    void dataStatusChanged(sofa::core::objectmodel::BaseObject * obj,std::string name,DataStatus status) const {
        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->dataStatusChanged(obj,name,status);
    }

//    void clearScene() const {
//        for (auto it=m_components.cbegin();it!=m_components.cend();it++) {
//            deleteComponent(it->first);
//        }
//    }

    void registerListener(FlowListener * l) const {
        m_listeners.insert(l);        
    }

    void unRegisterListener(FlowListener * l) const {
        m_listeners.erase(l);
    }


    std::string getPath() const {
        std::string fullPath = m_path;
//        sofa::helper::system::DataRepository.findFile(fullPath,"",&std::cerr);
//        if (!fullPath.empty()) return fullPath;
        return m_path;
    }

    void setPath(std::string path) const {
        m_path = path;
    }

    void loadFromMemory(const QByteArray& data) const {
        QJsonObject const jsonDocument = QJsonDocument::fromJson(data).object();

        QJsonArray nodesJsonArray = jsonDocument["nodes"].toArray();

//        clearScene();

        for (auto it = nodesJsonArray.begin();it != nodesJsonArray.end();it++) {
            QJsonObject json = it->toObject();

            sofa::core::objectmodel::BaseObjectDescription arg;
            arg.setAttribute("type",json["type"].toString().toStdString());
            arg.setAttribute("template",json["template"].toString().toStdString());

            QJsonObject jsondata = json["data"].toObject();

            for (auto itdata=jsondata.begin();itdata!=jsondata.end();itdata++) {
                arg.setAttribute(itdata.key().toStdString(),itdata->toString().toStdString());
            }

            auto obj = createObject(arg);
            moveObject(obj,json["x"].toDouble(),json["y"].toDouble());
            resizeObject(obj,json["w"].toDouble(),json["h"].toDouble());

            QJsonArray exportDataJsonArray = json["exportedData"].toArray();
            for (auto itd = exportDataJsonArray.begin() ;itd != exportDataJsonArray.end();itd++) {
                dataStatusChanged(obj,itd->toString().toStdString(),EXPORTED);
            }

            QJsonArray visibleDataJsonArray = json["visibleData"].toArray();
            for (auto itd = visibleDataJsonArray.begin() ;itd != visibleDataJsonArray.end();itd++) {
                dataStatusChanged(obj,itd->toString().toStdString(),VISIBLE);
            }
        }
    }

    QByteArray saveToMemory() const {
//        QJsonObject sceneJson;

//        QJsonArray nodesJsonArray;

//        for (auto it = m_components.cbegin(); it != m_components.cend(); it++) {
//            QJsonObject component;

//            component["type"] = QString(it->first->getClassName().c_str());
//            component["template"] = QString(it->first->getTemplateName().c_str());

//            component["x"] = it->second.pos[0];
//            component["y"] = it->second.pos[1];

//            component["w"] = it->second.size[0];
//            component["h"] = it->second.size[1];

//            QJsonArray exportDataJsonArray;
//            QJsonArray visibleDataJsonArray;
////            QJsonArray hiddenDataJsonArray;

//            for (auto itd = it->second.dataStatus.cbegin();itd != it->second.dataStatus.cend();itd++) {
//                if (itd->second == EXPORTED) exportDataJsonArray.append(QJsonValue(itd->first.c_str()));
//                else if (itd->second == VISIBLE) visibleDataJsonArray.append(QJsonValue(itd->first.c_str()));
////                else hiddenDataJsonArray.append(QJsonValue(itd->first.c_str()));
//            }

//            component["exportedData"] = exportDataJsonArray;
//            component["visibleData"] = visibleDataJsonArray;

//            QJsonObject dataValueJson;

//            for (auto itdata=it->first->getDataFields().cbegin();itdata!=it->first->getDataFields().cend();itdata++) {
//                sofa::core::objectmodel::BaseData * data = *itdata;

//                if (data->getLinkPath().empty()) dataValueJson[data->getName().c_str()] = QString(data->getValueString().c_str());
//                else dataValueJson[data->getName().c_str()] = QString(data->getLinkPath().c_str());
//            }

//            component["data"] = dataValueJson;

//            nodesJsonArray.append(component);
//        }

//        sceneJson["nodes"] = nodesJsonArray;

//        QJsonDocument document(sceneJson);

//        return document.toJson();
    }

private:
    mutable std::string m_path;
//    mutable std::map<sofa::core::objectmodel::BaseObject *,FlowData> m_components;
    mutable std::set<FlowListener*> m_listeners;

};

}

}
