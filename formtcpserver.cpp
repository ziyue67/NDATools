#include "formtcpserver.h"
#include "ui_formtcpserver.h"

FormTCPServer::FormTCPServer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormTCPServer)
{
    ui->setupUi(this);
}

FormTCPServer::~FormTCPServer()
{
    delete ui;
}

void FormTCPServer::on_pushButton_TCPServerStart_clicked()
{

}


void FormTCPServer::on_pushButton_TCPSeverStop_clicked()
{

}


void FormTCPServer::on_pushButton_TCPServerClose_clicked()
{

}


void FormTCPServer::on_pushButton_TCPSeverSendMsg_clicked()
{

}


//检验ip 字符串是否合法
bool FormTCPServer::CheckIPAddrIsVaild(QString strIpAddress) {

}
//将列表控件内部保存到文件 （追加或者覆盖由实现决定)
void FormTCPServer::savelListWdigetToFile(QListWidget* listWidget) {

}
//窗口关闭事件 保存日志 清理资源
void FormTCPServer::closeEvent(QCloseEvent* event)  {

}
//处理新客户端连接 记录并更新列表
void FormTCPServer::TcpServerConnectedFunc() {

}
//处理客户端断开清理列表UI状态
void FormTCPServer::ClientDisconnectedFunc() {

}
//读取所有克用数据并技术 展示日志
void FormTCPServer::ReadAllDataFunc() {

}