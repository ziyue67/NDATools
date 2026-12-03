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

// Qt工具模块：提供日期时间、消息框、配置管理等功能
#include <QDateTime>
#include <QMessageBox>
#include <QSettings>
#include <QPlainTextEdit>
#include <QFile>
#include <QTextStream>
#include <QCloseEvent>
#include <QStandardPaths>
#include <QDir>

// 项目自定义头文件：提供错误处理和输入验证功能
#include "errorhandler.h"
#include "inputvaildator.h"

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

private:
    Ui::FormUDPLinet *ui;

};



#endif // FORMUDPLINET_H
