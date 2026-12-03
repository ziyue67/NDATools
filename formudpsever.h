#ifndef FORMUDPSEVER_H
#define FORMUDPSEVER_H

//Qt核心模块提供基础窗口的控件功能
#include <QWidget>
#include <QUdpSocket>
#include <QHostAddress>
#include <QNetworkInterface>

//工具模块  提供日期 时间 消息框 配置管理等功能
#include <QDateTime>
#include <QMessageBox>
#include <QSettings>
#include <QListWidget>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QCloseEvent>
#include <QStandardPaths>

//自定义文件 提供错误输入 和输入验证
#include "errorhandler.h"
#include <inputvaildator.h>

namespace Ui {
class FormUDPSever;
}

class FormUDPSever : public QWidget
{
    Q_OBJECT

public:
    explicit FormUDPSever(QWidget *parent = nullptr);
    ~FormUDPSever();

private slots:
    // 启动/停止服务器按钮点击事件：切换UDP服务器的监听状态

    void on_pushButton_UDpServerStart_clicked();
    // 关闭按钮点击事件：保存日志并退出应用程序
    void on_pushButton_UDPServerClose_clicked();
    // 发送测试消息按钮点击事件：向最近连接的客户端发送测试消息
    void on_pushButton_TCPSeverSendMsg_clicked();

    // 读取并处理收到的数据报：当UDP套接字有数据可读时自动调用
    void updSeverReadPendingDatagrams();
    // 追加日志项到列表：将消息或状态信息追加到日志列表控件
    void udpServerAppendStrItem(int type, const QString& strData, bool clear);

private:
    Ui::FormUDPSever* ui;
    // UDP客户端套接字指针：指向用于UDP网络通信的QUdpSocket对象
    QUdpSocket* udpServerSocket;

    // 最近连接的客户端地址
    QHostAddress m_lastClientAddress;

    // 最近收到数据的客户端端口：存储最后一次接收数据报的客户端端口
    quint16 m_lastClientPort = 0;

    // 服务器运行状态标志：指示UDP服务器是否正在运行
    bool serverRunning = false;

    // 裁剪日志行，避免控件过大，默认保留1000行，每次删除200行)
    void trimLog(int keepRows = 1000, int trimStep = 200);

    // 窗口关闭事件处理函数：当窗口关闭时自动调用，保存日志并接受关闭
    void closeEvent(QCloseEvent* event)override;
public:
    //保存日志文本到文本文件：把日志控件的内容追加写入日志文件
    void saveListWidgetToFIle(QListWidget *listWidget);

    //保存日志函数：在窗口关闭之前将日志列表保存到文件
    void saveLog();
};

#endif // FORMUDPSEVER_H
