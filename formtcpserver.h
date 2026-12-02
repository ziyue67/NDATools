#ifndef FORMTCPCSERVER_H
#define FORMTCPCSERVER_H

#include <QWidget>
#include <QTcpServer>   //tcp服务器
#include <QTcpSocket> //tcp客户端套接字
#include <QNetworkInterface>  //网络接口信息可用于本级ip
#include <QDateTime>   //时间戳 用于日志
#include <QMessageBox>   //用户提示
#include <QFile>   //文件保存
#include <QTextStream>  //文本流写文件
#include <QListWidget> //日志列表控件
#include <QColor>  //日志文件颜色
#include <QCloseEvent> //窗口关闭事件
#include <QSettings> //配置文件 持久化配置文件 IP/端口
#include "errorhandler.h"   //导入自定义 错误处理的弹窗
#include <QStandardPaths>
#include <QDir>
namespace Ui {
class FormTCPServer;
}

class FormTCPServer : public QWidget
{
    Q_OBJECT

public:
    explicit FormTCPServer(QWidget *parent = nullptr);
    ~FormTCPServer();

private slots:
    void on_pushButton_TCPServerStart_clicked();

    void on_pushButton_TCPSeverStop_clicked();

    void on_pushButton_TCPServerClose_clicked();

    void on_pushButton_TCPSeverSendMsg_clicked();

private:
    Ui::FormTCPServer *ui;
    QTcpServer *tcpSever=nullptr; //服务器监听实例
    QTcpSocket *tcpServerSocket=nullptr;//最近一次简历的socket 用于简单模式
    QList<QTcpSocket*>tcpSocketList;//活跃客户端列表
    bool severRunning=false; //当前是否在监听
    int receivedMessageCount=0;//已接受消息列表（累加)

    //在日志列表追求彩色行
    void appendColorLog(const QString &text,const QColor &color);
    //裁剪日志行 避免控件过大
    void trimLog(int keepRows=100,int trimStep=200);


public:
    //检验ip 字符串是否合法
    bool CheckIPAddrIsVaild(QString strIpAddress);
    //将列表控件内部保存到文件 （追加或者覆盖由实现决定)
    void savelListWdigetToFile(QListWidget *listWidget);

    void saveLog(); // 保存日志
    //窗口关闭事件 保存日志 清理资源
    void closeEvent(QCloseEvent *event) override;
public Q_SLOTS:
    //信号槽机制    槽函数Slot  外部调用
    //处理新客户端连接 记录并更新列表
    void TcpServerConnectedFunc();

    //处理客户端断开清理列表UI状态
    void ClientDisconnectedFunc();

    //读取所有克用数据并技术 展示日志
    void ReadAllDataFunc();



};

#endif // FORMTCPCSERVER_H
