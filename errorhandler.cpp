#include "errorhandler.h"
#include <QStandardPaths>
#include <QDir>
#include <QApplication>
ErrorHandler::ErrorHandler(QObject *parent)
    : QObject{parent},logFile(nullptr),logStream(nullptr),logingEnabled(true)
{
    initializelogFile();
}


ErrorHandler::~ErrorHandler(){
    if(logStream){
        delete logStream;   //先删流在关文件
        logStream=nullptr;
    }
    if(logFile){
        logFile->close();  //确保落盘
        delete logFile;
        logFile=nullptr;
    }
}

ErrorHandler &ErrorHandler::instance(){
    static ErrorHandler instance; //首次调用创建 进程结束后自动析构
    return instance; //返回引用 避免拷贝
}

//统一的应用数据目录：Windows 为 %APPDATA%/NDATools，Linux 为 ~/.local/share/NDATools
//注意不能用 GenericDataLocation：它在 Windows 上指向 Local（%LOCALAPPDATA%），
//与文档和旧版日志所在的 Roaming（%APPDATA%）不一致。
//这里从 AppDataLocation 去掉末尾的<应用名>，得到 %APPDATA%（或 ~/.local/share），
//这样无论 exe 被改名成什么，目录都固定不变。目录不存在时创建，创建失败返回空字符串
QString ErrorHandler::appDataDir(){
    QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (base.isEmpty()) {
        base = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    }
    if (base.isEmpty()) {
        base = QDir::homePath(); //兜底：极端环境下退回用户主目录
    }
    const QString appName = QCoreApplication::applicationName();
    QDir parent(base);
    if (!appName.isEmpty() && parent.dirName().compare(appName, Qt::CaseInsensitive) == 0) {
        parent.cdUp(); //去掉末尾的<应用名>
        base = parent.absolutePath();
    }
    const QString dir = QDir(base).filePath(QStringLiteral("NDATools"));
    if (!QDir().mkpath(dir)) { //目录已存在时同样返回 true
        qWarning() << "无法创建应用数据目录:" << dir;
        return QString();
    }
    return dir;
}

//拼接数据目录下的文件完整路径，目录不可用时返回空字符串
QString ErrorHandler::appDataFilePath(const QString &fileName){
    const QString dir = appDataDir();
    if (dir.isEmpty()) {
        return QString();
    }
    return QDir(dir).filePath(fileName);
}


//弹出消息框并记录日志 按级别选择图标 /标题   Fatal通常触发退出
void ErrorHandler::handleError(ErrorType type,ErrorLevel level,const QString &message,QWidget *parent){
    //先写日志  context 取自错误类型
    QString  context=errorTypeToString(type);
    LogError(context,message,level);
    
    //在根据级别弹出消息框
    QMessageBox::Icon icon;
    QString title;
    

    switch(level){
    case Info:
        icon=QMessageBox::Information; //信息图标
        title="信息";
        break;

    case Warning:
        icon=QMessageBox::Warning; //警告图标
        title="警告";
        break;

    case Critical:
        icon=QMessageBox::Critical; //错误图标
        title="错误";
        break;


    case Fatal:
        icon=QMessageBox::Critical; //严重错误与Critical 图标
        title="严重错误";
        break;
    }

    //以父窗口作为归属 避免顶层无父导致窗口乱序
    QMessageBox mesgBox(parent);
    mesgBox.setIcon(icon); //设置图标
    mesgBox.setWindowTitle(title); //设置标题
    mesgBox.setText(message); //主要文本

    mesgBox.setStandardButtons(QMessageBox::Ok); //仅确认按钮
    mesgBox.exec();


    //Fatal  级别 记录后直接请示 退出应用
    if(level==Fatal){
        QApplication::quit();
    }

}
// 仅记录日志 不弹出 包含时间级别和来源
void ErrorHandler::LogError(const QString &context,const QString &error,ErrorLevel level){
   //日志关闭 或流为初始化返回
    if(!logingEnabled ||!logStream){
       return ;
    }
     QMutexLocker locker(&logMutex);// 保护日志写入的互斥
    rolloverIfNeeded_unlocked();// 按大小判断是否滚动
    reopenForToday_unlocked(); //按日期判断是否切换

    QString timestamp=QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"); //当前时间
    QString levelStr=errorLevelToString(level); //级别文本

    QString logMessage=QString("[%1][%2][%3][%4]").arg(timestamp,levelStr,context,error);
    writeToLog(logMessage);


}

//设置 切换日志 文件路径和追加   后续按日期 大小 自动流动
void ErrorHandler::setLogFile(const QString &filename){
    QMutexLocker Locker(&logMutex);
    setLogFile_unlocked(filename);
}

//不加锁版本：只允许在已持有 logMutex 或构造阶段调用
void ErrorHandler::setLogFile_unlocked(const QString &filename){
    if(logStream){
        delete logStream;
        logStream=nullptr;
    }
    if(logFile){
        logFile->close();
        delete logFile;
        logFile=nullptr;
    }

    logFile=new QFile(filename); //尝试打开新的日志文件 追加模式
    if(logFile->open(QIODevice::WriteOnly |QIODevice::Append)){
        logStream=new QTextStream(logFile);  //绑定文件流
        currentLogPath=filename; //记录当前路径

#if QT_VERSION <QT_VERSION_CHECK(6,0,0)
        logStream->setCodec("UTF-8");   //Qt5编码
#else
    logStream->setEncoding(QStringConverter::Utf8); //Qt6编码
#endif
    }
    else{  //打开失败释放指针并发出警告
        qWarning()<<"无法打开日志文件:"<<filename<<logFile->errorString();
        delete logFile;
        logFile=nullptr;
    }
}

//在持有锁状态下 写入日志并刷新
void ErrorHandler::writeToLog(const QString &message){
    if(logStream){ //仅在流可以用时写入
        *logStream<<message<<Qt::endl; //刷新缓冲区
        logFile->flush(); //在显式刷新 确保立即落盘
    }
}

QString ErrorHandler::errorTypeToString(ErrorType type){
    switch(type){ //枚举转可读字符串
    case NetworkError :return "网络错误";
    case ValidationError:return "验证错误";
    case FileError:return "文件错误";
    case ConfingError:return "配置错误";
        default :return "未知错误"; //兜底避免空字符串
    }
}

//按大小滚动日志文件
void ErrorHandler::rolloverIfNeeded_unlocked(qint64 maxBytes){
    if(currentLogPath.isEmpty()||!logFile||!logStream)return; //未初始化跳过
    QFileInfo info(*logFile);//查询文件当前大小
    if(info.size()<maxBytes) return; //未超阈值则不滚动

    //生产带时间戳的滚动文件名
    QString timeSuffix=QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    QString rolled=currentLogPath;
    rolled.replace(".log",QString("_%1.log").arg(timeSuffix));
    logStream->flush(); //刷新缓冲
    logFile->close(); //关闭当前文件
    QFile::rename(currentLogPath,rolled); //重命名未历史文件


    //释放旧指针（内部使用不加锁版本，避免重复加锁导致死锁）
    delete logStream;
    delete logFile;
    logStream=nullptr;
    logFile=nullptr;
    setLogFile_unlocked(currentLogPath);//重新创建一个同名文件
}
//按日志切换日志 需要先持有锁
void ErrorHandler::reopenForToday_unlocked(){
    if(currentLogPath.isEmpty()) return;  //未初始化跳过
    QString today=QDate::currentDate().toString("yyyyMMdd");//日期
    if(currentLogPath.contains(today))return ;//已是今日文件则不切换
    QString newPath=appDataFilePath(QString("NDATools_%1.log").arg(today)); //新日期日志路径
    if(newPath.isEmpty()) return; //数据目录不可用 保持原文件继续写
    logStream->flush();//刷新当前文件
    setLogFile_unlocked(newPath); //关闭旧文件并打开新日期文件
}

//错误级别枚举转化可读字符串
QString ErrorHandler::errorLevelToString(ErrorLevel level){
    switch(level){
    case Info: return "信息";
    case Warning :return "警告";
    case Critical :return "错误";
    case Fatal :return "致命";
    default:return "未知";
    }
}
//初始化 切换当前日志 创建目录与文件
void ErrorHandler::initializelogFile(){
    //日志文件名:按日期分片 比如 NDATools_20261129.log，统一放在应用数据目录下
    QString logFileName=appDataFilePath(QString("NDATools_%1.log").arg(QDate::currentDate().toString("yyyyMMdd")));
    if(logFileName.isEmpty()){
        qWarning()<<"初始化日志失败: 无法创建应用数据目录";
        return;
    }
    setLogFile(logFileName); //打开 切换日志文件

    if(logStream){
        writeToLog("=== NDATools 启动====");
    }
}
// 开启 关闭 日志写盘
void ErrorHandler::setLoggingEnabled(bool enabled){
    QMutexLocker locker(&logMutex);
    logingEnabled=enabled;  //简单开关 未持锁因bool原子读写即可
}
