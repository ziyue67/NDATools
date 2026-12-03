#include "mainwindow.h"

#include <QApplication>
#include <QSettings>
int main(int argc, char *argv[])
{
    // 在创建QApplication之前设置DPI属性，确保在不同分辨率下界面不变形
    // 这些设置必须在QApplication创建之前调用才有效
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // Qt5: 启用高DPI缩放，让Qt自动处理高DPI显示器
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling, true);
    // Qt5: 启用高DPI位图支持，确保图标在高DPI显示器上清晰显示
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps, true);
#endif

    QApplication a(argc, argv);


    QSettings::setDefaultFormat(QSettings::InvalidFormat);

    MainWindow w;
    w.show();
    return QApplication::exec();
}
