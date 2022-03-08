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
#include <QMainWindow>
#include <QUuid>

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



        QAction* deleteSelectionAction;
        deleteSelectionAction = new QAction(QStringLiteral("Delete Selection"), this);
        deleteSelectionAction->setShortcut(Qt::Key_Delete);
        connect(deleteSelectionAction, &QAction::triggered, this, &FlowView::deleteSelectedComponents);
        addAction(deleteSelectionAction);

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
        if (in.type == out.type) return;
        if (in.graphData == out.graphData) return;

        if (in.type == PORT_OUT) {
            createConnection(out,in); // swith connection
            return;
        }


        //Check if not already linked
//        for (auto it=out.graphData->getData()->getInputs().begin();it!=out.graphData->getData()->getInputs().end();it++)
//            if (*it == in.graphData->getData()) return;

        if (out.graphData->getData()->isLinked()) return;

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

    Component * createObject(sofa::core::objectmodel::BaseObjectDescription arg) {
//                sofa::core::objectmodel::BaseObject::SPtr obj = treeItem->m_creator->createInstance(m_scene.getValue().getContext(),&arg);

        sofa::core::objectmodel::BaseObject::SPtr obj = sofa::core::ObjectFactory::getInstance()->createObject(&arg);
        if (obj == NULL) return NULL;

        obj->init();
        obj->bwdInit();

        Component * node = new Component(obj);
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
                modelMenu.close();

                sofa::core::objectmodel::BaseObjectDescription arg;
                arg.className = treeItem->m_typeName;
                arg.templateName = treeItem->m_templateName;

                Component * component = createObject(arg);
                component->setPos(mapToScene(event->pos()));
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



    void clearScene() {
        for (QGraphicsItem * item : scene()->items()) {
            if (dynamic_cast<Connection *>(item)) {
                if (item == m_drawingConnection) continue;
                scene()->removeItem(item);
            }
        }

        for (QGraphicsItem * item : scene()->items()) {
            if (dynamic_cast<Component *>(item)) scene()->removeItem(item);
        }
    }

    void loadFromMemory(const QByteArray& data) {
        QJsonObject jsonDocument = QJsonDocument::fromJson(data).object();

        clearScene();

        std::map<std::string, QDataWidget*> mapUid;

        QJsonArray componentsJsonArray = jsonDocument["Components"].toArray();
        for (auto it = componentsJsonArray.begin();it != componentsJsonArray.end();it++) {
            QJsonObject json = it->toObject();

            sofa::core::objectmodel::BaseObjectDescription arg;
            arg.className = json["type"].toString().toStdString();
            arg.templateName = json["template"].toString().toStdString();

            QJsonObject jsondata = json["data"].toObject();
            for (auto itdata=jsondata.begin();itdata!=jsondata.end();itdata++) {
                std::string name = itdata.key().toStdString();
                std::string value = itdata->toObject()["value"].toString().toStdString();
                arg.setAttribute(name,value);
            }

            Component * component = createObject(arg);
            if (component == NULL) continue;


            for (auto itdata=jsondata.begin();itdata!=jsondata.end();itdata++) {
                DataStatus status = (DataStatus ) itdata->toObject()["status"].toInt();
                std::string uid = itdata->toObject()["id"].toString().toStdString();

                std::string name = itdata.key().toStdString();
                for (unsigned i=0;i<component->getDataWidgets().size();i++) {
                    QDataWidget * dw = component->getDataWidgets()[i];

                    if (dw->getData()->getName() == name) {
                        dw->setStatus(status);
                        mapUid[uid] = dw;
                        break;
                    }
                }
            }

            component->setPos(json["x"].toDouble(),json["y"].toDouble());
            component->resize(json["w"].toDouble(),json["h"].toDouble());
        }


        QJsonArray connectionsJsonArray = jsonDocument["Connections"].toArray();
        for (auto it = connectionsJsonArray.begin();it != connectionsJsonArray.end();it++) {
            QJsonObject json = it->toObject();

            auto itIn = mapUid.find(json["input"].toString().toStdString());
            auto itOut = mapUid.find(json["output"].toString().toStdString());

            if (itIn == mapUid.end()) {
                std::cerr << "Cannot find datawidget with input " << json["input"].toString().toStdString() << std::endl;
                continue;
            }

            if (itOut == mapUid.end()) {
                std::cerr << "Cannot find datawidget with output " << json["output"].toString().toStdString() << std::endl;
                continue;
            }

            DataPortInfo dpin(itIn->second,PORT_IN);
            DataPortInfo dpout(itOut->second,PORT_OUT);

            createConnection(dpin,dpout);
        }

        QJsonObject viewJson = jsonDocument["View"].toObject();
        QTransform T(viewJson["m11"].toDouble(),viewJson["m12"].toDouble(),viewJson["m13"].toDouble(),
                     viewJson["m21"].toDouble(),viewJson["m22"].toDouble(),viewJson["m23"].toDouble(),
                     viewJson["m31"].toDouble(),viewJson["m32"].toDouble(),viewJson["m33"].toDouble());
        QRectF R(viewJson["rx"].toDouble(),viewJson["ry"].toDouble(),viewJson["rw"].toDouble(),viewJson["rh"].toDouble());

        setSceneRect(R);
        setTransform(T);
    }



    QByteArray saveToMemory() const {
        QJsonObject sceneJson;

        QJsonArray componentsJsonArray;


        std::map<const QDataWidget*,QUuid> dataUids;

        //First we export component in order to generate uid for connections
        for (QGraphicsItem * item : scene()->items()) {
            if (Component * component = dynamic_cast<Component *>(item)) {
                QJsonObject component_json;

                component_json["type"] = QString(component->getObject()->getClassName().c_str());
                component_json["template"] = QString(component->getObject()->getTemplateName().c_str());

                component_json["x"] = component->pos().x();
                component_json["y"] = component->pos().y();

                component_json["w"] = component->getWidth();
                component_json["h"] = component->getHeight();

                QJsonObject datasJson;
                for (unsigned i=0;i<component->getDataWidgets().size();i++) {
                    const QDataWidget * dw = component->getDataWidgets()[i];
                    QUuid id = QUuid::createUuid();
                    dataUids[dw] = id;//store uid in local map for connection save

                    QJsonObject dataJson;
                    dataJson["value"] = QString(dw->getData()->getValueString().c_str());
                    dataJson["status"] = (int) dw->getStatus();
                    dataJson["id"] = id.toString();

                    datasJson[dw->getData()->getName().c_str()] = dataJson;
                }
                component_json["data"] = datasJson;

                componentsJsonArray.append(component_json);
            }
        }

        QJsonArray connectionsJsonArray;
        for (QGraphicsItem * item : scene()->items()) {
            if (Connection * connection = dynamic_cast<Connection *>(item)) {
                QJsonObject connection_json;

                connection_json["input"] = dataUids[connection->getInput()].toString();
                connection_json["output"] = dataUids[connection->getOutput()].toString();

                connectionsJsonArray.append(connection_json);
            }
        }

        sceneJson["Components"] = componentsJsonArray;
        sceneJson["Connections"] = connectionsJsonArray;

        QTransform T = transform();
        QRectF R = sceneRect();

        QJsonObject view_json;
        view_json["m11"] = T.m11();view_json["m12"] = T.m12();view_json["m13"] = T.m13();
        view_json["m21"] = T.m21();view_json["m22"] = T.m22();view_json["m23"] = T.m23();
        view_json["m31"] = T.m31();view_json["m32"] = T.m32();view_json["m33"] = T.m33();

        view_json["rx"] = R.x();
        view_json["ry"] = R.y();
        view_json["rw"] = R.width();
        view_json["rh"] = R.height();

        sceneJson["View"] = view_json;

        QJsonDocument document(sceneJson);

        return document.toJson();
    }

    void load() {
        QString fileName = QFileDialog::getOpenFileName(nullptr,
                                         "Open Scene",
                                         QDir::homePath(),
                                         "Flow Files (*.flow)");


        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            std::cerr << "Cannot open file " << fileName.toStdString() << std::endl;
            return;
        }

        loadFromMemory(file.readAll());
    }

    void save() {
        QString fileName = QFileDialog::getSaveFileName(nullptr,
                                         "Open Flow Scene",
                                         QDir::homePath(),
                                         "Flow Files (*.flow)");


        QFile file(fileName);
        if (! file.open(QIODevice::WriteOnly)) {
            std::cerr << "Cannot open file " << fileName.toStdString() << std::endl;
            return;
        }

        file.write(saveToMemory());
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


};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:

    MainWindow() : QMainWindow() {
        FlowView * view = new FlowView(this);

        QAction * saveAction = new QAction(QStringLiteral("Save"), this);
        saveAction->setShortcut(QKeySequence(tr("Ctrl+s", "Save")));
        connect(saveAction, &QAction::triggered, view, &FlowView::save);
        addAction(saveAction);

        QAction * loadAction = new QAction(QStringLiteral("Load"), this);
        loadAction->setShortcut(QKeySequence(tr("Ctrl+l", "Load")));
        connect(loadAction, &QAction::triggered, view, &FlowView::load);
        addAction(loadAction);

        menuBar()->addAction(saveAction);
        menuBar()->addAction(loadAction);
        setCentralWidget(view);
    }

};

}

}
