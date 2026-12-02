#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

#if QT_VERSION <QT_VERSION_CHECK(6,0,0)
QApplication::setAttribute(Qt::AA_EnableHighDpiScaling, false); //启用高分辨率缩放
QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps, true); //启用高分辨率图标
#endif
//窗口关闭事件保存 所有子窗口的日志
void MainWindow::closeEvent(QCloseEvent* event)
{
    // 保存TCP服务器日志
    if(ui->tab_TCPServer){
        ui->tab_TCPServer->saveLog();
    }
    if(ui->tab_TCPCLinet){
        ui->tab_TCPCLinet->saveLog();
    }

    // if(ui->tab_UDPServer){
    //     ui->tab_UDPServer->saveLog();
    // }
    // if(ui->tab_UDPClinet){
    //     ui->tab_UDPClinet->saveLog();
    // }
        
}
