#pragma once

#include <memory>
#include <iostream>
#include <QtCore/QObject>
#include <QVariant>
#include <memory>
#include <QtWidgets/QGraphicsObject>
#include <QStyleOptionGraphicsItem>
#include <sofaPort/StyleCollection.h>
#include <QPainter>
#include <sofa/core/objectmodel/BaseData.h>

namespace sofa {

namespace sofaPort {

enum PORT_TYPE {PORT_IN,PORT_OUT,PORT_INVALID};

class Connection;

class GraphDataWidget {
public:

    std::string getName() { return getData()->getName(); }

    virtual core::objectmodel::BaseData * getData() = 0;

//    virtual void updateWidget(std::set<GraphDataWidget*> & visited) = 0;

    virtual void addInputConnection(Connection * c) = 0;

    virtual void addOutputConnection(Connection * c) = 0;

    virtual void delInputConnection(Connection * c) = 0;

    virtual void delOutputConnection(Connection * c) = 0;

    virtual QPointF getInPos() = 0;

    virtual QPointF getOutPos() = 0;

    virtual bool hidden() = 0;

};

class Connection : public QGraphicsObject {
    Q_OBJECT

public:
    Connection(GraphDataWidget * din,GraphDataWidget * dout)
    : m_inputData(din)
    , m_outputData(dout) {
        setFlag(QGraphicsItem::ItemIsMovable, false);
        setFlag(QGraphicsItem::ItemIsFocusable, true);
        setFlag(QGraphicsItem::ItemIsSelectable, true);

        setZValue(-1.0);

        din->addInputConnection(this);
        dout->addOutputConnection(this);

        setVisible(true);
    }

//    virtual ~Connection() {
//        std::cout << "DELETE CONNECTION " << m_inputData->getData()->getName() << "(" << (long) m_inputData->getData() << ") and " << m_outputData->getData()->getName() << "(" << (long) m_outputData->getData() << ")" << std::endl;
//    }

    QRectF boundingRect() const override {
        return cubicPath().boundingRect();
    }

    QPainterPath cubicPath() const {
        QPointF src = m_inputData->getInPos();
        QPointF dst = m_outputData->getOutPos();

        double xDistance = src.x() - dst.x();
        //  double ratio1 = 0.5;

        double defaultOffset = 200;
        double minimumx = qMin(defaultOffset, std::abs(xDistance));
        minimumx = qMax(100.0, minimumx);
        //  if (xDistance<0) minimumx*=-1.0;

        //  double yDistance = source().y() - sink().y();
        //  double ratio2 = 0.125;

        //  double minimumy = qMin(defaultOffset, std::abs(yDistance));
        //  if (yDistance<0) minimumy*=-1.0;

        //  c1 = source();
        //  c2 = sink();

        QPointF c1=QPointF (src.x() - minimumx,src.y());
//        else c1=QPointF (src.x() + minimumx,src.y());

        QPointF c2=QPointF (dst.x() + minimumx,dst.y());
//        else c2=QPointF (dst.x() + minimumx,dst.y());

        // cubic spline
        QPainterPath cubic(src);
        cubic.cubicTo(c1,c2,dst);
//        cubic.lineTo(m_dst);

        return cubic;
    }

    void updateVisibility() {
        if (m_inputData->hidden() || m_outputData->hidden()) setVisible(false);
        else setVisible(true);

        update();
    }

    void paint(QPainter* painter,QStyleOptionGraphicsItem const* option, QWidget* /*widget*/ = 0) override {
        QPointF src = m_inputData->getInPos();
        QPointF dst = m_outputData->getOutPos();

//        std::cout << "In = " << src.x() << " " << src.y() << " OUT = " << dst.x() << " " << dst.y() << std::endl;

        painter->setClipRect(option->exposedRect);

        QColor normalColor   = ConnectionStyle::NormalColor;
        QColor selectedColor = ConnectionStyle::SelectedColor;

        QString id;

        normalColor   = ConnectionStyle::normalColor(id);
        selectedColor = normalColor.darker(200);

        double const lineWidth     = ConnectionStyle::LineWidth;
        double const pointDiameter = ConnectionStyle::PointDiameter;

    #if 0
        {
            QPointF const& source = geom.source();
            QPointF const& sink   = geom.sink();

            auto points = geom.pointsC1C2();

            painter->setPen(Qt::red);
            painter->setBrush(Qt::red);

            painter->drawLine(QLineF(source, points.first));
            painter->drawLine(QLineF(points.first, points.second));
            painter->drawLine(QLineF(points.second, sink));
            painter->drawEllipse(points.first, 3, 3);
            painter->drawEllipse(points.second, 3, 3);

            //    painter->setBrush(Qt::NoBrush);

            //    painter->drawPath(cubicPath(geom));
        }

        //  {
        //    painter->setPen(Qt::yellow);

        //    painter->drawRect(geom.boundingRect());
        //  }
    #endif

        QPainterPath cubic = cubicPath();

        bool const selected = isSelected();

        if (selected)
        {
            QPen p;

            p.setWidth(2 * lineWidth);
            p.setColor(ConnectionStyle::SelectedHaloColor);

            painter->setPen(p);
            painter->setBrush(Qt::NoBrush);

            // cubic spline

            painter->drawPath(cubic);
        } else {
            QPen p;

            p.setWidth(lineWidth);

            if (selected)
                p.setColor(selectedColor);
            else
                p.setColor(normalColor);

            painter->setPen(p);
            painter->setBrush(Qt::NoBrush);

            // cubic spline
            painter->drawPath(cubic);
        }

        painter->setPen(ConnectionStyle::ConstructionColor);
        painter->setBrush(ConnectionStyle::ConstructionColor);
        double const pointRadius = pointDiameter / 2.0;
        painter->drawEllipse(src, pointRadius, pointRadius);
        painter->drawEllipse(dst, pointRadius, pointRadius);

        //  if (hovered || selected) {
        //    //Drawing the validation message itself
        //    QString errorMsg  = connection.getComponent(graFE::PortType::LEFT)->getConnectionMessage(connection.getPortIndex(graFE::PortType::LEFT));;
        //    if (errorMsg.length() == 0) return;

        //    QFont f = painter->font();
        //    QFontMetrics metrics(f);
        ////    QRectF rect = metrics.boundingRect(errorMsg);

        //    QRectF bbox = geom.boundingRect();
        //    QRectF rect = metrics.boundingRect(bbox.toRect() , Qt::TextWordWrap, errorMsg);

        ////    QPointF center = (source + sink)*0.5;
        //    rect.moveCenter(bbox.center());
        ////    rect.

        ////    QRectF rect(top,bottom);

        //    painter->setPen(Qt::yellow);
        //    painter->drawRect(rect);

        //    painter->setFont(f);
        //    painter->setPen(Qt::blue);
        //  //  painter->drawText(position, errorMsg);
        //    painter->drawText(rect, Qt::AlignCenter, errorMsg.toStdString().c_str());

        //  }
    }

    GraphDataWidget * getInputDataWidget() {
        return m_inputData;
    }

    GraphDataWidget * getOutputDataWidget() {
        return m_outputData;
    }

private :
    GraphDataWidget * m_inputData;
    GraphDataWidget * m_outputData;
};

}

}
