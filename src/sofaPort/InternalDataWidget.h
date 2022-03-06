#pragma once

#include <memory>
#include <QtWidgets/QGraphicsObject>
#include <QtCore/QObject>
#include <QGraphicsProxyWidget>
#include <QLabel>
#include <sofa/core/objectmodel/BaseObject.h>
#include <QCheckBox>
#include <QDialog>
#include <QVBoxLayout>
#include <QGroupBox>
#include <sofa/gui/qt/DataWidget.h>
#include <sofaPort/StyleCollection.h>
#include <sofaPort/Connection.h>

namespace sofa {

namespace sofaPort {

enum DataStatus { HIDDEN, EXPORTED, VISIBLE};

class QDataWidget : public QGroupBox, public GraphDataWidget  {
    Q_OBJECT
public :

    QDataWidget(sofa::core::objectmodel::BaseData * data,QWidget * parent)
    : QGroupBox(data->getName().c_str(),parent)
    , m_data(data) {
        setLayout(new QVBoxLayout);
        setPalette(Qt::transparent);
        layout()->setAlignment(Qt::AlignCenter);
        m_widget = NULL;
//        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
        setMinimumHeight(0);
        setVisible(false);
//        setStyleSheet("QGroupBox::title { border: 0px ; border-radius: 0px; padding: 0px 0px 0px 0px; margin = 0px 0px 0px 0px } QGroupBox { border: 0px ; border-radius: 0px; padding: 0px 0px 0px 0px;} ");
//        setCheckable(true);
    }

//    virtual ~QDataWidget() {
//        std::cout << "Delete QDataWidget " << m_data->getName() << std::endl;
//    }

    void setStatus(DataStatus status) {
        if (status == HIDDEN) {
            setVisible(false);
            if (m_widget != NULL) {
                layout()->removeWidget(m_widget);
                delete m_widget;
                m_widget = NULL;
            }
            setMinimumHeight(0);
        } else if (status == EXPORTED) {
            setVisible(true);
            if (m_widget != NULL) {
                layout()->removeWidget(m_widget);
                delete m_widget;
                m_widget = NULL;
            }
            setMinimumHeight(ComponentStyle::ConnectionPointDiameter*2.0);
        } else if (status == VISIBLE) {
            setVisible(true);
            if (m_widget == NULL) {
                sofa::gui::qt::DataWidget::CreatorArgument arg;
                arg.name = m_data->getWidget();
                arg.data = m_data;
                arg.parent = this;
                arg.readOnly = false;
                m_widget = sofa::gui::qt::DataWidgetFactory::getInstance()->createAnyObject(arg);

                if (m_widget) {
                    connect(m_widget,&sofa::gui::qt::DataWidget::WidgetDirty, [&](bool b){
                        if (! b) return; // !b is to update the widget (not the value)
                        m_widget->updateDataValue();
//                        std::set<GraphDataWidget*> visited;
//                        updateWidget(visited);
                    });

                    layout()->addWidget(m_widget);

                    setMinimumHeight(ComponentStyle::ConnectionPointDiameter*2.0+m_widget->height()*1.5);
                }
            }
        }

        for (auto it = m_inputConnections.cbegin();it!=m_inputConnections.cend();it++) (*it)->updateVisibility();
        for (auto it = m_outputConnections.cbegin();it!=m_outputConnections.cend();it++) (*it)->updateVisibility();
    }

    void updateWidgetFromData() {
        if (m_widget== NULL) return;
        if (! m_widget->isVisible()) return;
        if (m_widget->hasFocus()) return;

//        m_widget->setData(m_data);
        m_widget->update();
    }

    void paintEvent(QPaintEvent * ev) override {
        updateWidgetFromData();
        QGroupBox::paintEvent(ev);
    }

//    void updateWidget(std::set<GraphDataWidget*> & visited) override {
//        if (visited.find(this) != visited.end()) return;
//        visited.insert(this);

//        updateWidgetFromData();

//        for (auto it = m_outputConnections.cbegin();it!=m_outputConnections.cend();it++) {
//            (*it)->getInputDataWidget()->updateWidget(visited);
//        }
//    }

    sofa::core::objectmodel::BaseData * getData() override {
        return m_data;
    }

    void addInputConnection(Connection * c) override {
        m_inputConnections.insert(c);

//        std::set<GraphDataWidget*> visited;
//        updateWidget(visited);

        c->updateVisibility();
    }

    void addOutputConnection(Connection * c) override {
        m_outputConnections.insert(c);

        c->updateVisibility();
    }

    void delInputConnection(Connection * c) override {
        m_inputConnections.erase(c);
    }

    void delOutputConnection(Connection * c) override {
        m_outputConnections.erase(c);
    }

    QPointF getInPos() override {
        return m_globalInputPos;
    }

    QPointF getOutPos() override {
        return m_globalOutputPos;
    }

    bool hidden() override {
        return ! isVisible();
    }

    void setGlobalInPortPosition(QPointF p) {
        m_globalInputPos = p;
        for (auto it = m_inputConnections.cbegin();it!=m_inputConnections.cend();it++) (*it)->update();
    }

    void setGlobalOutPortPosition(QPointF p) {
        m_globalOutputPos = p;
        for (auto it = m_outputConnections.cbegin();it!=m_outputConnections.cend();it++) (*it)->update();
    }

    const std::set<Connection * > & getInConnections() {
        return m_inputConnections;
    }

    const std::set<Connection * > & getOutConnections() {
        return m_outputConnections;
    }

private:
    QPointF m_globalInputPos,m_globalOutputPos;
    sofa::core::objectmodel::BaseData * m_data;
    sofa::gui::qt::DataWidget * m_widget;
    std::set<Connection * > m_inputConnections;
    std::set<Connection * > m_outputConnections;
};

class InternalDataWidget : public QWidget {
    Q_OBJECT
public:
    InternalDataWidget(sofa::core::objectmodel::BaseObject::SPtr obj) {
        setLayout(new QVBoxLayout);
        setPalette(Qt::transparent);
        setVisible(true);
//        setSizePolicy(QSizePolicy::Minimum,QSizePolicy::Minimum);
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

        for (auto itdata = obj->getDataFields().cbegin(); itdata != obj->getDataFields().end(); ++itdata) {
            sofa::core::objectmodel::BaseData * data = *itdata;

            QDataWidget * datawidget = new QDataWidget(data,this);
            m_datawidget.push_back(datawidget);
            layout()->addWidget(datawidget);
        }
    }

    void dataStatusChanged(const std::string & name, DataStatus status) {
        for (unsigned i=0;i<m_datawidget.size();i++) {
            if (m_datawidget[i]->getData()->getName() == name) {
                m_datawidget[i]->setStatus(status);
                return;
            }
        }
    }

    sofa::core::objectmodel::BaseData * getDataAt(int x, int y) {
        if (QDataWidget * w = dynamic_cast<QDataWidget *>(childAt(x,y))) {
            if (w->isVisible()) return w->getData();
        }
        return NULL;
    }

    const std::vector<QDataWidget *> & getInternalWidgets() {
        return m_datawidget;
    }

    void resizeEvent(QResizeEvent* event) override {
        QWidget::resizeEvent(event);
        emit resizeInternalWidget(event->size().width(),event->size().height());
    }

private:
    std::vector<QDataWidget *> m_datawidget;


signals:
    void resizeInternalWidget(int w,int h);
};

}

}
