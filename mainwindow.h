#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "formtcpserver.h"
#include "formtcpclinet.h"
#include "formudpsever.h"
#include "formudplinet.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
protected:
    //窗口关闭事件保存 所有子窗口的日志
    void closeEvent(QCloseEvent *event) override;
};
#endif // MAINWINDOW_H
