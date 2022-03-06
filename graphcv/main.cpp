#include <sofaPort/FlowView.h>
#include <QMainWindow>
#include <QApplication>





//class FlowSceneWidget : public QWidget {
//    Q_OBJECT
//public:

//    typedef Data<FlowScene> MyData;

//    FlowSceneWidget(sofa::gui::qt::DataWidget * parent, const MyData & data)
//    : QWidget(parent)
//    , m_data(data.getValue()) {
//        m_textEdit = new QLineEdit(this);
//        m_textEdit->setText(m_data.getPath().c_str());
////        m_textEdit->setMinimumWidth(600);
//        //m_textEdit->setSizePolicy( QSizePolicy::Expanding,QSizePolicy::Expanding);
//        connect(m_textEdit, &QLineEdit::textChanged, [&](const QString &text) { m_data.setPath(text.toStdString()); });

//        QAction * saveAction = new QAction(QStringLiteral("Save"), this);
//        saveAction->setShortcut(QKeySequence(tr("Ctrl+s", "Save")));
//        connect(saveAction, &QAction::triggered, this, &FlowSceneWidget::save);
//        addAction(saveAction);

//        QAction * loadAction = new QAction(QStringLiteral("Load"), this);
//        loadAction->setShortcut(QKeySequence(tr("Ctrl+l", "Load")));
//        connect(loadAction, &QAction::triggered, this, &FlowSceneWidget::load);
//        addAction(loadAction);


//        m_menubar = new QMenuBar(this);
//        m_menubar->addAction(saveAction);
//        m_menubar->addAction(loadAction);
//        m_menubar->setCornerWidget(m_textEdit,Qt::TopLeftCorner);
////        m_menubar->setCornerWidget(m_textEdit);
//        m_menubar->adjustSize();

//        m_view = new FlowView(m_data,this);


//        this->setLayout(new QVBoxLayout ());
//        this->layout()->addWidget(m_menubar);
////        this->layout()->addWidget(textEdit);
//        this->layout()->addWidget(m_view);



////        setMinimumHeight(800);
////        setSizePolicy( QSizePolicy::Expanding,QSizePolicy::Expanding);
////        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
////        setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

////        setScrollBarPolicy(Qt::Vertical, Qt::ScrollBarAlwaysOff);
////        setScrollBarPolicy(Qt::Horizontal, Qt::ScrollBarAlwaysOff);
//    }

//    void readFromData(const MyData& /*scene*/) {}

//    void writeToData(MyData& /*scene*/) {}

//    void doLoad(std::string filename) const {
//        QFile file(filename.c_str());
//        if (!file.open(QIODevice::ReadOnly)) {
//            std::cerr << "Cannot open file " << filename << std::endl;
//            return;
//        }

//        m_data.loadFromMemory(file.readAll());
//    }

//    void doSave(std::string filename) const {
//        QFile file(filename.c_str());
//        if (! file.open(QIODevice::WriteOnly)) {
//            std::cerr << "Cannot open file " << filename << std::endl;
//            return;
//        }
//        file.write(m_data.saveToMemory());
//    }

//    void load() {
//        if(! m_data.getPath().empty()) doLoad(m_data.getPath());
//        else {
//            QString fileName = QFileDialog::getSaveFileName(nullptr,
//                                             "Open Scene",
//                                             QDir::homePath(),
//                                             "Scene Files (*.scn)");


//            doLoad(fileName.toStdString());
//        }
//    }

//    void save() {
//        if (! m_data.getPath().empty()) doSave(m_data.getPath());
//        else {
//            QString fileName = QFileDialog::getSaveFileName(nullptr,
//                                             "Open Scene",
//                                             QDir::homePath(),
//                                             "Scene Files (*.scn)");


//            doSave(fileName.toStdString());
//        }
//    }

////    void resizeEvent(QResizeEvent* event) override {
////        QWidget::resizeEvent(event);
//////        std::cout << "Resize : " << event->size().width() << " " << event->size().height() << std::endl;
////////        m_textEdit->setFixedWidth(this->width() / 2.0);
////////        m_view->setMaximumSize(event->size().width(),event->size().height()/2.0);

////////        m_view->setMaximumHeight(event->size().height()-10);
////        adjustSize();
////        m_textEdit->adjustSize();
////        m_menubar->adjustSize();
////        m_view->adjustSize();
////    }

//private:
//    const FlowScene & m_data;
//    FlowView * m_view;
//    QLineEdit * m_textEdit;
//    QMenuBar * m_menubar;
//};


int main(int argc,char ** argv) {
    QApplication app(argc, argv);
    QCoreApplication::setApplicationName("ros2_cv");

    QMainWindow mainWin;
    mainWin.showNormal();

    sofa::sofaPort::FlowView view(&mainWin);

    mainWin.setCentralWidget(&view);
    return app.exec();
}
