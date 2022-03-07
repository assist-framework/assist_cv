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

    void save() {
        std::cout << "Save" << std::endl;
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

//        std::cout << "PREV PARENT" << (long) in.data->getParent() << std::endl;

        if (! in.graphData->getData()->validParent(out.graphData->getData())) {
            std::cerr << "Cannot set link between " << in.graphData->getData()->getName() << " and " << out.graphData->getData()->getName() << std::endl;
            return;
        }

//        connectionCreated(in.data,out.data);

        QDataWidget * indw = in.graphData;
        QDataWidget * outdw = out.graphData;

        std::cout << "CREATE CONNECTION " << in.graphData->getData()->getName() << "(" << (long) in.graphData->getData() << ") and " << out.graphData->getData()->getName() << "(" << (long) out.graphData->getData() << ")" << std::endl;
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
        node->setPos(pos);
        scene()->addItem(node);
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

//    std::map<sofa::core::objectmodel::BaseObject *,Component * > m_components;
//    std::map<GraphDataWidget*,std::map<GraphDataWidget*,Connection*> > m_dataConnections;
};


}

}
