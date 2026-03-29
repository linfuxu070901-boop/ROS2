#include <QApplication>
#include "qt_ctrl.hpp"
#include "moc_qt_ctrl.cpp"
int main(int argc, char *argv[])
{
    // Qt应用程序入口
    QApplication app(argc, argv);
    // 创建窗口
    Qt_Ctrl window;
    // 显示窗口
    window.show();
    // 运行Qt事件循环
    return app.exec();
}


