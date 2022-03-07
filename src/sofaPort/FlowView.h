#pragma once

#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QMenu>
#include <QAction>
#include <QWidgetAction>
#include <QTreeWidget>
#include <QHeaderView>
#include <sofaPort/Component.h>
#include <sofaPort/StyleCollection.h>
#include <sofaPort/Connection.h>
#include <QtWidgets/QFileDialog>
#include <QDir>
#include <QFile>
#include <QMenuBar>
#include <QLineEdit>
#include <sofa/core/ObjectFactory.h>
#include <sofa/gui/qt/DataWidget.h>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>

namespace sofa {

namespace sofaPort {

class FlowView : public QGraphicsView {
       Q_OBJECT
public:

    FlowView(QWidget * parent)
    : QGraphicsView(parent)
    , m_grabIn(NULL,PORT_INVALID) {
        QGraphicsView::setScene(new QGraphicsScene);

        setRenderHint(QPainter::NonCosmeticDefaultPen);
        setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setCacheMode(QGraphicsView::CacheBackground);

        m_deleteSelectionAction = new QAction(QStringLiteral("Delete Selection"), this);
        m_deleteSelectionAction->setShortcut(Qt::Key_Delete);
        connect(m_deleteSelectionAction, &QAction::triggered, this, &FlowView::deleteSelectedComponents);
        addAction(m_deleteSelectionAction);

        m_drawingConnection = new DrawingConnection();
        m_drawingConnection->setVisible(false);
        scene()->addItem(m_drawingConnection);
    }

    void deleteSelectedComponents() {
        // delete the nodes, this will delete many of the connections
        for (QGraphicsItem * item : scene()->selectedItems()) {
            if (item == m_drawingConnection) continue;

            delete item;
        }
    }

    void createConnection(DataPortInfo in, DataPortInfo out) {
        if (in.type == PORT_INVALID) return;
        if (out.type == PORT_INVALID) return;

        if (in.type == PORT_OUT) {
            createConnection(out,in);
            return;
        }

        if (in.graphData == out.graphData) return;
        if (in.type == out.type) return;

        //Check if not already linked
        for (auto it=out.graphData->getData()->getInputs().begin();it!=out.graphData->getData()->getInputs().end();it++)
            if (*it == in.graphData->getData()) return;

        for (auto it=in.graphData->getData()->getOutputs().begin();it!=in.graphData->getData()->getOutputs().end();it++)
            if (*it == out.graphData->getData()) return;

        if (! in.graphData->getData()->validParent(out.graphData->getData())) {
            std::cerr << "Cannot set link between " << in.graphData->getData()->getName() << " and " << out.graphData->getData()->getName() << std::endl;
            return;
        }

        QDataWidget * indw = in.graphData;
        QDataWidget * outdw = out.graphData;

        Connection * c = new Connection(indw,outdw);
        scene()->addItem(c);
    }

    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            m_clickPos = mapToScene(event->pos());
            m_grabIn = grabPort(m_clickPos);
            m_drawingConnection->setInPos(m_clickPos);
            m_drawingConnection->setOutPos(m_clickPos);

            if (m_grabIn.type != PORT_INVALID)
                m_drawingConnection->setVisible(true);
            else
                m_drawingConnection->setVisible(false);
        }

        QGraphicsView::mousePressEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent *event) override {
        DataPortInfo pout = grabPort(mapToScene((event->pos())));
        createConnection(m_grabIn,pout);

        m_grabIn = DataPortInfo(NULL,PORT_INVALID);
        m_drawingConnection->setVisible(false);

        setCursor(QCursor());
        QGraphicsView::mouseReleaseEvent(event);
    }

    void wheelEvent(QWheelEvent *event) override {
        QPoint delta = event->angleDelta();

        const double max = 100.0;
        const double speed = 0.1;

        double step = delta.y();
        if (step < -max) step = -max;
        else if (step > max) step = max;

        double factor = 1.0 + step / (max / speed);
        if (factor == 0.0) return;

        scale(factor, factor);
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (m_grabIn.type == PORT_IN) m_drawingConnection->setOutPos(mapToScene(event->pos()));
        else m_drawingConnection->setInPos(mapToScene(event->pos()));

        if (scene()->mouseGrabberItem() == nullptr && event->buttons() == Qt::LeftButton) {
            QPointF difference = m_clickPos - mapToScene(event->pos());
            setSceneRect(sceneRect().translated(difference.x(), difference.y()));
            setDragMode(QGraphicsView::ScrollHandDrag);
        } else {
            setDragMode(QGraphicsView::NoDrag);
            QGraphicsView::mouseMoveEvent(event);
        }
    }

    Component* locateComponentAt(QPointF scenePoint) {
        QTransform viewTransform = transform();
        // items under cursor
        QList<QGraphicsItem*> items = this->scene()->items(scenePoint, Qt::IntersectsItemShape, Qt::DescendingOrder, viewTransform);

        for (auto it = items.begin();it != items.end();it++) {
            if (Component * c = dynamic_cast<Component*>(*it)) return c;
        }

        return NULL;
    }

    void drawBackground(QPainter* painter, const QRectF& r) override {
        auto drawGrid = [&](double gridStep) {
            QRect   windowRect = rect();
            QPointF tl = mapToScene(windowRect.topLeft());
            QPointF br = mapToScene(windowRect.bottomRight());

            double left   = std::floor(tl.x() / gridStep - 0.5);
            double right  = std::floor(br.x() / gridStep + 1.0);
            double bottom = std::floor(tl.y() / gridStep - 0.5);
            double top    = std::floor(br.y() / gridStep + 1.0);

            // vertical lines
            for (int xi = int(left); xi <= int(right); ++xi)
            {
                QLineF line(xi * gridStep, bottom * gridStep,
                            xi * gridStep, top * gridStep );

                painter->drawLine(line);
            }

            // horizontal lines
            for (int yi = int(bottom); yi <= int(top); ++yi)
            {
                QLineF line(left * gridStep, yi * gridStep,
                            right * gridStep, yi * gridStep );
                painter->drawLine(line);
            }
        };

        setBackgroundBrush(GridStyle::BackgroundColor);

        QGraphicsView::drawBackground(painter, r);

        QPen pfine(GridStyle::FineGridColor, 1.0);
        painter->setPen(pfine);
        drawGrid(15);

        QPen p(GridStyle::CoarseGridColor, 1.0);
        painter->setPen(p);
        drawGrid(150);
    }

    //Specific class added in the menu collecting the name and template of component parsed from the factory
    class TreeWidgetCreatorItem : public QTreeWidgetItem {
    public :
        TreeWidgetCreatorItem(std::string typeName, std::string templateName, QTreeWidgetItem * parent)
        : QTreeWidgetItem(parent)
        , m_typeName(typeName)
        , m_templateName(templateName) {}

        std::string m_typeName;
        std::string m_templateName;
    };

    Component * createObject(sofa::core::objectmodel::BaseObjectDescription arg,QPointF pos) {
//                sofa::core::objectmodel::BaseObject::SPtr obj = treeItem->m_creator->createInstance(m_scene.getValue().getContext(),&arg);

        sofa::core::objectmodel::BaseObject::SPtr obj = sofa::core::ObjectFactory::getInstance()->createObject(&arg);
        if (obj == NULL) return NULL;

        obj->init();
        obj->bwdInit();

        Component * node = new Component(obj);
        node->setPos(pos);
        scene()->addItem(node);

        return node;
    }

    void contextMenuEvent(QContextMenuEvent *event) override {
        if (itemAt(event->pos())) {
            QGraphicsView::contextMenuEvent(event);
            return;
        }

        QMenu modelMenu;

        auto skipText = QStringLiteral("skip me");

        //Add filterbox to the context menu
        auto *txtBox = new QLineEdit(&modelMenu);

        txtBox->setPlaceholderText(QStringLiteral("Filter"));
        txtBox->setClearButtonEnabled(true);

        auto *txtBoxAction = new QWidgetAction(&modelMenu);
        txtBoxAction->setDefaultWidget(txtBox);

        modelMenu.addAction(txtBoxAction);

        //Add result treeview to the context menu
        auto *treeView = new QTreeWidget(&modelMenu);
        treeView->header()->close();

        auto *treeViewAction = new QWidgetAction(&modelMenu);
        treeViewAction->setDefaultWidget(treeView);

        modelMenu.addAction(treeViewAction);

        QMap<QString, QTreeWidgetItem*> topLevelItems;

        typedef std::map<std::string, std::vector<sofa::core::ObjectFactory::Creator::SPtr> > CreatorMap;
        CreatorMap map;

        std::vector<sofa::core::ObjectFactory::ClassEntry::SPtr> entries;
        sofa::core::ObjectFactory::getInstance()->getAllEntries(entries);
        for (unsigned i=0;i<entries.size();i++) {
            sofa::core::ObjectFactory::ClassEntry::SPtr entry = entries[i];
            for (auto it=entry->creatorMap.cbegin();it!=entry->creatorMap.cend();it++) {
                std::string nameSpace = it->second->getClass()->namespaceName;
                map[nameSpace].push_back(it->second);
            }
        }

        //build the registry add all component from the factory
        for (CreatorMap::const_iterator it = map.cbegin();it!=map.cend();++it) {
            auto item = new QTreeWidgetItem(treeView);
            const QString cat = QString(it->first.c_str());
            item->setText(0, cat);
            item->setData(0, Qt::UserRole, skipText);
            topLevelItems[cat] = item;
        }

        for (CreatorMap::const_iterator it = map.cbegin();it!=map.cend();++it) {
            const std::vector<sofa::core::ObjectFactory::Creator::SPtr> & list = it->second;
            for (unsigned it2 = 0; it2 < list.size(); ++it2) {
                sofa::core::ObjectFactory::Creator::SPtr creator = list[it2];

                QString name = QString(creator->getClass()->className.c_str());
                if (! creator->getClass()->templateName.empty())
                    name += QString("<") + QString(creator->getClass()->templateName.c_str()) + QString(">");

                QString type = QString(creator->getClass()->namespaceName.c_str());

                auto parent = topLevelItems[type];
                auto item   = new TreeWidgetCreatorItem(creator->getClass()->className,
                                                        creator->getClass()->templateName,
                                                        parent);
                item->setText(0, name);
                item->setData(0, Qt::UserRole, name);
            }
        }

        treeView->expandAll();

        connect(treeView, &QTreeWidget::itemClicked, [&](QTreeWidgetItem *item, int)
        {
            if (TreeWidgetCreatorItem * treeItem = dynamic_cast<TreeWidgetCreatorItem*>(item)) {
//                QString modelName = treeItem->data(0, Qt::UserRole).toString();
                QPointF pos(mapToScene(event->pos()));

                sofa::core::objectmodel::BaseObjectDescription arg;
                arg.className = treeItem->m_typeName;
                arg.templateName = treeItem->m_templateName;

                createObject(arg,pos);

                modelMenu.close();
            }
        });

        //Setup filtering
        connect(txtBox, &QLineEdit::textChanged, [&](const QString &text)
        {
            for (auto& topLvlItem : topLevelItems)
            {
                int nb = 0;
                for (int i = 0; i < topLvlItem->childCount(); ++i)
                {
                    auto child = topLvlItem->child(i);
                    auto modelName = child->data(0, Qt::UserRole).toString();
                    if (modelName.contains(text, Qt::CaseInsensitive))
                    {
                        child->setHidden(false);
                        nb++;
                    }
                    else
                    {
                        child->setHidden(true);
                    }
                }
                if (nb == 0) topLvlItem->setHidden(true);
                else topLvlItem->setHidden(false);
            }
        });

        // make sure the text box gets focus so the user doesn't have to click on it
        txtBox->setFocus();

        modelMenu.exec(event->globalPos());
    }





    void loadFromMemory(const QByteArray& data) {
        QJsonObject const jsonDocument = QJsonDocument::fromJson(data).object();

        QJsonArray nodesJsonArray = jsonDocument["nodes"].toArray();

//        clearScene();

        for (auto it = nodesJsonArray.begin();it != nodesJsonArray.end();it++) {
            QJsonObject json = it->toObject();

            sofa::core::objectmodel::BaseObjectDescription arg;
            arg.className = json["type"].toString().toStdString();
            arg.templateName = json["template"].toString().toStdString();

            QJsonObject jsondata = json["data"].toObject();

            for (auto itdata=jsondata.begin();itdata!=jsondata.end();itdata++) {
                arg.setAttribute(itdata.key().toStdString(),itdata->toString().toStdString());
            }

            QPointF pos(json["x"].toDouble(),json["y"].toDouble());

            auto node = createObject(arg,pos);
            if (node == NULL) continue;

            node->resize(json["w"].toDouble(),json["h"].toDouble());

//            QJsonArray exportDataJsonArray = json["exportedData"].toArray();
//            for (auto itd = exportDataJsonArray.begin() ;itd != exportDataJsonArray.end();itd++) {
//                dataStatusChanged(obj,itd->toString().toStdString(),EXPORTED);
//            }

//            QJsonArray visibleDataJsonArray = json["visibleData"].toArray();
//            for (auto itd = visibleDataJsonArray.begin() ;itd != visibleDataJsonArray.end();itd++) {
//                dataStatusChanged(obj,itd->toString().toStdString(),VISIBLE);
//            }
        }
    }



    QByteArray saveToMemory() const {
        QJsonObject sceneJson;

        QJsonArray nodesJsonArray;

        for (QGraphicsItem * item : scene()->selectedItems()) {
            if (Component * component = dynamic_cast<Component *>(item)) {
                QJsonObject component_json;

                component_json["type"] = QString(component->getObject()->getClassName().c_str());
                component_json["template"] = QString(component->getObject()->getTemplateName().c_str());

//                component_json["x"] = component->pos().x();
//                component_json["y"] = component->pos().();

//                component_json["w"] = it->second.size[0];
//                component_json["h"] = it->second.size[1];
            }
        }
//        for (auto it = m_components.cbegin(); it != m_components.cend(); it++) {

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
//                if (! data->isSet()) continue;

//                if (data->getLinkPath().empty()) dataValueJson[data->getName().c_str()] = QString(data->getValueString().c_str());
//                else dataValueJson[data->getName().c_str()] = QString(data->getLinkPath().c_str());
//            }

//            component["data"] = dataValueJson;

//            nodesJsonArray.append(component);
//        }

        sceneJson["components"] = nodesJsonArray;

        QJsonDocument document(sceneJson);

        return document.toJson();
    }

private:

    DataPortInfo grabPort(QPointF pos) {
        Component* cClicked = locateComponentAt(pos);
        if (! cClicked) return DataPortInfo(NULL,PORT_INVALID);

        return cClicked->getDataPortAt(pos);
    }

    QPointF m_clickPos;
    DrawingConnection * m_drawingConnection;
    DataPortInfo m_grabIn;

    QAction* m_saveAction;
    QAction* m_deleteSelectionAction;

};


}

}
