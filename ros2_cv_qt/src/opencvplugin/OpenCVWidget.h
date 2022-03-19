#pragma once


#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QApplication>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QMenuBar>
#include <QTimer>
#include <QLabel>
#include <QMouseEvent>
#include <QSlider>
#include <QGroupBox>
#include <QRadioButton>
#include <sofa/type/fixed_array.h>
#include <memory>
#include <opencvplugin/BaseOpenCVData.h>
#include <sofa/gui/qt/DataWidget.h>

namespace sofa {

namespace opencvplugin {

class QImageWidget : public QLabel {
    Q_OBJECT
public:

    typedef Data<ImageData> MyData;

    QImageWidget(sofa::gui::qt::DataWidget * parent,const MyData& /*data*/) : QLabel(parent) {
        QLabel::setScaledContents(true);
        setSizePolicy( QSizePolicy::MinimumExpanding,QSizePolicy::Expanding);
    }

    void readFromData(const MyData& data) {
        const cv::Mat & data_img = data.getValue().getImage();

        if (data_img.cols*data_img.rows == 0) return;

        QImage::Format format;
        if (data_img.channels() == 1) format = QImage::Format_Grayscale8;
        else if (data_img.channels() == 3) format = QImage::Format_RGB888;
        else if (data_img.channels() == 4) format = QImage::Format_RGBA8888;
        else format = QImage::Format_ARGB32;

        cv::Mat img;
        data_img.copyTo(img); // need a copy because the pixam modify the data

        QPixmap p;
        p.convertFromImage(QImage (img.data,
                                img.cols,
                                img.rows,
                                format).rgbSwapped());

        setPixmap(p);
    }

    void writeToData(MyData& /*d*/) {}

};

template<int C>
class QTrackBarWidget : public QWidget {
//    Q_OBJECT //Cannot declare a Q_OBJECT as the object is template
public:
    typedef Data<TTrackBar<C> > MyData;

    QTrackBarWidget(sofa::gui::qt::DataWidget * parent,const MyData & /*data*/) : QWidget(parent) {
        setLayout(new QHBoxLayout(this));
        for (unsigned i=0;i<C;i++) {
            QWidget * slidersNamed = new QWidget(this);
            slidersNamed->setLayout(new QVBoxLayout());

            QLabel * label = new QLabel(QString::number(i), slidersNamed);
            label->setAlignment(Qt::AlignHCenter);
            slidersNamed->layout()->addWidget(label);
            m_labels.push_back(label);

            QSlider * slider = new QSlider( Qt::Horizontal, this);
            slider->setTickInterval(1);
            slider->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
//            QObject::connect(slider , &QSlider::valueChanged, parent, &sofa::gui::qt::DataWidget::setWidgetDirty);
            QObject::connect(slider , &QSlider::sliderReleased, parent, &sofa::gui::qt::DataWidget::setWidgetDirty);

            m_slider.push_back(slider);
            slidersNamed->layout()->addWidget(slider);

            layout()->addWidget(slidersNamed);
        }
    }

    void readFromData(const MyData & data) {
        const TTrackBar<C> & t = data.getValue();

        for (unsigned i=0;i<C;i++) {
            m_labels[i]->setText(QString::number(t[i]));

            double ntics = t.max() * t.interval() - t.min();

            double val = ntics * (t[i] - t.min()) / (t.max() - t.min());

            m_slider[i]->setRange(0,ntics);
            m_slider[i]->setSliderPosition(val);
        }
    }

    void writeToData(MyData & data) {
        TTrackBar<C> & t = *data.beginEdit();
        for (unsigned i=0;i<C;i++) {
            double v = m_slider[i]->value();

            double ntics = t.max() * t.interval() - t.min();
            double val = ((double)v/ntics) * (t.max() - t.min()) + t.min();
            t.setVal(i,val);

            m_labels[i]->setText(QString::number(t[i]));
        }

        data.endEdit();
    }

private:
    std::vector<QLabel * > m_labels;
    std::vector<QSlider * > m_slider;
};


} // namespace opencvplugin

} // namespace sofa

