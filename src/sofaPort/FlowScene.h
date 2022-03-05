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

    virtual void componentCreated(sofa::core::objectmodel::BaseObject *) = 0;

    virtual void connectionCreated(core::objectmodel::BaseData * in,core::objectmodel::BaseData * out) = 0;

    virtual void componentMoved(sofa::core::objectmodel::BaseObject *, int x, int y) = 0;

    virtual void componentResized(sofa::core::objectmodel::BaseObject *, int w, int h) = 0;

    virtual void componentDeleted(sofa::core::objectmodel::BaseObject *) = 0;

    virtual void connectionDeleted(core::objectmodel::BaseData * in, core::objectmodel::BaseData * out) = 0;

    virtual void dataStatusChanged(sofa::core::objectmodel::BaseObject *, const std::string & name, DataStatus status) = 0;

};

class FlowScene {
public:

    FlowScene() : m_mainObject(NULL) {}

    FlowScene(sofa::core::objectmodel::BaseObject * o) : m_mainObject(o) {}

    inline friend std::istream& operator >> ( std::istream& in, FlowScene& d) {
        in >> d.m_path;
        return in;
    }

    friend std::ostream& operator << ( std::ostream& out, const FlowScene& d) {
        out << d.m_path;
        return out;
    }

    sofa::core::objectmodel::BaseObject * createObject(sofa::core::objectmodel::BaseObjectDescription arg) const {
        sofa::core::objectmodel::BaseObject::SPtr obj = sofa::core::ObjectFactory::getInstance()->createObject(m_mainObject->getContext(), &arg);

        if (obj == NULL) return NULL;

        m_mainObject->addSlave(obj);

        FlowData flowData;
        for (auto itdata = obj->getDataFields().cbegin(); itdata != obj->getDataFields().end(); ++itdata) {
            sofa::core::objectmodel::BaseData * data = *itdata;
            flowData.dataStatus[data->getName()] = HIDDEN;
        }

        m_components[obj.get()] = flowData;

        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->componentCreated(obj.get());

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
        auto it = m_components.find(obj);
        if (it == m_components.end()) return;
        it->second.pos = type::Vec2i(x,y);

        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->componentMoved(obj,x,y);
    }

    void resizeObject(sofa::core::objectmodel::BaseObject * obj,int w, int h) const {
        auto it = m_components.find(obj);
        if (it == m_components.end()) return;
        if (it->second.size[0] == w && it->second.size[1] == h) return;
        it->second.size[0] = w;
        it->second.size[1] = h;
        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->componentResized(obj,w,h);
    }

    void deleteComponent(sofa::core::objectmodel::BaseObject * obj) const {
        auto it = m_components.find(obj);
        if (it == m_components.end()) return;

        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->componentDeleted(obj);

        m_components.erase(it);

        m_mainObject->removeSlave(obj);
        m_mainObject->getContext()->removeObject(obj);
    }

    void deleteConnection(core::objectmodel::BaseData * in,core::objectmodel::BaseData * out) const {
        in->delInput(out);
//        out->delOutput(in);
        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->connectionDeleted(in,out);
    }

    DataStatus getStatus(sofa::core::objectmodel::BaseObject * obj,std::string name) const {
        auto it = m_components.find(obj);
        if (it == m_components.end()) return HIDDEN;

        auto itd = it->second.dataStatus.find(name);
        if (itd == it->second.dataStatus.end()) return HIDDEN;

        return itd->second;
    }

    void dataStatusChanged(sofa::core::objectmodel::BaseObject * obj,std::string name,DataStatus status) const {
        auto it = m_components.find(obj);
        if (it == m_components.end()) return;

        auto itd = it->second.dataStatus.find(name);
        if (itd == it->second.dataStatus.end()) return;

        if (itd->second == status) return;

        itd->second = status;

        for (auto itl = m_listeners.cbegin();itl!=m_listeners.cend();itl++) (*itl)->dataStatusChanged(obj,name,status);
    }

    void clearScene() const {
        for (auto it=m_components.cbegin();it!=m_components.cend();it++) {
            deleteComponent(it->first);
        }
    }

    void registerListener(FlowListener * l) const {
        m_listeners.insert(l);

        for (auto it=m_components.cbegin();it!=m_components.cend();it++) {
            l->componentCreated(it->first);
            l->componentMoved(it->first,it->second.pos[0],it->second.pos[1]);
            l->componentResized(it->first,it->second.size[0],it->second.size[1]);

            for (auto itd = it->second.dataStatus.cbegin();itd != it->second.dataStatus.cend(); itd++)
                l->dataStatusChanged(it->first,itd->first,itd->second);
        }

        //Create connections once all the component are created
        for (auto it=m_components.cbegin();it!=m_components.cend();it++) {
            core::objectmodel::BaseObject * obj = it->first;

            for (auto itd = obj->getDataFields().begin();itd!=obj->getDataFields().end();itd++) {
                core::objectmodel::BaseData * data = *itd;

                for (auto it=data->getInputs().begin();it!=data->getInputs().end();it++) {
                    if (core::objectmodel::BaseData * d = dynamic_cast<core::objectmodel::BaseData *>(*it)){
                        std::cout << obj->getName() << " has data input linked : " << data->getName() << " <-> " << d->getName() << std::endl;
                        l->connectionCreated(data,d);
                    }
                }

    //            for (auto it=data->getOutputs().begin();it!=data->getOutputs().end();it++) {
    //                if (core::objectmodel::BaseData * d = dynamic_cast<core::objectmodel::BaseData *>(*it)){
    //                    std::cout << obj->getName() << " has data output linked : " << data->getName() << " <-> " << d->getName() << std::endl;

    //                    Connection * c = createConnection(getDataWidget(d),
    //                                                      node->getDataWidget(data));

    //                    if (c!=NULL) node->addOutputConnection(c);
    //                    else std::cerr << "Cannot create out connection between " << data->getName() << " <-> " << d->getName() << std::endl;
    //                }
    //            }
            }
        }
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

        clearScene();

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

private:

    struct FlowData {
        type::Vec2i pos;
        type::Vec2i size;
        std::map<std::string,DataStatus> dataStatus;
    };

    mutable std::string m_path;
    mutable std::map<sofa::core::objectmodel::BaseObject *,FlowData> m_components;
    sofa::core::objectmodel::BaseObject * m_mainObject;
    mutable std::set<FlowListener*> m_listeners;




//    void TreeView::read_components(Context * ctx, QXmlStreamReader & xml) {
//        if (xml.name() != "Node") return;

//        QXmlStreamAttributes attributes = xml.attributes();
//        for (int i=0;i<attributes.size();i++) {
//            ctx->toObject()->setAttribute(attributes[i].name().toString().toStdString().c_str(),
//                                          attributes[i].value().toString().toStdString().c_str());

//        }
//        ctx->toObject()->reinitialize();

//        while (! xml.atEnd()) {
//            xml.readNextStartElement();

//            if (xml.tokenType() == QXmlStreamReader::TokenType::StartElement) {
//                QString className = xml.name().toString();
//                QString templateName = xml.attributes().value("template").toString();

//                QString componentId;
//                if (templateName.size()) componentId = className + QString(":") + templateName;
//                else componentId = className;

//                Component * component = _scene->createComponent(ctx, componentId);
//                if (component != NULL) {
//                    BaseObject * obj = component->getObject();
//                    QXmlStreamAttributes attributes = xml.attributes();
//                    for (int i=0;i<attributes.size();i++) {
//                        if (attributes[i].name() == QString("template")) continue;

//                        obj->setAttribute(attributes[i].name().toString().toStdString().c_str(),
//                                          attributes[i].value().toString().toStdString().c_str());

//                    }

//                    if (Context * newctx = dynamic_cast<Context*>(obj)) read_components(newctx,xml);
//                }
//            }
//        }
//    }


//    class ParseStructure {
//        CreatingConnection(Component * src,Component * dst,std::string srcPort,std::string dstPort)
//        : _src(src)
//        , _dst(dst)
//        , _srcPort(srcPort)
//        , _dstPort(dstPort) {}

//        void create(FlowScene * scene) {
//            PortIndex psrc = _src->getPort(_srcPort);
//            PortIndex pdst = _dst->getPort(_dstPort);

//            if (! psrc) std::cerr << "Component with id " << _src->id().toStdString() << " does not have a port named " << _srcPort << std::endl;
//            if (! pdst) std::cerr << "Component with id " << _dst->id().toStdString() << " does not have a port named " << _dstPort << std::endl;

//            scene->createConnection(_src,psrc,_dst,pdst);
//        }

//        bool needPostCreation() {
//            return dynamic_cast<Context*>(_src->getObject()) ||
//                   dynamic_cast<Context*>(_dst->getObject());
//        }

//        void add(QXmlStreamReader & xml) {

//        }

//        Component * _src;
//        Component * _dst;
//        std::string _srcPort;
//        std::string _dstPort;
//    };

//    void doReadFEFromMemory(const QByteArray& data) {
//        readComponents


////        std::vector<CreatingConnection> post_connections;
//        QXmlStreamReader xml(data);
//        xml.readNextStartElement();

//    //        xml.readNextStartElement();
//        while (! xml.atEnd()) {
//            xml.readNextStartElement();

//            if (xml.tokenType() == QXmlStreamReader::TokenType::StartElement) {
//                if (xml.name() == "Gui") {



//                    QString id = xml.attributes().value("id").toString();
//                    if (Component * component = _scene->getComponent(id)) {
//                        QPointF p(xml.attributes().value("X").toFloat(),
//                                  xml.attributes().value("Y").toFloat());

//                        QSize s(xml.attributes().value("sX").toFloat(),
//                                xml.attributes().value("sY").toFloat());

//                        component->setPos(p);
//                        component->setSize(s);
//                    } else std::cerr << "Cannot find component with id " << xml.attributes().value("id").toString().toStdString() << std::endl;
//                } else if (xml.name() == "Connection") {
//                    Component * src = _scene->getComponent(xml.attributes().value("src_id").toString());
//                    Component * dst = _scene->getComponent(xml.attributes().value("dst_id").toString());

//                    if (! src) std::cerr << "Cannot find component with id " << xml.attributes().value("src_id").toString().toStdString() << std::endl;
//                    if (! dst) std::cerr << "Cannot find component with id " << xml.attributes().value("dst_id").toString().toStdString() << std::endl;

//                    if (src && dst) {
//                        CreatingConnection cc(src,dst,
//                                              xml.attributes().value("src_port").toString().toStdString(),
//                                              xml.attributes().value("dst_port").toString().toStdString());


//                        //we cannot create connections directly since ports may be create while connecting components
//                        //we first read it from the XML and process them later
//                        if (cc.needPostCreation()) post_connections.push_back(cc);
//                        else cc.create(_scene);
//                    }
//                }
//            }
//        }

//        for (unsigned i=0;i<post_connections.size();i++) {
//            post_connections[i].create(_scene);
//        }
//    }

//    void TreeView::readScnFromMemory(QFile * file) {
//        _scene->clearScene();

//        QXmlStreamReader stream(file);
//        stream.readNextStartElement();
//        read_components(_scene->_mainComponent->getObject()->getContext(), stream);
//    }

//    void TreeView::saveScnToMemory(QXmlStreamWriter& stream, QTreeWidgetItemIterator & it) {
//        while (*it) {
//            if (TreeWidgetItem* item = dynamic_cast<TreeWidgetItem*>(*it)) {
//                stream.writeStartElement(item->m_component->className());
//                for (std::set<graFE::BaseData *>::const_iterator it = item->m_component->getObject()->m_data.begin(); it != item->m_component->getObject()->m_data.end();it++) {
//                    graFE::BaseData * data = *it;
//                    std::string data_name = data->getName();
//                    std::string data_value = data->toString();

//                    stream.writeAttribute(QString(data_name.c_str()),QString(data_value.c_str()));
//                }
//                if (item->m_component->templatename().size()) stream.writeAttribute("template",item->m_component->templatename());

//                ++it;

//                if (dynamic_cast<Context*>(item->m_component->getObject())) {
//                    saveScnToMemory(stream,it);
//                    stream.writeEndElement();
//                } else {
//                    stream.writeEndElement();
//                    saveScnToMemory(stream,it);
//                }
//            } else ++it;
//        }
//    }

//    void TreeView::saveScnToMemory(QFile *file) {
//        QXmlStreamWriter stream(file);
//        stream.setAutoFormatting(true);

//        stream.writeStartDocument();
//        QTreeWidgetItemIterator it(this);
//        saveScnToMemory(stream,it);
//        stream.writeEndDocument();
//    }

public:

//    QByteArray saveToMemory() const {
//        QByteArray data;
//        QXmlStreamWriter stream(&data);
//        stream.setAutoFormatting(true);

//        stream.writeStartDocument();
//        stream.writeStartElement("Node");
//        for (auto it = m_components.cbegin(); it!=m_components.cend();it++) {
//            auto component = it->second;

//            stream.writeStartElement("Gui");
//            stream.writeAttribute("id",QString(component->id()));
//            stream.writeAttribute("x", QString::number(component->pos[0]));
//            stream.writeAttribute("y", QString::number(component->pos[1]));
//            stream.writeAttribute("w", QString::number(component->size[0]));
//            stream.writeAttribute("h", QString::number(component->size[1]));
//            stream.writeEndElement();
//        }

//        stream.writeEndElement();
//        stream.writeEndDocument();

//        return data;
//    }

    QByteArray saveToMemory() const {
        QJsonObject sceneJson;

        QJsonArray nodesJsonArray;

        for (auto it = m_components.cbegin(); it != m_components.cend(); it++) {
            QJsonObject component;

            component["type"] = QString(it->first->getClassName().c_str());
            component["template"] = QString(it->first->getTemplateName().c_str());

            component["x"] = it->second.pos[0];
            component["y"] = it->second.pos[1];

            component["w"] = it->second.size[0];
            component["h"] = it->second.size[1];

            QJsonArray exportDataJsonArray;
            QJsonArray visibleDataJsonArray;
//            QJsonArray hiddenDataJsonArray;

            for (auto itd = it->second.dataStatus.cbegin();itd != it->second.dataStatus.cend();itd++) {
                if (itd->second == EXPORTED) exportDataJsonArray.append(QJsonValue(itd->first.c_str()));
                else if (itd->second == VISIBLE) visibleDataJsonArray.append(QJsonValue(itd->first.c_str()));
//                else hiddenDataJsonArray.append(QJsonValue(itd->first.c_str()));
            }

            component["exportedData"] = exportDataJsonArray;
            component["visibleData"] = visibleDataJsonArray;

            QJsonObject dataValueJson;

            for (auto itdata=it->first->getDataFields().cbegin();itdata!=it->first->getDataFields().cend();itdata++) {
                sofa::core::objectmodel::BaseData * data = *itdata;

                if (data->getLinkPath().empty()) dataValueJson[data->getName().c_str()] = QString(data->getValueString().c_str());
                else dataValueJson[data->getName().c_str()] = QString(data->getLinkPath().c_str());
            }

            component["data"] = dataValueJson;

            nodesJsonArray.append(component);
        }

        sceneJson["nodes"] = nodesJsonArray;

        QJsonDocument document(sceneJson);

        return document.toJson();
    }

};

}

}
