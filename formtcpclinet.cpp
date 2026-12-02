#include "formtcpclinet.h"
#include "ui_formtcpclinet.h"
#include <QApplication>
// 构造函数：初始化UI、状态、样式并绑定信号
FormTCPClinet::FormTCPClinet(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormTCPClinet)
{
    ui->setupUi(this);
}
// 析构函数：释放UI，Network内部自管资源
FormTCPClinet::~FormTCPClinet()
{
    delete ui;
}
// 发送连接：验证IP/端口，保存最近配置并请示连接
void FormTCPClinet::on_pushButton_TCPClinetConnect_clicked()
{

}

// 断开连接：关闭socket并重置UI
void FormTCPClinet::on_pushButton_TCPClinetDiscoonect_clicked()
{

}

// 关闭窗口 退出程序
void FormTCPClinet::on_pushButton_TCPClinetClose_clicked()
{

}

// 发送消息：需要已经连接且输入非空
void FormTCPClinet::on_pushButton_TCPClinetSendMsg_clicked()
{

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

