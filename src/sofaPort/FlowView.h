#pragma once

#include <QtWidgets/QGraphicsView>
#include <sofa/gui/qt/DataWidget.h>
#include <sofaPort/FlowScene.h>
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

namespace sofa {

namespace sofaPort {

class FlowView : public QGraphicsView, public FlowListener {
       Q_OBJECT
public:

    FlowView(const FlowScene& scene, QWidget * parent)
    : QGraphicsView(parent)
    , m_drawingConnection(this)
    , m_scene(scene) {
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

        m_scene.registerListener(this);
    }

    virtual ~FlowView() {
        m_scene.unRegisterListener(this);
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

    void componentDeleted(sofa::core::objectmodel::BaseObject * obj) override {
        auto it = m_components.find(obj);
        if (it == m_components.cend()) return;

        m_components.erase(it);
        delete it->second;
    }

    void dataStatusChanged(sofa::core::objectmodel::BaseObject * obj, const std::string & name, DataStatus status) override {
        auto it = m_components.find(obj);
        if (it == m_components.cend()) return;
        it->second->doDataStatusChanged(name,status);
    }

    void deleteComponentAction(Component * c) {
        std::set<Connection*> connectionsToDelete;
        c->getInConnections(connectionsToDelete);
        c->getOutConnections(connectionsToDelete);

        for (auto it=connectionsToDelete.cbegin();it!=connectionsToDelete.cend();it++) {
            m_scene.deleteConnection((*it)->getInputDataWidget()->getData(),
                                     (*it)->getOutputDataWidget()->getData());
        }

        m_scene.deleteComponent(c->getObject());
    }

    void deleteConnectionAction(Connection * c) {
        m_scene.deleteConnection(c->getInputDataWidget()->getData(),
                                 c->getOutputDataWidget()->getData());
    }

    void connectionDeleted(core::objectmodel::BaseData * in, core::objectmodel::BaseData * out) override {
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

        m_scene.createConnection(in.data,out.data);
    }

    void connectionCreated(core::objectmodel::BaseData * in, core::objectmodel::BaseData * out) override {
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

    Component * createObject(sofa::core::objectmodel::BaseObjectDescription arg) const {
        sofa::core::objectmodel::BaseObject::SPtr obj = sofa::core::ObjectFactory::getInstance()->createObject(&arg);
        if (obj == NULL) return NULL;

        Component * node = new Component(m_scene,obj);

        obj->init();
        obj->bwdInit();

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
//                sofa::core::objectmodel::BaseObject::SPtr obj = treeItem->m_creator->createInstance(m_scene.getValue().getContext(),&arg);

                Component * node = createObject(arg);
                if (node == NULL) return;

                m_components[node->getObject()] = node;
                scene()->addItem(node);

                QPointF pos(mapToScene(event->pos()));
                QPointF posView = QPoint(pos.x(),pos.y());
                node->setPos(posView);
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

    const FlowScene & m_scene;
    std::map<sofa::core::objectmodel::BaseObject *,Component * > m_components;
    std::map<GraphDataWidget*,std::map<GraphDataWidget*,Connection*> > m_dataConnections;
};



class FlowSceneWidget : public QWidget {
    Q_OBJECT
public:

    typedef Data<FlowScene> MyData;

    FlowSceneWidget(sofa::gui::qt::DataWidget * parent, const MyData & data)
    : QWidget(parent)
    , m_data(data.getValue()) {
        m_textEdit = new QLineEdit(this);
        m_textEdit->setText(m_data.getPath().c_str());
//        m_textEdit->setMinimumWidth(600);
        //m_textEdit->setSizePolicy( QSizePolicy::Expanding,QSizePolicy::Expanding);
        connect(m_textEdit, &QLineEdit::textChanged, [&](const QString &text) { m_data.setPath(text.toStdString()); });

        QAction * saveAction = new QAction(QStringLiteral("Save"), this);
        saveAction->setShortcut(QKeySequence(tr("Ctrl+s", "Save")));
        connect(saveAction, &QAction::triggered, this, &FlowSceneWidget::save);
        addAction(saveAction);

        QAction * loadAction = new QAction(QStringLiteral("Load"), this);
        loadAction->setShortcut(QKeySequence(tr("Ctrl+l", "Load")));
        connect(loadAction, &QAction::triggered, this, &FlowSceneWidget::load);
        addAction(loadAction);


        m_menubar = new QMenuBar(this);
        m_menubar->addAction(saveAction);
        m_menubar->addAction(loadAction);
        m_menubar->setCornerWidget(m_textEdit,Qt::TopLeftCorner);
//        m_menubar->setCornerWidget(m_textEdit);
        m_menubar->adjustSize();

        m_view = new FlowView(m_data,this);


        this->setLayout(new QVBoxLayout ());
        this->layout()->addWidget(m_menubar);
//        this->layout()->addWidget(textEdit);
        this->layout()->addWidget(m_view);



//        setMinimumHeight(800);
//        setSizePolicy( QSizePolicy::Expanding,QSizePolicy::Expanding);
//        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
//        setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

//        setScrollBarPolicy(Qt::Vertical, Qt::ScrollBarAlwaysOff);
//        setScrollBarPolicy(Qt::Horizontal, Qt::ScrollBarAlwaysOff);
    }

    void readFromData(const MyData& /*scene*/) {}

    void writeToData(MyData& /*scene*/) {}

    void doLoad(std::string filename) const {
        QFile file(filename.c_str());
        if (!file.open(QIODevice::ReadOnly)) {
            std::cerr << "Cannot open file " << filename << std::endl;
            return;
        }

        m_data.loadFromMemory(file.readAll());
    }

    void doSave(std::string filename) const {
        QFile file(filename.c_str());
        if (! file.open(QIODevice::WriteOnly)) {
            std::cerr << "Cannot open file " << filename << std::endl;
            return;
        }
        file.write(m_data.saveToMemory());
    }

    void load() {
        if(! m_data.getPath().empty()) doLoad(m_data.getPath());
        else {
            QString fileName = QFileDialog::getSaveFileName(nullptr,
                                             "Open Scene",
                                             QDir::homePath(),
                                             "Scene Files (*.scn)");


            doLoad(fileName.toStdString());
        }
    }

    void save() {
        if (! m_data.getPath().empty()) doSave(m_data.getPath());
        else {
            QString fileName = QFileDialog::getSaveFileName(nullptr,
                                             "Open Scene",
                                             QDir::homePath(),
                                             "Scene Files (*.scn)");


            doSave(fileName.toStdString());
        }
    }

//    void resizeEvent(QResizeEvent* event) override {
//        QWidget::resizeEvent(event);
////        std::cout << "Resize : " << event->size().width() << " " << event->size().height() << std::endl;
//////        m_textEdit->setFixedWidth(this->width() / 2.0);
//////        m_view->setMaximumSize(event->size().width(),event->size().height()/2.0);

//////        m_view->setMaximumHeight(event->size().height()-10);
//        adjustSize();
//        m_textEdit->adjustSize();
//        m_menubar->adjustSize();
//        m_view->adjustSize();
//    }

private:
    const FlowScene & m_data;
    FlowView * m_view;
    QLineEdit * m_textEdit;
    QMenuBar * m_menubar;
};

}

}
