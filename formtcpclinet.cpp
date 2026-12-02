#include "formtcpclinet.h"
#include "ui_formtcpclinet.h"
#include <QApplication>
// 构造函数：初始化UI、状态、样式并绑定信号
FormTCPClinet::FormTCPClinet(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormTCPClinet)
{
    ui->setupUi(this);

    // 设置IP下拉框为可编辑，允许手动输入IP地址
    ui->comboBox_TCPClinetIP->setEditable(true);

    //设置控件ui默认有些不能用
    ui->pushButton_TCPClinetDiscoonect->setEnabled(false);
    ui->pushButton_TCPClinetSendMsg->setEnabled(false);
    ui->plainTextEdit_TCPClientMsgList->setEnabled(false);
    ui->checkBox_TCPClientAutoTseting->setEnabled(false);
    ui->plainTextEdit_TCPClinetSendDate->setEnabled(false);
    ui->plainTextEdit_TCPClinetSendDate->setPlainText("Hello TCP Server.");

    //设置ui固定大小
    ui->groupBox->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ui->groupBox_2->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);

    ui->label->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ui->label_2->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ui->label_5->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);

    ui->comboBox_TCPClinetIP->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ui->spinBox_TCPClinetPort->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ui->checkBox_TCPClientAutoTseting->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);

    ui->pushButton_TCPClinetClose->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ui->pushButton_TCPClinetConnect->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ui->pushButton_TCPClinetDiscoonect->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ui->pushButton_TCPClinetSendMsg->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);

    ui->plainTextEdit_TCPClinetSendDate->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ui->plainTextEdit_TCPClientMsgList->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);

    // 应用统一浅色主题QSS


    setStyleSheet(
        "QWidget {"
        "  background-color: #F3F4F6;"
        "  color: #1F2933;"
        "}"
        "QGroupBox {"
        "  font-size: 14px;"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D0D7E2;"
        "  border-radius: 6px;"
        "  margin-top: 10px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  left: 10px;"
        "  padding: 0 4px;"
        "  background-color: #F3F4F6;"
        "  color: #111827;"
        "}"
        "QLabel {"
        "  font-size: 14px;"
        "  color: #374151;"
        "  background-color: transparent;"
        "}"
        "QPlainTextEdit {"
        "  font-size: 14px;"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D0D7E2;"
        "  border-radius: 4px;"
        "}"
        "QComboBox, QSpinBox {"
        "  font-size: 14px;"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D0D7E2;"
        "  border-radius: 4px;"
        "  padding: 2px 6px;"
        "}"
        "QCheckBox {"
        "  font-size: 14px;"
        "  color: #374151;"
        "}"
        "QPushButton {"
        "font-size: 14px;"
        "background-color: #2563EB;"
        "color: #FFFFFF;"
        "border-radius: 4px;"
        "padding: 4px 12px;"
        "border: none;"
        "}"
        "QPushButton:hover {"
        "background-color: #1D4ED8;"
        "}"
        "QPushButton:pressed {"
        "background-color: #1E40AF;"
        "}"
        "QPushButton:disabled {"
        "background-color: #CBD5F5;"
        "color: #6B7280;"
        "}"
    );


    {// 恢复最近一次连接的 IP/端口
        QSettings settings;  // 使用默认组织/应用存储
        qDebug() << "QSettings配置文件路径:" << settings.fileName(); // 输出配置文件路径
        const QString lastIP = settings.value("TCPClient/lastIp","127.0.0.1").toString();// 读取上次IP，默认回环
        const int lastPort = settings.value("TCPClient/lastPort", ui->spinBox_TCPClinetPort->value()).toInt(); // 读取上次端口，默认当前spinBox
        int index = ui->comboBox_TCPClinetIP->findText(lastIP);  // 查找下拉是否已有该IP
        if(index>=0){
            ui->comboBox_TCPClinetIP->setCurrentIndex(index);   // 如果存在则设置为当前选中
        }else{
            ui->comboBox_TCPClinetIP->setEditText(lastIP);  // 如果不存在则设置为编辑文本
        }
        if (lastPort >= ui->spinBox_TCPClinetPort->minimum() &&   // 确保端口在有效范围内
            lastPort <=ui->spinBox_TCPClinetPort->maximum()){
            ui->spinBox_TCPClinetPort->setValue(lastPort);  // 设置为上次端口
        }

    }

    connect(&NetworkClient,&Network::connectionEstablished,this,[this](){ // 绑定“连接成功”信号
        ui->pushButton_TCPClinetConnect->setEnabled(false);        // 禁用“连接”避免重复
        ui->pushButton_TCPClinetDiscoonect->setEnabled(true);      // 允许断开
        ui->pushButton_TCPClinetSendMsg->setEnabled(true);         // 允许发送
        ui->plainTextEdit_TCPClinetSendDate->setEnabled(true);     // 启用输入框
        ui->checkBox_TCPClientAutoTseting->setEnabled(true);       // 允许自动测试
        connected = true;                                          // 标记已连接

        QString strTemp = QString("[%1] 连接服务器成功")            // 生成成功日志
                              .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
        ui->plainTextEdit_TCPClientMsgList->appendPlainText(strTemp); // 追加日志（自动滚动到底部）

        trimlog();                                              // 防止日志过长

    });


    connect(&NetworkClient, &Network::connectionFailed, this, [this](const QString &errorString) { // 绑定“连接失败”信号
        ui->pushButton_TCPClinetConnect->setEnabled(true);         // 允许重新连接
        ui->pushButton_TCPClinetDiscoonect->setEnabled(false);     // 禁用断开
        ui->pushButton_TCPClinetSendMsg->setEnabled(false);        // 禁用发送
        ui->plainTextEdit_TCPClinetSendDate->setEnabled(false);    // 禁用输入框
        ui->checkBox_TCPClientAutoTseting->setEnabled(false);      // 禁用自动测试
        connected = false;                                         // 标记未连接

        QString strTemp = QString("[%1] 连接服务器失败: %2")        // 生成失败日志
                              .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"))
                              .arg(errorString);
        ui->plainTextEdit_TCPClientMsgList->appendPlainText(strTemp); // 追加日志（自动滚动到底部）

        trimlog();                                                 // 裁剪日志
    });                                   // 标记未连接

    connect(&NetworkClient, &Network::dataReceived, this, [this](const QString& data) { // 绑定"收到数据"信号
        // 性能优化：appendPlainText会自动移动到底部，不需要手动设置cursor
        QString strTemp = QString("\n[%1] 接收: %2")               // 拼接时间戳与内容
            .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"))
            .arg(data);
        ui->plainTextEdit_TCPClientMsgList->appendPlainText(strTemp); // 追加日志（自动滚动到底部）

        trimlog();                                          // 裁剪日志
        });

}
// 析构函数：释放UI，Network内部自管资源
FormTCPClinet::~FormTCPClinet()
{
    qDebug() << "FormTcpClient析构函数开始";


    try {
        if (ui) {
            delete ui;
            ui = nullptr;
        }
    }
    catch (const std::exception& e) {
        qWarning() << "FormTcpClient析构时发生异常：" << e.what();
    }
    catch (...) {
        qWarning() << "FormTcpClient析构时发生未知异常";
    }
}
// 发送连接：验证IP/端口，保存最近配置并请示连接
void FormTCPClinet::on_pushButton_TCPClinetConnect_clicked()
{
    try {
        if(!ui->pushButton_TCPClinetConnect->isEnabled()){    // 防止按钮被禁用时误触
            qDebug() << "Connection button is disabled, ignoring click";
            return;
        }
        connected=false;   // 重置连接状态，等待结果

        QString ipAddress=ui->comboBox_TCPClinetIP->currentText(); // 读取目标 IP
        int port=ui->spinBox_TCPClinetPort->value();   // 读取目标端口
        auto ipValidation=InputValidator::validatorNetworkAddress(ipAddress); // 校验 IP/主机名
        if(!ipValidation.isValid){
            HANDLE_ERROR(ErrorHandler::ValidationError,ErrorHandler::Warning,
                         ipValidation.errorMessage,this); // 弹警告
            ui->comboBox_TCPClinetIP->setFocus(); // 聚焦便于修改
            return;
        }
        auto portVaildation=InputValidator::validatorPort(port);
        if(!portVaildation.isValid){
            HANDLE_ERROR(ErrorHandler::ValidationError,ErrorHandler::Warning,
                         portVaildation.errorMessage,this); // 弹警告
            ui->spinBox_TCPClinetPort->setFocus(); // 聚焦便于修改
            return;
        }
        LOG_Info("TCP客户端",QString("尝试连接到 %1:%2").arg(ipAddress).arg(port)); // 记录连接意图

        {
            QSettings setting;  // 持久化最新IP/端口
            setting.setValue("TCPClient/lastIp", ipAddress);
            setting.setValue("TCPClient/lastPort", port);
            setting.sync(); // 立即同步到磁盘，确保数据保存
        }
        ui->pushButton_TCPClinetConnect->setEnabled(false);      // 禁用连接按钮
        ui->pushButton_TCPClinetDiscoonect->setEnabled(true);  // 允许断开

        NetworkClient.ClientConnectToServer(ipAddress, port);  // 发起连接

       QString strTemp = QString("[%1] 正在连接到 %2:%3...") .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"))
        .arg(ipAddress).arg(port);  // 追加"正在连接"日志
        ui->plainTextEdit_TCPClientMsgList->appendPlainText(strTemp);
    }
    catch(const std::exception &e){// 捕获标准异常
        LOG_ERROR("TCP客户端", QString("连接时发生异常: %1").arg(e.what()));
        HANDLE_ERROR(ErrorHandler::UnknownError,ErrorHandler::Critical,QString("连接时发生异常: %1").arg(e.what()),this);
        ui->pushButton_TCPClinetClose->setEnabled(true); // 恢复按钮状态
        ui->pushButton_TCPClinetDiscoonect->setEnabled(false);
    }
    catch(...){// 捕获未知异常
        LOG_ERROR("TCP客户端", "连接时发生未知异常");
        HANDLE_ERROR(ErrorHandler::UnknownError, ErrorHandler::Critical, "连接时发生未知异常", this);
        ui->pushButton_TCPClinetClose->setEnabled(true); // 恢复按钮状态
        ui->pushButton_TCPClinetDiscoonect->setEnabled(false);
    }


}

// 断开连接：关闭socket并重置UI
void FormTCPClinet::on_pushButton_TCPClinetDiscoonect_clicked()
{
    NetworkClient.DisconnectFormHost(); // 主动断开连接

    ui->pushButton_TCPClinetConnect->setEnabled(true); // 允许重新连接
    ui->pushButton_TCPClinetDiscoonect->setEnabled(false); // 禁用断开按钮
    ui->pushButton_TCPClinetSendMsg->setEnabled(false); // 禁用发送按钮
    ui->checkBox_TCPClientAutoTseting->setEnabled(false); // 禁用自动测试
    ui->plainTextEdit_TCPClinetSendDate->setEnabled(false); // 禁用输入框

    connected = false;   // 重置连接状态


    //记录更新日志 自动滚动到底部
    ui->plainTextEdit_TCPClientMsgList->appendPlainText("\n[Prompt:Disconnect from server]");
}

// 关闭窗口 退出程序
void FormTCPClinet::on_pushButton_TCPClinetClose_clicked()
{
    savePlainTextEditToFile(ui->plainTextEdit_TCPClientMsgList);  //退出前保存日志到文件
    QApplication::quit();  //触发应用退出
}

// 发送消息：需要已经连接且输入非空
void FormTCPClinet::on_pushButton_TCPClinetSendMsg_clicked()
{
    QString message = ui->plainTextEdit_TCPClinetSendDate->toPlainText().trimmed(); // 获取去空白的输入
    if (message.isEmpty()) {                                     // 校验非空
        HANDLE_ERROR(ErrorHandler::ValidationError, ErrorHandler::Warning, "发送内容不能为空！", this);
        return;
    }

    if (!connected) {                                            // 确认已连接
        HANDLE_ERROR(ErrorHandler::NetworkError, ErrorHandler::Warning, "未连接服务器，无法发送。", this);
        return;
    }

    NetworkClient.ClientSendMsgToServer(message);                // 发送消息

    QString timestamp = QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss"); // 时间戳
    QString logEntry = QString("\n[%1]\n客户端发送: %2").arg(timestamp, message);     // 发送日志
    ui->plainTextEdit_TCPClientMsgList->appendPlainText(logEntry);                   // 追加日志（自动滚动到底部）

    if (!NetworkClient.strTempData.isEmpty()) {                  // 如果底层有附加日志，继续追加
        ui->plainTextEdit_TCPClientMsgList->appendPlainText(NetworkClient.strTempData);
    }

    trimlog();  //裁剪日志
}

// 自动测试开关：勾选则启用定时发送，取消则恢复手动
void FormTCPClinet::on_checkBox_TCPClientAutoTseting_clicked()
{
    bool isAutoTesting = ui->checkBox_TCPClientAutoTseting->isChecked(); // 读取复选框状态
    if (isAutoTesting) {     // 开启自动测试
        if (!connected) {  // 必须已连接
            HANDLE_ERROR(ErrorHandler::NetworkError, ErrorHandler::Warning, "未连接服务器，无法开始自动测试。", this);
            ui->checkBox_TCPClientAutoTseting->setChecked(false);  // 回退勾选
            return;
        }
        // 从QPlainTextEdit控件获取文本消息
        QString mesage=ui->plainTextEdit_TCPClinetSendDate->toPlainText().trimmed();
        if(mesage.isEmpty()){
            HANDLE_ERROR(ErrorHandler::ValidationError, ErrorHandler::Warning, "发送内容不能为空，无法开始自动测试！", this);
            ui->checkBox_TCPClientAutoTseting->setChecked(false);  // 回退勾选
            return;
        }
        // 设置自动测试消息内容
        NetworkClient.setAutoTestMessage(mesage);
        NetworkClient.StartTimerOutFunc();  // 启动自动发送定时器
        ui->plainTextEdit_TCPClinetSendDate->setEnabled(false);// 禁用手动输入
        ui->pushButton_TCPClinetSendMsg->setEnabled(false);// 禁用手动发送
    }
    else {  // 关闭自动测试
        if (connected) {
            NetworkClient.StopTimerOutFunc(); //  停止定时器
            enableCommunicationControls(true);  // 重新启用手动交互
        }
    }

}
// 日志裁剪：保留行数/超限删除步长
void FormTCPClinet::trimlog(int keepBolcks, int trimStep)
{
    static const int kKeepDefault = 1000;                        // 默认保留block数
    static const int  KTrimDefault = 200;                         // 默认删除步长
    const int keep = keepBolcks > 0 ? keepBolcks : kKeepDefault; // 实际保留数
    const int step = trimStep > 0 ? trimStep : KTrimDefault;     // 实际步长

    auto doc = ui->plainTextEdit_TCPClientMsgList->document();   // 获取文档对象
    int blocks = doc->blockCount();               // 当前block数
    if (blocks <= keep + step)return;            // 未超阈值则返回
    int removeBlocks = blocks - keep;    // 需删除的block数
    QTextCursor cursor(doc);  // 创建光标
    cursor.movePosition(QTextCursor::Start);   // 移到开头
    for (int i = 0; i < removeBlocks; ++i) {    // 选取前N个block
        cursor.movePosition(QTextCursor::NextBlock, QTextCursor::KeepAnchor);  // 选中下一个block
    }
    cursor.removeSelectedText();  // 删除选中文本
    cursor.deleteChar();   // 删除残留换行符




}
// IP合法性校验（保留旧接口）
bool FormTCPClinet::CheckIPAddrIsVaild(QString strIpAddress)
{
    QRegularExpression ipRegex("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]?$");
    return ipRegex.match(strIpAddress).hasMatch(); // 匹配成功则合法
}
// IP合法性校验（保留旧接口）
void FormTCPClinet::enableCommunicationControls(bool enable)
{
    ui->pushButton_TCPClinetConnect->setEnabled(!enable);// 启用通信时禁用“连接”
    ui->pushButton_TCPClinetDiscoonect->setEnabled(enable);     // 启用/禁用“断开”
    ui->pushButton_TCPClinetSendMsg->setEnabled(enable);        // 启用/禁用“发送”
    ui->checkBox_TCPClientAutoTseting->setEnabled(enable);      // 启用/禁用自动测试
    ui->plainTextEdit_TCPClinetSendDate->setEnabled(enable);    // 启用/禁用输入框
}// 窗口关闭事件，保存日志并接受关闭
void FormTCPClinet::closeEvent(QCloseEvent * event)
{
    // 如果已连接，先断开连接
    if(connected){
        NetworkClient.DisconnectFormHost();
        connected=false;
    }
    saveLog();
    event->accept();
}
// 保存日志文本到文件
void FormTCPClinet::savePlainTextEditToFile(QPlainTextEdit * planTextEdit)
{
    if(!planTextEdit){
        qWarning() << "FormTcpClient::savePlainTextEditToFile: plainTextEdit is null";
        return;
    }
    // 获取配置文件所在目录（与QSettings配置文件同一目录）
    // 使用AppDataLocation的父目录，确保与INI文件在同一目录：%APPDATA%\NDATools
    QString appDatePath=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir appDataDir(appDatePath);
    // 如果路径以应用名称结尾，则使用父目录
    QString appName=QApplication::applicationName();
    if (!appName.isEmpty() && (appDatePath.endsWith("/" + appName) ||   // 如果路径以应用名称结尾，则使用父目录
            appDatePath.endsWith("\\"+appName))){
        QDir parentDir=appDataDir;
        if(parentDir.cdUp()){
            appDatePath=parentDir.absolutePath();
        }
    }
    QDir().mkpath(appDatePath); // 确保目录存在
    // 使用固定文件名，追加模式
    QString fileName=QDir(appDatePath).filePath("TCPClientLogfile.txt");
    // 检查文件是否存在，决定是追加还是创建
    bool fileExists=QFile::exists(fileName);
    QIODevice::OpenMode openMode=fileExists ?
        (QIODevice::Append |QIODevice::Text):
        (QIODevice::WriteOnly |QIODevice::Text);

    QFile file(fileName);
    if(file.open(openMode)){
        QTextStream out(&file);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        out.setCodec("UTF-8"); // Qt5设置编码
#else
        out.setEncoding(QStringConverter::Utf8); // Qt6设置编码
#endif
        // 如果是追加模式，先写入分隔符和时间戳
        if (fileExists) {
            QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            out << "\n" << "========== " << timestamp << " ==========" << endl;
#else
            out << "\n" << "========== " << timestamp << " ==========" << Qt::endl;
#endif
        }
        // 写入文本内容
        out <<planTextEdit->toPlainText();
        file.close();
        qDebug()<<"TCP客户端日志已保存至"<<fileName;
        // 注意：窗口关闭时不显示消息框，避免阻塞
        if(this->isVisible()){
            QMessageBox::information(this,"成功",QString("日志已经保存至 %1").arg(fileName));
        }
        else{
            qWarning() <<"TCP客户端日志保存失败:" <<file.errorString();
            if(this->isVisible()){
                QMessageBox::critical(this,"错误","保存失败: " +file.errorString());
            }
        }
    }

}
// 保存日志
void FormTCPClinet::saveLog()
{
    if(ui &&ui->plainTextEdit_TCPClientMsgList){
        savePlainTextEditToFile(ui->plainTextEdit_TCPClientMsgList);
    }

}

