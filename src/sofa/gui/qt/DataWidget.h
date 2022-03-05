#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <sofa/core/objectmodel/BaseData.h>
#include <sofa/helper/Factory.inl>

namespace sofa {

namespace gui {

namespace qt {

class DataWidget : public QWidget, public sofa::core::objectmodel::DDGNode {
    Q_OBJECT
public:

    struct CreatorArgument {
        std::string name;
        core::objectmodel::BaseData* data;
        QWidget * parent;
        bool readOnly;
    };

    DataWidget(QWidget * parent,const char* name,core::objectmodel::BaseData * d)
    : QWidget(parent) {
        m_dirty = false;
        d->addOutput(this);
    }

    virtual void update() {
        readFromData();
    }

    template<class T>
    static T* create(T*, const CreatorArgument& arg) {
        typename T::MyData* data = dynamic_cast<typename T::MyData*>(arg.data);
        if(!data) return NULL;

        T* instance = new T(arg.parent, arg.name.c_str(), data);

        if ( !instance->createWidgets() ) {
            delete instance;
            instance = NULL;
        }

        if (instance) instance->setDataReadOnly(arg.readOnly);

        return instance;
    }

    static DataWidget* create(const CreatorArgument& arg);

    core::objectmodel::Base * getOwner() const {
        return m_data->getOwner();
    }

    virtual void readFromData() {}

    virtual void writeToData() {}

protected:
    core::objectmodel::BaseData * m_data;
    bool m_dirty;

public slots:
    void updateDataValue() {
        if (m_dirty) writeToData();
        m_dirty = false;
    }

    void updateWidgetValue() {
        readFromData();
    }

    void setWidgetDirty() {
        m_dirty = true;
        emit dataModified();
    }

    void WidgetDirty(bool b) {
        m_dirty = b;
        if (m_dirty) emit dataModified();
    }

signals:
    void dataModified();

};

typedef sofa::helper::Factory<std::string, DataWidget, DataWidget::CreatorArgument> DataWidgetFactory;

}

}

}
