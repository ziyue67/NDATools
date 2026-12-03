#ifndef FORMUDPLINET_H
#define FORMUDPLINET_H

#ifdef _MSC_VER
#pragma execution_character_set("utf-8")     // MSCV下确保源文件按 UTF-8解析
#endif

// Qt核心模块：提供基础窗口和控件功能
#include <QWidget>              // 包含Qt窗口基类，提供窗口和控件的基础功能
#include <QUdpSocket>
#include <QHostAddress>
#include <QNetworkInterface>
#include <QTimer>
// Qt工具模块：提供日期时间、消息框、配置管理等功能
#include <QDateTime>
#include <QMessageBox>
#include <QSettings>
#include <QPlainTextEdit>
#include <QFile>
#include <QTextStream>
#include <QCloseEvent>
#include <QStandardPaths>
#include <QTextCursor>
#include <QDir>
// 项目自定义头文件：提供错误处理和输入验证功能
#include "errorhandler.h"
#include "inputvaildator.h"
#include "network.h"

namespace Ui {
class FormUDPLinet;
}

class FormUDPLinet : public QWidget
{
    Q_OBJECT

public:
    explicit FormUDPLinet(QWidget *parent = nullptr);
    ~FormUDPLinet();

private slots:

    void on_pushButton_TCPClinetSendMsg_clicked();

    void on_pushButton_TDPClinetConnect_clicked();

    void on_pushButton_UDPClinetDiscoonect_clicked();

    void on_pushButton_UDPClinetClose_clicked();
    void on_checkBox_UDPClientAutoTseting_clicked();

private:
    Ui::FormUDPLinet* ui;
	bool socketReady = false;  // 套接字就绪标志

	void trimLog(int keepBlocks = 1000, int trimStep = 200); // 日志裁剪函数，保留指定行数，裁剪指定步长

	void closeEvent(QCloseEvent* event) override; // 窗口关闭事件，保存日志并接受关闭
    Network NetworkClient;                              // 网络通信核心对象，封装socket行为
    void enableCommunicationControls(bool enable); // IP合法性校验（保留旧接口）

    QTimer* autoTestTimer = nullptr;   // UDP 自动测试定时器
    void startAutoTest();              // 对应 Network::StartTimerOutFunc
    void stopAutoTest();               // 对应 Network::StopTimerOutFunc

    bool connected = false;
public:
    // 将指定QPlainTextEdit的全部记录只在到应用数据目录下，追加模式，UTF-8

	void savePlainTextEditToFile(QPlainTextEdit* plainTextEdit); // 将指定QPlainTextEdit的全部记录保存到应用数据目录下，追加模式，UTF-8
    // 保存当前界面日志到文件
    void saveLog();

    // UDP客户端套接字指针，初始化为nullptr
    QUdpSocket* UDPClientSocket = nullptr;
    // 发送目标地址缓存，可选用途
    QHostAddress UDPClientHostAddress;

public Q_SLOTS:
    // 读取服务器返回的数据报并加载到日志框，由readyRead信号触发
    void ReadServerDatagramFunc();
};



#endif // FORMUDPLINET_H
