#ifndef FORMTCPCLINET_H
#define FORMTCPCLINET_H

#include <QMessageBox>          // 弹窗提示
#include <QRegularExpression>   // 正则校验
#include <QString>              // 文本处理
#include <QDateTime>            // 时间戳
#include <QSettings>            // 持久化最近配置
#include <QTextCursor>          // 文本光标
#include <QPlainTextEdit>       // 纯文本编辑框
#include <QFile>                // 文件操作
#include <QTextStream>          // 文本流
#include <QCloseEvent>          // 关闭事件

#include <QStandardPaths>       // 获取配置文件目录
#include <QDir>                 // 目录操作

#include "network.h"            // 自定义网络通信封装（连接/发收）
#include "errorhandler.h"       // 统一错误处理/提示
#include "inputvaildator.h"    // 输入校验工具（IP 端口等）
#include <QNetworkInterface>
namespace Ui {
class FormTCPClinet;
}

class FormTCPClinet : public QWidget
{
    Q_OBJECT

public:
    explicit FormTCPClinet(QWidget *parent = nullptr);
    ~FormTCPClinet();

private slots:
    // 发送连接：验证IP/端口，保存最近配置并请示连接
    void on_pushButton_TCPClinetConnect_clicked();

    // 断开连接：关闭socket并重置UI
    void on_pushButton_TCPClinetDiscoonect_clicked();

    // 关闭窗口 退出程序
    void on_pushButton_TCPClinetClose_clicked();

    // 发送消息：需要已经连接且输入非空
    void on_pushButton_TCPClinetSendMsg_clicked();

    void on_checkBox_TCPClientAutoTseting_clicked();

private:
    Ui::FormTCPClinet *ui;

	Network NetworkClient; // TCP客户端通信封装对象
	bool connected = false;                               // 当前连接状态标记
	void trimlog(int keepBolcks = 1000, int trimStep = 20); // 日志裁剪：保留行数/超限删除步长
    bool CheckIPAddrIsVaild(QString strIpAddress);
	void enableCommunicationControls(bool enable); // IP合法性校验（保留旧接口）
	void closeEvent(QCloseEvent* event) override; // 窗口关闭事件，保存日志并接受关闭
public:
	void savePlainTextEditToFile(QPlainTextEdit* planTextEdit); // 保存日志文本到文件
	void saveLog(); // 保存日志

};

#endif // FORMTCPCLINET_H
