#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <QtWidgets/QGraphicsScene>
#include <QGraphicsObject>
#include <QtWidgets/QGraphicsObject>
#include <QtCore/QObject>
#include <QGraphicsProxyWidget>
#include <QLabel>
#include <QCheckBox>
#include <QDialog>
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QGraphicsDropShadowEffect>
#include <sofaPort/StyleCollection.h>
#include <sofaPort/FlowScene.h>
#include <sofaPort/InternalDataWidget.h>
#include <QMenu>
#include <QWidgetAction>
#include <QTreeWidget>
#include <QHeaderView>
#include <QGraphicsSceneContextMenuEvent>
#include <sofaPort/Connection.h>

namespace sofa {

namespace sofaPort {

struct DataPortInfo {
    core::objectmodel::BaseData * data;
    PORT_TYPE type;

    DataPortInfo() : data(NULL), type(PORT_INVALID) {}
};

struct FlowData {
    type::Vec2i pos;
    type::Vec2i size;
    std::map<std::string,DataStatus> dataStatus;
};

class Component : public QGraphicsObject {
    Q_OBJECT
public:

    Component(const FlowScene & scene, sofa::core::objectmodel::BaseObject::SPtr object)
    : m_scene(scene)
    , m_object(object) {
        QFont f;
        f.setBold(true);

        setFlag(QGraphicsItem::ItemDoesntPropagateOpacityToChildren, true);
        setFlag(QGraphicsItem::ItemIsMovable, false);
        setFlag(QGraphicsItem::ItemIsFocusable, true);
        setFlag(QGraphicsItem::ItemIsSelectable, true);
//        setFlag(QGraphicsItem::ItemSendsScenePositionChanges, true);

        setCacheMode( QGraphicsItem::DeviceCoordinateCache );

        setZValue(0);

        m_widget = new InternalDataWidget(object);

        m_proxyWidget = new QGraphicsProxyWidget(this);
        m_proxyWidget->setWidget(m_widget);
        m_proxyWidget->setPreferredWidth(5);
        m_proxyWidget->setOpacity(1.0);
        m_proxyWidget->setFlag(QGraphicsItem::ItemIgnoresParentOpacity);

        auto effect = new QGraphicsDropShadowEffect;
        effect->setOffset(4, 4);
        effect->setBlurRadius(20);
        effect->setColor(ComponentStyle::ShadowColor);

        setGraphicsEffect(effect);

        setOpacity(ComponentStyle::Opacity);

        connect(m_widget, &InternalDataWidget::resizeInternalWidget, [&](int w, int h){
            double height_empty = captionHeight() + resizeRect().height();

            m_height = std::max((double) m_height, height_empty + h);
            m_width = std::max((double) m_width, captionWidth());
            m_width = std::max(m_width, (double)w);

            recalculateSize(m_width,m_height);
        });

        for (auto itdata = object->getDataFields().cbegin(); itdata != object->getDataFields().end(); ++itdata) {
            sofa::core::objectmodel::BaseData * data = *itdata;
            m_flowData.dataStatus[data->getName()] = HIDDEN;
        }

//        m_widget->synchronizeExportedData();
    }

//    virtual ~Component() {
//        std::cout << "Delete Component " << m_object->getName() << std::endl;
//    }

    void doDataStatusChanged(const std::string & name, DataStatus status) {
        m_widget->dataStatusChanged(name,status);
        recalculateSize(m_width,m_height);
        update();
    }

    QString className() const {
        return QString(m_object->getClassName().c_str());
    }

    QString caption() const {
        return QString("<") + className() + QString(">\n") + QString(m_object->getName().c_str());
    }

    double captionWidth() const {
        QFont f;
        f.setBold(true);
        QFontMetrics metrics(f);
        QRectF bbox = metrics.boundingRect(caption());
        QRectF rect_text = metrics.boundingRect(bbox.toRect() , Qt::TextWordWrap, caption());
        //    rect_text.moveCenter(bbox.center());
        return rect_text.width()+ ComponentStyle::Width_space*2.0;
    }

    double captionHeight() const {
        QFont f;
        f.setBold(true);
        QFontMetrics metrics(f);
        QRectF bbox = QRectF(QPointF(0,0),QPointF(m_width,m_height));
        QRectF rect_text = metrics.boundingRect(bbox.toRect() , Qt::TextWordWrap, caption());
        //    rect_text.moveCenter(bbox.center());
        return rect_text.height();
    }

    QRectF boundingRect() const override {
        return QRectF(-ComponentStyle::ConnectionPointDiameter , 0 , m_width+ComponentStyle::ConnectionPointDiameter*1.5 , m_height);
    }

    void move(int x,int y) {
        m_scene.moveObject(m_object.get(),pos().x()+x,pos().y()+y);
        m_flowData.pos = type::Vec2i(x,y);

//        updateConnections();
        update();
    }

    void resize(int w,int h) {
        recalculateSize(m_width+w,m_height+h);
        update();
    }

    void recalculateSize(int w, int h) {
        int prevw = m_width;
        int prevh = m_height;

        double height_empty = captionHeight() + resizeRect().height();

        m_height = std::max((double) h, height_empty + m_proxyWidget->minimumHeight());
        m_width = std::max((double) w, captionWidth());
        m_width = std::max(m_width, (double)m_widget->minimumWidth());

        if (prevw == m_width && prevh == m_height) return;

        m_widget->resize(m_width - ComponentStyle::ConnectionPointDiameter*0.5,
                         m_height - height_empty);

        m_proxyWidget->setGeometry(m_widget->rect());
        m_proxyWidget->setPos(QPoint(0,captionHeight()));

        if (m_flowData.size[0] == m_width && m_flowData.size[1] == m_height) return;

        m_flowData.size[0] = m_width;
        m_flowData.size[1] = m_height;

        m_scene.resizeObject(m_object.get(),m_width,m_height);
//        updateConnections();
    }

    QPointF getLocalInPortPosition(double y) {
        return QPointF(-ComponentStyle::ConnectionPointDiameter*0.5,
                       captionHeight() + y + ComponentStyle::ConnectionPointDiameter*0.5);
    }

    QPointF getLocalOutPortPosition(double y) {
        return QPointF(m_width,
                       captionHeight() + y + ComponentStyle::ConnectionPointDiameter*0.5);
    }

    void drawComponentRect(QPainter* painter) {
        //  ComponentStyle const& ComponentStyle = model->ComponentStyle();

        auto color = isSelected()
                ? ComponentStyle::SelectedBoundaryColor
                : ComponentStyle::NormalBoundaryColor;

        QPen p(color, ComponentStyle::PenWidth);
        painter->setPen(p);

        if (m_object->isComponentStateValid()) {
            QLinearGradient gradient(QPointF(0.0, 0.0),
                                     QPointF(2.0, m_height));

            gradient.setColorAt(0.0, ComponentStyle::GradientColor0);
            gradient.setColorAt(0.03, ComponentStyle::GradientColor1);
            gradient.setColorAt(0.97, ComponentStyle::GradientColor2);
            gradient.setColorAt(1.0, ComponentStyle::GradientColor3);

            painter->setBrush(gradient);
        } else painter->setBrush(ComponentStyle::ErrorColor);

        double diam = ComponentStyle::ConnectionPointDiameter;
//        QRectF boundary( diam*0.5 , 0, m_width-diam, m_height);
        QRectF boundary( -diam*0.5 , 0, m_width+diam*0.5, m_height);

        double const radius = 3.0;

        painter->drawRoundedRect(boundary, radius, radius);
    }

    void drawModelName(QPainter * painter) {
        QFont f = painter->font();
        f.setBold(true);
        painter->setFont(f);

        double diam = ComponentStyle::ConnectionPointDiameter;

        painter->setPen(ComponentStyle::FontColor);
        painter->drawText(QRectF(QPointF(0,0),
                                 QPointF(m_width,captionHeight())), Qt::AlignCenter, caption());

        painter->drawLine(QLine(QPoint(diam*0.5,captionHeight()),
                                QPoint(m_width-diam*0.5,captionHeight())));
    }

    void drawConnectionPoints(QPainter* painter) {
        auto drawPort = [&](core::objectmodel::BaseData * data, QPointF p, PORT_TYPE inout) {
//            QPointF p = portScenePosition(port);
            QString id(data->getValueTypeString().c_str());

            painter->setBrush(ComponentStyle::normalColor(id));
            //    painter->drawEllipse(p,diameter,diameter);
            double const diam = ComponentStyle::ConnectionPointDiameter;

            QRectF rect(0,0,diam,diam);
            rect.moveCenter(p);
            painter->drawEllipse(rect);
            painter->setPen(ComponentStyle::FontColor);
            if (inout == PORT_IN) painter->drawText(rect,Qt::AlignCenter, QString::number(data->getInputs().size()));
            else if (inout == PORT_OUT) painter->drawText(rect,Qt::AlignCenter, QString::number(data->getOutputs().size()));

    //        QString s = QString(port->getName().c_str());
    //        auto rect = metrics.boundingRect(s);

    //        QPointF l;
    //        if (port->getSide() == PortType::LEFT) l.setX(p.x() + 15.0);
    //        else l.setX(p.x() - 15.0 - rect.width());

    //        l.setY(p.y() + rect.height() / 4.0);
    //        painter->drawText(l, s);
        };

        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
            if (! m_widget->getInternalWidgets()[i]->isVisible()) continue;

            drawPort(m_widget->getInternalWidgets()[i]->getData(),
                     getLocalInPortPosition(m_widget->getInternalWidgets()[i]->y()),
                     PORT_IN);

            drawPort(m_widget->getInternalWidgets()[i]->getData(),
                     getLocalOutPortPosition(m_widget->getInternalWidgets()[i]->y()),
                     PORT_OUT);
        }
    }

    DataPortInfo getDataPortAt(QPointF p) {
        DataPortInfo res;
        res.data = NULL;
        res.type = PORT_INVALID;
        double const tolerance = 1 * ComponentStyle::ConnectionPointDiameter;

        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
            if (! m_widget->getInternalWidgets()[i]->isVisible()) continue;

            QPoint pin(-ComponentStyle::ConnectionPointDiameter*0.5,captionHeight() + m_widget->getInternalWidgets()[i]->y()+ComponentStyle::ConnectionPointDiameter*0.5);

            QPointF diffi = p - mapToScene(pin);
            auto  distancei = std::sqrt(QPointF::dotProduct(diffi, diffi));
            if (distancei < tolerance) {
                res.data = m_widget->getInternalWidgets()[i]->getData();
                res.type = PORT_IN;
//                res.pos = mapToScene(m_widget->getInternalWidgets()[i]->getInputPosition());
            }

            QPoint pout(m_width,captionHeight() + m_widget->getInternalWidgets()[i]->y()+ComponentStyle::ConnectionPointDiameter*0.5);

            QPointF diffo = p - mapToScene(pout);
            auto  distanceo = std::sqrt(QPointF::dotProduct(diffo, diffo));
            if (distanceo < tolerance) {
                res.data = m_widget->getInternalWidgets()[i]->getData();
                res.type = PORT_OUT;
//                res.pos = mapToScene(m_widget->getInternalWidgets()[i]->getOutputPosition());
            }
        }

        return res;
    }


    QRect resizeRect() const {
        double const diam = ComponentStyle::ConnectionPointDiameter*0.8;

        QRectF rect(0,0, diam,diam);
        rect.moveCenter(QPointF(m_width - ComponentStyle::ConnectionPointDiameter - 5,m_height - ComponentStyle::ConnectionPointDiameter * 0.5 - 5));
        return rect.toRect();
    }

    void drawResizeRect(QPainter * painter) {
        painter->setBrush(Qt::gray);
        painter->drawEllipse(resizeRect());
    }

    void paint(QPainter * painter, QStyleOptionGraphicsItem const* option, QWidget* ) override {
        painter->setClipRect(option->exposedRect);

        recalculateSize(m_width,m_height);

        drawComponentRect(painter);

        drawConnectionPoints(painter);

        drawModelName(painter);

        drawResizeRect(painter);

        updateConnections();
    }

    void mousePressEvent(QGraphicsSceneMouseEvent *event) override {
        m_clickPos = event->pos();

        if (event->pos().y() <= captionHeight()) {
            m_moving = true;
            m_resizing = false;
            return;
        }

        double const tolerance = 1.1 * ComponentStyle::ConnectionPointDiameter;

        QPointF p = resizeRect().center() - m_clickPos;
        auto  distance = std::sqrt(QPointF::dotProduct(p, p));
        if (distance < tolerance) {
            m_resizing = true;
            m_moving = false;
            setCursor(QCursor(Qt::SizeFDiagCursor));
            return;
        }

        m_resizing = false;
        m_moving = false;
    }

    void mouseReleaseEvent(QGraphicsSceneMouseEvent * event) override {
        m_moving = false;
        m_resizing = false;
        setCursor(QCursor());

        QGraphicsObject::mouseReleaseEvent(event);
    }

    DataStatus getStatus(std::string name) const {
        auto itd = m_flowData.dataStatus.find(name);
        if (itd == m_flowData.dataStatus.end()) return HIDDEN;

        return itd->second;
    }

    void dataStatusChanged(std::string name,DataStatus status) {
        auto itd = m_flowData.dataStatus.find(name);
        if (itd == m_flowData.dataStatus.end()) return;

        if (itd->second == status) return;

        itd->second = status;

        m_scene.dataStatusChanged(m_object.get(),name,status);
    }

    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override {
        auto d = m_widget->getDataAt(event->pos().x(),event->pos().y() - captionHeight());
        if (d != NULL) {
            if (getStatus(d->getName()) == VISIBLE) dataStatusChanged(d->getName(),EXPORTED);
            else dataStatusChanged(d->getName(),VISIBLE);
        }
    }

    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override {
        if (m_moving) { // no port ==> resizing
            QPointF difference = event->pos() - m_clickPos;
            move(difference.x(),difference.y());
        } else if (m_resizing) { // no port ==> resizing
            setCursor(QCursor(Qt::SizeFDiagCursor));
            QPointF difference = event->pos() - m_clickPos;
            resize(difference.x(),difference.y());
            m_clickPos = event->pos();
        }
    }

    void contextMenuEvent(QGraphicsSceneContextMenuEvent *event) override {
        QMenu modelMenu;

//        auto skipText = QStringLiteral("skip me");

        //Add result treeview to the context menu
        auto *treeView = new QTreeWidget(&modelMenu);
        treeView->header()->close();

        auto *treeViewAction = new QWidgetAction(&modelMenu);
        treeViewAction->setDefaultWidget(treeView);

        modelMenu.addAction(treeViewAction);

        //Place the data in the correct list
        for (auto itdata = m_object->getDataFields().cbegin(); itdata != m_object->getDataFields().end(); ++itdata) {
            sofa::core::objectmodel::BaseData * data = *itdata;
            QString name(data->getName().c_str());

            auto status = getStatus(data->getName());

            auto dataselect = new QTreeWidgetItem(treeView);
            dataselect->setText(0, name);
            dataselect->setData(0, Qt::UserRole, name);

            if (status == HIDDEN) dataselect->setCheckState(0,Qt::Unchecked);
            else dataselect->setCheckState(0,Qt::Checked);
        }

        treeView->collapseAll();

        connect(treeView, &QTreeWidget::itemChanged, [&](QTreeWidgetItem *item, int){
            std::string data = item->text(0).toStdString();
            if (item->checkState(0) == Qt::Checked) dataStatusChanged(data,EXPORTED);
            else dataStatusChanged(data,HIDDEN);
        });

        modelMenu.exec(event->screenPos());
    }

//    void addInputConnection(Connection * c) {
//        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
//            if (m_widget->getInternalWidgets()[i] == c->getInputDataWidget()) {
//                m_widget->getInternalWidgets()[i]->addInputConnection(c);
//                QPointF inP = mapToScene(getLocalInPortPosition(m_widget->getInternalWidgets()[i]->y()));
//                c->setGlobalInputPos(inP);
//                update();
//                return;
//            }
//        }
//    }

//    void addOutputConnection(Connection * c) {
//        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
//            if (m_widget->getInternalWidgets()[i] == c->getOutputDataWidget()) {
//                m_widget->getInternalWidgets()[i]->addOutputConnection(c);
//                QPointF outP = mapToScene(getLocalOutPortPosition(m_widget->getInternalWidgets()[i]->y()));
//                c->setGlobalOutputPos(outP);
//                update();
//                return;
//            }
//        }
//    }

//    void deleteInputConnection(Connection * c) {
//        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
//            if (m_widget->getInternalWidgets()[i] == c->getInputDataWidget()) {
//                m_widget->getInternalWidgets()[i]->delInputConnection(c);
//                update();
//                return;
//            }
//        }
//    }

//    void deleteOutputConnection(Connection * c) {
//        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
//            if (m_widget->getInternalWidgets()[i] == c->getOutputDataWidget()) {
//                m_widget->getInternalWidgets()[i]->delOutputConnection(c);
//                update();
//                return;
//            }
//        }
//    }

    void updateConnections() {
        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
            if (!m_widget->getInternalWidgets()[i]->isVisible()) continue;

            QPointF inP = mapToScene(getLocalInPortPosition(m_widget->getInternalWidgets()[i]->y()));
            QPointF outP = mapToScene(getLocalOutPortPosition(m_widget->getInternalWidgets()[i]->y()));

            m_widget->getInternalWidgets()[i]->setGlobalInPortPosition(inP);
            m_widget->getInternalWidgets()[i]->setGlobalOutPortPosition(outP);
        }
    }

    GraphDataWidget * getDataWidget(core::objectmodel::BaseData * data) {
        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
            if (m_widget->getInternalWidgets()[i]->getData() == data)
                return m_widget->getInternalWidgets()[i];
        }
        return NULL;
    }

    sofa::core::objectmodel::BaseObject * getObject() {
        return m_object.get();
    }

    void getInConnections(std::set<Connection*> & clists) {
        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
            clists.insert(m_widget->getInternalWidgets()[i]->getInConnections().cbegin(),
                          m_widget->getInternalWidgets()[i]->getInConnections().cend());
        }
    }

    void getOutConnections(std::set<Connection*> & clists) {
        for (unsigned i=0;i<m_widget->getInternalWidgets().size();i++) {
            clists.insert(m_widget->getInternalWidgets()[i]->getOutConnections().cbegin(),
                          m_widget->getInternalWidgets()[i]->getOutConnections().cend());
        }
    }

private:
    const FlowScene & m_scene;
    sofa::core::objectmodel::BaseObject::SPtr m_object;
    double m_width;
    double m_height;
    bool m_moving;
    bool m_resizing;
    QPointF m_clickPos;

    InternalDataWidget * m_widget;

    FlowData m_flowData;

    // either nullptr or owned by parent QGraphicsItem
    QGraphicsProxyWidget * m_proxyWidget;

    FlowListener * m_listener;
};

}

}
