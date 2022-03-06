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

namespace sofa {

namespace sofaPort {

class FlowView : public QGraphicsView {
       Q_OBJECT
public:

    FlowView(QWidget * parent)
    : QGraphicsView(parent)
    , m_drawingConnection(this) {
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
    }

    void save() {
        std::cout << "Save" << std::endl;
    }

    void createConnection(GraphDataWidget * input, GraphDataWidget * output) {
        if (input == NULL || output == NULL) return;

        auto & mapconnection = m_dataConnections[input];
        auto it = mapconnection.find(output);
        if (it != mapconnection.cend()) {
            std::cerr << "The connection is already created" << std::endl;
            return; // already created
        }

        std::cout << "CREATE CONNECTION " << input->getName() << "(" << (long) input << ") and " << output->getName() << "(" << (long) output << ")" << std::endl;
        Connection * c = new Connection(input,output);
        input->addInputConnection(c);
        output->addOutputConnection(c);
        mapconnection[output]=c;
        scene()->addItem(c);
    }

    GraphDataWidget * getDataWidget(core::objectmodel::BaseData * d) {
        auto it = m_components.find(dynamic_cast<core::objectmodel::BaseObject*>(d->getOwner()));
        if (it == m_components.cend()) return NULL;
        return it->second->getDataWidget(d);
    }

//    void componentCreated(sofa::core::objectmodel::BaseObject::SPtr obj) override {
//        auto it = m_components.find(obj.get());
//        if (it != m_components.cend()) return;

//        Component * node = new Component(m_scene,obj);
//        m_components[obj.get()] = node;
//        scene()->addItem(node);
//    }

//    void componentMoved(sofa::core::objectmodel::BaseObject * obj, int x, int y) override {
//        auto it = m_components.find(obj);
//        if (it == m_components.cend()) return;

//        QPointF posView = QPoint(x,y);
//        it->second->setPos(posView);
//    }

//    void componentResized(sofa::core::objectmodel::BaseObject * obj, int w, int h) override {
//        auto it = m_components.find(obj);
//        if (it == m_components.cend()) return;

//        it->second->recalculateSize(w,h);
//    }

    void componentDeleted(sofa::core::objectmodel::BaseObject * obj) {
        auto it = m_components.find(obj);
        if (it == m_components.cend()) return;

        m_components.erase(it);
        delete it->second;
    }

    void dataStatusChanged(sofa::core::objectmodel::BaseObject * obj, const std::string & name, DataStatus status) {
        auto it = m_components.find(obj);
        if (it == m_components.cend()) return;
        it->second->doDataStatusChanged(name,status);
    }

    void deleteComponentAction(Component * c) {
        std::set<Connection*> connectionsToDelete;
        c->getInConnections(connectionsToDelete);
        c->getOutConnections(connectionsToDelete);

        for (auto it=connectionsToDelete.cbegin();it!=connectionsToDelete.cend();it++) {
            connectionDeleted((*it)->getInputDataWidget()->getData(),
                              (*it)->getOutputDataWidget()->getData());
        }

        componentDeleted(c->getObject());
    }

    void deleteConnectionAction(Connection * c) {
        connectionDeleted(c->getInputDataWidget()->getData(),
                          c->getOutputDataWidget()->getData());
    }

    void connectionDeleted(core::objectmodel::BaseData * in, core::objectmodel::BaseData * out) {
        auto itIn = m_components.find(dynamic_cast<core::objectmodel::BaseObject*>(in->getOwner()));
        if (itIn == m_components.end()) {
            std::cerr << "The owner of the data " << in->getName() << " is not in the graph" << std::endl;
            return;
        }

        auto itOut = m_components.find(dynamic_cast<core::objectmodel::BaseObject*>(out->getOwner()));
        if (itOut == m_components.end()) {
            std::cerr << "The owner of the data " << out->getName() << " is not in the graph" << std::endl;
            return;
        }

        Component * inOwner = itIn->second;
        Component * outOwner = itOut->second;

        GraphDataWidget * indw = inOwner->getDataWidget(in);
        GraphDataWidget * outdw = outOwner->getDataWidget(out);

        auto & mapConnection = m_dataConnections[indw];
        auto itc = mapConnection.find(outdw);
        if (itc == mapConnection.end()) return;

        Connection * c = itc->second;

        indw->delInputConnection(c);
        outdw->delOutputConnection(c);

        mapConnection.erase(outOwner->getDataWidget(out));

        delete c;

        inOwner->update();
        outOwner->update();
    }

    void deleteSelectedComponents() {
        // delete the nodes, this will delete many of the connections
        for (QGraphicsItem * item : scene()->selectedItems()) {
            if (auto n = dynamic_cast<Component*>(item)) deleteComponentAction(n);
            else if (auto n = dynamic_cast<Connection*>(item)) deleteConnectionAction(n);
        }
    }

    void validateConnection(DataPortInfo in, DataPortInfo out) {
        if (in.type == PORT_OUT) {
            validateConnection(out,in);
            return;
        }

        if (in.data == NULL) return;
        if (out.data == NULL) return;
        if (in.data == out.data) return;

        if (in.type == PORT_INVALID) return;
        if (out.type == PORT_INVALID) return;
        if (in.type == out.type) return;

        //Check if not already linked
        for (auto it=out.data->getInputs().begin();it!=out.data->getInputs().end();it++)
            if (*it == in.data) return;

        for (auto it=in.data->getOutputs().begin();it!=in.data->getOutputs().end();it++)
            if (*it == out.data) return;

//        std::cout << "PREV PARENT" << (long) in.data->getParent() << std::endl;

        if (! in.data->validParent(out.data)) {
            std::cerr << "Cannot set link between " << in.data->getName() << " and " << out.data->getName() << std::endl;
            return;
        }

        in.data->setParent(out.data);

        connectionCreated(in.data,out.data);
    }

    void connectionCreated(core::objectmodel::BaseData * in, core::objectmodel::BaseData * out) {
        auto itIn = m_components.find(dynamic_cast<core::objectmodel::BaseObject*>(in->getOwner()));
        if (itIn == m_components.end()) {
            std::cerr << "The owner of the data " << in->getName() << " is not in the graph" << std::endl;
            return;
        }

        auto itOut = m_components.find(dynamic_cast<core::objectmodel::BaseObject*>(out->getOwner()));
        if (itOut == m_components.end()) {
            std::cerr << "The owner of the data " << out->getName() << " is not in the graph" << std::endl;
            return;
        }

        Component * inOwner = itIn->second;
        Component * outOwner = itOut->second;

        GraphDataWidget * indw = inOwner->getDataWidget(in);
        GraphDataWidget * outdw = outOwner->getDataWidget(out);

        createConnection(indw,outdw);

        inOwner->update();
        outOwner->update();
    }

    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            m_clickPos = mapToScene(event->pos());

//            std::cout << "Click " << m_clickPos.x() << " " << m_clickPos.y() << std::endl;

            m_drawingConnection.startClick(m_clickPos);
        }

        QGraphicsView::mousePressEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent *event) override {
        m_drawingConnection.endClick(mapToScene((event->pos())));
        setCursor(QCursor());
        QGraphicsView::mouseReleaseEvent(event);
    }

//    void mouseDoubleClickEvent(QMouseEvent * ev) override {
//        //QGraphicsView::mouseDoubleClickEvent(ev);
//    }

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
        m_drawingConnection.moveMouse(mapToScene(event->pos()));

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

    void createObject(std::string typeName, std::string templateName,QPointF pos) {
        sofa::core::objectmodel::BaseObjectDescription arg;
        arg.className = typeName;
        arg.templateName = templateName;
//                sofa::core::objectmodel::BaseObject::SPtr obj = treeItem->m_creator->createInstance(m_scene.getValue().getContext(),&arg);

        sofa::core::objectmodel::BaseObject::SPtr obj = sofa::core::ObjectFactory::getInstance()->createObject(&arg);
        if (obj == NULL) return;

        obj->init();
        obj->bwdInit();

        Component * node = new Component(obj);
        m_components[node->getObject()] = node;
        scene()->addItem(node);

        node->setPos(pos);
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
                createObject(treeItem->m_typeName,treeItem->m_templateName,pos);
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

private:

    class DrawingDataWidget : public GraphDataWidget {
    public:

        DrawingDataWidget(FlowView * view) : m_view(*view) { m_tempConnection = NULL; }

        core::objectmodel::BaseData * getData() override { return m_clickedPort.data; }

//        void updateWidget(std::set<GraphDataWidget*> & ) override {}

        void addInputConnection(Connection * ) override {}

        void addOutputConnection(Connection * ) override {}

        void delInputConnection(Connection * ) override {}

        void delOutputConnection(Connection * ) override {}

        QPointF getInPos() override { return m_inPos; }

        QPointF getOutPos() override {return m_outPos; }

        bool hidden() override { return false; }

        void setInPos(QPointF p) { m_inPos = p; }

        void setOutPos(QPointF p) { m_outPos = p; }

        void endClick(QPointF pos) {
            if (m_clickedPort.data != NULL && m_clickedPort.type != PORT_INVALID) {
                Component* cClicked = m_view.locateComponentAt(pos);
                if (cClicked) {
                    DataPortInfo endPort = cClicked->getDataPortAt(pos);
                    m_view.validateConnection(m_clickedPort,endPort);
                }
            }

            if (m_tempConnection) {
                m_view.scene()->removeItem(m_tempConnection);
                delete m_tempConnection;
                m_tempConnection = NULL;
            }
            m_clickedPort.data = NULL;
            m_clickedPort.type = PORT_INVALID;
        }

        void moveMouse(QPointF pos) {
            if (m_tempConnection) {
                if (m_clickedPort.type == PORT_IN) m_outPos = pos;
                else m_inPos = pos;
            }
        }

        void startClick(QPointF pos) {
            Component* cClicked = m_view.locateComponentAt(pos);
            if (! cClicked) return;

            m_clickedPort = cClicked->getDataPortAt(pos);
            if (m_clickedPort.data) {
                m_inPos = pos;
                m_outPos = pos;
                m_tempConnection = new Connection(this,this);
                m_view.scene()->addItem(m_tempConnection);
            }
        }

    private:
        QPointF m_inPos, m_outPos;
        DataPortInfo m_clickedPort;
        Connection * m_tempConnection;
        FlowView & m_view;
    };

    QPointF m_clickPos;
    DrawingDataWidget m_drawingConnection;

    QAction* m_saveAction;
    QAction* m_deleteSelectionAction;

    std::map<sofa::core::objectmodel::BaseObject *,Component * > m_components;
    std::map<GraphDataWidget*,std::map<GraphDataWidget*,Connection*> > m_dataConnections;
};


}

}
