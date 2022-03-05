#include <sofaPort/FlowView.h>
#include <QMainWindow>
#include <QApplication>

int main(int argc,char ** argv) {
    QApplication app(argc, argv);
    QCoreApplication::setApplicationName("ros2_cv");

    QMainWindow mainWin;
    mainWin.showNormal();


    sofa::sofaPort::FlowScene scene;
    sofa::sofaPort::FlowView view(scene,&mainWin);

    mainWin.setCentralWidget(&view);
    return app.exec();
}
