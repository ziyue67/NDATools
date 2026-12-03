#include "formtcpserver.h"
#include "qstandardpaths.h"
#include "ui_formtcpserver.h"


//构造函数 初始化UI 服务器实例    连接信号槽 读取上次使用的IP和端口 并填充下拉框  统一的QSS
FormTCPServer::FormTCPServer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormTCPServer)
{
    ui->setupUi(this);
    tcpSever = new QTcpServer(this);   // 服务器实例，父对象负责回收
    //监听新连接信号
    connect(tcpSever, &QTcpServer::newConnection, this, &FormTCPServer::TcpServerConnectedFunc);
    ui->pushButton_TCPSeverStop->setEnabled(false);   //初始禁用停止按钮

    QList<QHostAddress>addrList = QNetworkInterface::allAddresses(); //获取所有网卡地址
    foreach(const QHostAddress & address, addrList) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol) {   //仅保留ipv4
            ui->comboBox_TCPServerIP->addItem(address.toString()); //添加到下拉框
        }
    }

    //恢复上次使用的ip与端口
    {
        QSettings settings;  //使用默认 应用保存配置
        qDebug() << "QSettings配置文件路径:" << settings.fileName(); // 输出配置文件路径
        const QString lastIp = settings.value("TCPServer/lastIP").toString(); //上次ip
        const int lastProt = settings.value("TCPServer/lastPort", 12345).toInt(); //上次端口 默认12345
        if (!lastIp.isEmpty()) {
            int index = ui->comboBox_TCPServerIP->findText(lastIp);
            if (index >= 0) {
                ui->comboBox_TCPServerIP->setCurrentIndex(index); //设置为上次使用的ip
            }
        }
        if (lastProt >= ui->spinBox_TCPServerPort->minimum() &&
            lastProt <= ui->spinBox_TCPServerPort->maximum()) {  //校验范围
            ui->spinBox_TCPServerPort->setValue(lastProt); //设置为上次使用的端口
        }
    }

    ui->listWidget_TCPServerListMsg->setUniformItemSizes(true); //优化性能 避免每行高度计算
    ui->listWidget_TCPServerListMsg->setSelectionMode(QAbstractItemView::SingleSelection); //单选模式 避免多选
    ui->pushButton_TCPServerClose->setIconSize(QSize(15, 15));
    ui->pushButton_TCPSeverStop->setIconSize(QSize(15, 15));
    ui->pushButton_TCPServerStart->setIconSize(QSize(15, 15));
    if (ui->pushButton_TCPSeverSendMsg) {
        ui->pushButton_TCPSeverSendMsg->setIconSize(QSize(15, 15));
    }

    // 控件尺寸策略：固定，避免布局抖动
    ui->groupBox->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->groupBox_2->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->listWidget_TCPServerListMsg->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->label->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->label_2->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    ui->comboBox_TCPServerIP->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->spinBox_TCPServerPort->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->pushButton_TCPServerClose->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->pushButton_TCPSeverStop->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->pushButton_TCPServerStart->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    if (ui->plainTextEdit_TCPseverSendDate) {
        ui->plainTextEdit_TCPseverSendDate->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    }
    if (ui->pushButton_TCPSeverSendMsg) {
        ui->pushButton_TCPSeverSendMsg->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    }

    // QSS：统一浅色主题、字号与按钮/列表样式
    setStyleSheet( // 统一界面样式（浅色系）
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
        "QComboBox, QSpinBox {"
        "  font-size: 14px;"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D0D7E2;"
        "  border-radius: 4px;"
        "  padding: 2px 6px;"
        "}"
        "QPlainTextEdit {"
        "  font-size: 14px;"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D0D7E2;"
        "  border-radius: 4px;"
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
        "QListWidget {"
        "  font-size: 14px;"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D0D7E2;"
        "  border-radius: 4px;"
        "}"
        "QListWidget::item:selected {"
        "  background-color: #FEE2E2;"
        "}"
    );



#if QT_VERSION <QT_VERSION_CHECK(6,0,0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling,false); //启用高分辨率缩放
#endif



}
//析构函数 清理socket 关闭服务器与UI  主动端口 关闭所有socket 防止资源悬挂    异常捕捉避免析构抛出
FormTCPServer::~FormTCPServer()
{
    //delete ui;
    //qDebug() << "FormTCPServer析构函数被调用";
    //try {
    //    for (auto client : tcpSocketList) {
    //        if (client) {
    //            client->disconnect(); //断开信号槽
    //        }
    //        if (client->state() != QAbstractSocket::UnconnectedState) {  //若未断开 则关闭连接 还有连接
    //            client->close(); //关闭socket连接  立即中断
    //        }
    //        client->setParent(nullptr);  //解除父子关系 避免重复析构
    //        delete client; //释放资源
    //    }
    //    tcpSocketList.clear(); //清空列表
    //    if (tcpSever) {
    //        tcpSever->disconnect();  //断开信号槽
    //        tcpSever->close();   //关闭监听
    //    }
    //    tcpSever = nullptr;   //置空指针
    //    tcpServerSocket = nullptr;  //释放ui
    //    if (ui) {
    //        delete ui;
    //        ui = nullptr;
    //    }
    //}
    //catch (const std::exception& e) {
    //    qWarning() << " FormTCPServer 析构是发生异常" << e.what();
    //}
    //catch (...) {
    //    qWarning() << " FormTCPServer析构是发送未知异常";
    //}
    qDebug() << "FormTCPServer析构函数被调用";

    if (tcpSever) {
        tcpSever->disconnect();
        tcpSever->close();
    }

    for (QTcpSocket* client : qAsConst(tcpSocketList)) {
        if (!client) {
            continue;
        }

        client->disconnect();
        client->close();
    }

    tcpSocketList.clear();
    tcpServerSocket = nullptr;

    if (ui) {
        delete ui;
        ui = nullptr;
    }
}
//启动监听 校验 IP/端口 并持有化配置
//防止重复启动 基础合法性校验后调用 listen 成功则记忆 配置并更新按钮状态
void FormTCPServer::on_pushButton_TCPServerStart_clicked()
{
    QHostAddress address(ui->comboBox_TCPServerIP->currentText()); //获取IP地址 读取IP
    int port = ui->spinBox_TCPServerPort->value();
    if (severRunning) {
        appendColorLog("[Server already running]", QColor("#666666"));
        return;
    }
    if (!CheckIPAddrIsVaild(address.toString())) {  //IP校验
        HANDLE_ERROR(ErrorHandler::ValidationError, ErrorHandler::Warning, "INvalid IP adrress", this);
        return;
    }
    if (port < 1 || port>65535) {   //端口范围校验
        HANDLE_ERROR(ErrorHandler::ValidationError, ErrorHandler::Warning, "Invalid port number", this);
        return;
    }
    if (tcpSever->listen(address, port)) {  //尝试开始监听
        appendColorLog(QString("[Server started cucessfully]"), QColor("#666666"));//成功提示
        ui->pushButton_TCPServerStart->setEnabled(false); //禁用启动按钮
        ui->pushButton_TCPSeverStop->setEnabled(true); //启用停止按钮
        severRunning = true; //标记已启 运行中
        QSettings settings;
        settings.setValue("TCPServer/lastIP", address.toString()); //保存IP
        settings.setValue("TCPServer/lastPort", port); //保存端口

    }
    else {
        appendColorLog(QString("[Failed tos start server]:%1").arg(tcpSever->errorString()), QColor("#666666"));

    }

}

// 停止监听 并断开所有客户端
//关闭服务器监听 端口并清空 所有socket 赴会按钮状态
void FormTCPServer::on_pushButton_TCPSeverStop_clicked()
{
    if (!severRunning) {   //若未启动 提示返回
        appendColorLog("[Server is not running]", QColor("#666666"));
        return;
    }
    tcpSever->close(); //关闭监听
    for (auto client : tcpSocketList) {
        if (client) {
            client->disconnect(); //断开型号槽
            client->close(); //关闭socket连接
        }
    }
    tcpSocketList.clear(); //清空列表
    appendColorLog("[Prompt:Disconnect to client connections.]\n", QColor("#666666"));
    ui->pushButton_TCPServerStart->setEnabled(true); //启用启动按钮
    ui->pushButton_TCPSeverStop->setEnabled(false); //禁用停止按钮
    severRunning = false; //标记已停止

}

// 关闭窗口前保存日志并退出
void FormTCPServer::on_pushButton_TCPServerClose_clicked()
{
    //savelListWdigetToFile(ui->listWidget_TCPServerListMsg); //保存日志
    QCoreApplication::instance()->quit(); //退出应用程序

}

//服务器主动发群发输入框的消息  校验服务运行 文本非空且存储客户端 在将UTF-8字节广播给所有连接
void FormTCPServer::on_pushButton_TCPSeverSendMsg_clicked()
{
    if (!ui->plainTextEdit_TCPseverSendDate) {  //未找到输入框
        return;
    }
    if (!severRunning) {  //服务未启动
        HANDLE_ERROR(ErrorHandler::NetworkError, ErrorHandler::Warning, "服务器未启动", this);
        return;
    }
    QString message = ui->plainTextEdit_TCPseverSendDate->toPlainText().trimmed(); //获取输入框文本
    if (message.isEmpty()) {
        HANDLE_ERROR(ErrorHandler::ValidationError, ErrorHandler::Warning, "发送内容不能为空", this);
        return;
    }
    if (tcpSocketList.isEmpty()) {
        HANDLE_ERROR(ErrorHandler::NetworkError, ErrorHandler::Warning, "当前没有任何已连接的客户端，无法发送测试消息！", this);
        return;
    }
    QByteArray data = message.toUtf8(); //转换为UTF-8字节

    for (QTcpSocket* client : qAsConst(tcpSocketList)) { //群发
        if (client && client->state() == QAbstractSocket::ConnectedState) {
            client->write(data); //发送数据
        }
    }

    QString timestam = QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss"); //记录时间
    QString logEntry = QString("\n[%1] Server send: %2\n").arg(timestam, message); //组装日志
    appendColorLog(logEntry, QColor("#666666"));


}

//在日志列表追求彩色行
void FormTCPServer::appendColorLog(const QString& text, const QColor& color) {
    //去掉 头尾空格 换行符 以及多余空格 避免QlsitWiget控件过大
    QString sanditized = text;
    sanditized.replace('\n', ' ');
    sanditized = sanditized.simplified();
    if (sanditized.isEmpty()) {
        return;
    }
    ui->listWidget_TCPServerListMsg->addItem(sanditized); //添加到日志列表
    trimLog(); //防止日志过长导致ui卡顿
    int row = ui->listWidget_TCPServerListMsg->count() - 1; //获取最后一行索引
    if (row >= 0) {
        if (QListWidgetItem* item = ui->listWidget_TCPServerListMsg->item(row)) {
            item->setForeground(color); //设置文字颜色
            ui->listWidget_TCPServerListMsg->setCurrentRow(row); //滚动到最新日志
        }
    }
}
//裁剪日志行 避免控件过大
//keepRows： 保留keepRows行，trimStep：每次删除trimStep行
void FormTCPServer::trimLog(int keepRows, int trimStep) {
    static const int KKeepDefault = 1000;    //默认保留行
    static const int kTrimDefault = 200;    //默认删除步长
    const int targetKeep = keepRows > 0 ? keepRows : KKeepDefault;   //实际保留行
    const int step = trimStep > 0 ? trimStep : kTrimDefault;    //实际步长

    int count =ui->listWidget_TCPServerListMsg->count();      //当前行数
    if (count <= targetKeep + step)return;   //未超过阈值 不裁剪 返回
    int removeCount = count - targetKeep;   //计算需要删除的行数
    for (int i = 0; i < removeCount; i++) {  //从顶部删除行
        delete ui->listWidget_TCPServerListMsg->takeItem(0);
    }


}
//检验ip 字符串是否合法
bool FormTCPServer::CheckIPAddrIsVaild(QString strIpAddress) {
    QHostAddress  addr;
    return addr.setAddress(strIpAddress) && addr.protocol() == QAbstractSocket::IPv4Protocol; //只允许ipv4
}
//将列表控件内部保存到文件 （追加或者覆盖由实现决定)
//参数 listWidget 日志控件
void FormTCPServer::savelListWdigetToFile(QListWidget* listWidget) {
    if (!listWidget) {
        qWarning() << "FormTcpServer::saveListWidgetToFile: listWidget is null";
        return;
    }
    // 获取配置文件所在目录（与QSettings配置文件同一目录）
    // 使用AppDataLocation的父目录，确保与INI文件在同一目录：%APPDATA%\NDATools
    QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir appDataDir(appDataPath);
    // 如果路径以应用名称结尾，则使用父目录
    QString appName = QApplication::applicationName();
    if (!appName.isEmpty() && (appDataPath.endsWith("/" + appName) ||
        appDataPath.endsWith("\\" + appName))) {
        QDir parentDir = appDataDir;
        if (parentDir.cdUp()) {
            appDataPath = parentDir.absolutePath();
        }
    }
    QDir().mkpath(appDataPath); //确保目录存在

    QString fileName = QDir(appDataDir).filePath("TCPServerLogfile.txt"); //使用固定文件名 追加模式

    bool fileExists = QFile::exists(fileName); //检查文件是否存在

    QIODevice::OpenMode openMode = fileExists ? (QIODevice::Append | QIODevice::Text) :
                                            (QIODevice::WriteOnly | QIODevice::Text); //存在则追加 不存在则创建

    QFile file(fileName);
    if (file.open(openMode)) {
        QTextStream out(&file);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        out.setCodec("UTF-8"); // Qt5 设置编码
#else
        out.setEncoding(QStringConverter::Utf8);        // Qt6设置编码
#endif

        // 如果是追加模式，先写入分隔符和时间戳

        if (fileExists) {
            QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");  // ← 475 行，定义在这
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            out << "\n" << "========== " << timestamp << " ==========" << endl;                // 477 行
#else
            out << "\n" << "========== " << timestamp << " ==========" << Qt::endl;            // 479 行
#endif
        }
        // 性能优化：批量写入，减少I/O操作
       // 先收集所有文本，然后一次性写入
        QString allItems;
        allItems.reserve(listWidget->count());// 预分配空间

        for (int i = 0; i < listWidget->count(); ++i) {         // 遍历列表项
            QListWidgetItem* item = listWidget->item(i);        // 获取第 i 项
            if (item) {                                         // 判空防护
                allItems.append(item->text());
            }
        }

        out << allItems; // 一次性写入所有文本
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        out << endl;
#else
        out << Qt::endl;
#endif
        file.close();
        qDebug() << "TCP服务器日志已保存至:" << fileName;
        // 注意：窗口关闭时不显示消息框，避免阻塞
        if (this->isVisible()) {
            QMessageBox::information(this, "成功", QString("日志已保存至 %1").arg(fileName));
        }
    }
    else {
        qWarning() << "TCP服务器日志保存失败:" << file.errorString();
        if (this->isVisible()) {
            QMessageBox::critical(this, "错误", "保存失败: " + file.errorString());
        }
    }
}
//保存日志
void FormTCPServer::saveLog()
{
    if(ui &&ui->listWidget_TCPServerListMsg){
        savelListWdigetToFile(ui->listWidget_TCPServerListMsg);
    }

}
//窗口关闭事件 保存日志 清理资源
void FormTCPServer::closeEvent(QCloseEvent* event)  {
    savelListWdigetToFile(ui->listWidget_TCPServerListMsg);
    event->accept(); //接受关闭事件
}
//处理新客户端连接 记录并更新列表    保存socket 并抱定readyread/sicconnected槽函数
void FormTCPServer::TcpServerConnectedFunc() {
    tcpServerSocket = tcpSever->nextPendingConnection(); //获取最新待处理连接
    if (!tcpSocketList.contains(tcpServerSocket)) {   //若列表未包含
        tcpSocketList.append(tcpServerSocket); //记录到列表 避免重复
    }
    connect(tcpServerSocket, &QTcpSocket::readyRead, this, &FormTCPServer::ReadAllDataFunc); //数据可读槽函数
    connect(tcpServerSocket, &QTcpSocket::disconnected, this, &FormTCPServer::ClientDisconnectedFunc); //数据可读槽函数

    QString peer = QString("%1:%2").arg(tcpServerSocket->peerAddress().toString())
                       .arg(tcpServerSocket->peerPort());
    appendColorLog(QString("\n[Prompt:New client connection.] %1\n").arg(peer), QColor("#666666"));

    receivedMessageCount = 0; //重置计数器

}
//处理客户端断开清理列表UI状态
void FormTCPServer::ClientDisconnectedFunc() {
    QTcpSocket* client = qobject_cast<QTcpSocket*>(sender()); //获取断开方
    if (client) {
        tcpSocketList.removeOne(client); //从列表移除
        client->deleteLater(); //释放资源 异步调用
    }
    QString msg = QString("\n[Prompt:Client disconnected.]\n");
    appendColorLog(msg, QColor("#666666"));

}
//读取所有克用数据并技术 展示日志
void FormTCPServer::ReadAllDataFunc() {
    if (QTcpSocket* client = qobject_cast<QTcpSocket*>(sender())) {   //获取触发的客户端
        QByteArray data = client->readAll(); //读取全部可用数据
        QString message = QString::fromUtf8(data); //转换为UTF-8字符串
        QString tiemstamp = QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss");//记录时间
        QString logEntry = QString("\n[%1] Received:%2\n").arg(tiemstamp, message); //组装日志
        appendColorLog(logEntry, QColor("#666666"));
        QString response = "Sever response:" + message; //简单回显字符串
        client->write(response.toUtf8()); //回显给客户端 发送回客户端
    }
}
