#ifndef ERRORHANDLER_H
#define ERRORHANDLER_H
#include <QObject> //QObject  基类支持 信号槽与qt对象生命周期
#include <QString>
#include <QWidget> //父窗口指针用于消息框归属
#include <QMessageBox> // 用户可见弹窗提示
#include <QDateTime>   //时间戳
#include <QFile>   //文件句柄  写入日志
#include <QFileInfo> //获取文件大小
#include <QTextStream> //文本流复制编码与缓冲
#include <QMutex>   //互斥锁  保证多线程写入日志案例
#include <QMutexLocker>  //RAII 方式持锁   防止异常提前释放
#include <QApplication>
#include <QDebug>


#ifdef _MSC_VER
#pragma excution_character_set("utf-8")  //确保MSCV下按UTF-8解析
#endif




class ErrorHandler : public QObject
{
    Q_OBJECT
public:
    //构造函数 初始化成员 并报警当前日志
    explicit ErrorHandler(QObject *parent = nullptr);

    //析构函数 安全关闭并释放资源
    ~ErrorHandler  ();



    //错误来源分类  便于在日志与弹窗中识别 错误归属
    enum ErrorType{
        NetworkError,   //网络异常
        ValidationError,  //输入 校验异常
        FileError,  //文件读写异常
        ConfingError,  //配置异常
        UnknownError //未知异常
    };
    enum ErrorLevel{
        Info,   //仅信息
        Warning,  //警告
        Critical,   //严重
        Fatal   //致命
    };


    // 获取 全局单例 首调时创建并初始化日志
    static ErrorHandler& instance();

    // 统一的应用数据目录（Windows: %APPDATA%/NDATools，Linux: ~/.local/share/NDATools）
    // 与 exe 文件名无关；目录不存在时自动创建，创建失败返回空字符串
    static QString appDataDir();

    // 拼接应用数据目录下的完整文件路径（如日志文件）；目录不可用时返回空字符串
    static QString appDataFilePath(const QString &fileName);

    //弹出消息框并记录日志 按级别选择图标 /标题   Fatal通常触发退出
    void handleError(ErrorType type,ErrorLevel level,const QString &message,QWidget *parent=nullptr);

    // 仅记录日志 不弹出 包含时间级别和来源
    void LogError(const QString &context,const QString &error,ErrorLevel level=Warning);

    //设置 切换日志 文件路径和追加   后续按日期 大小 自动流动
    void setLogFile(const QString &filename);

    // 开启 关闭 日志写盘
    void setLoggingEnabled(bool enabled);

    //错误来源 枚举转可读字符串
    static QString errorTypeToString(ErrorType type);
    //错误级别枚举转化可读字符串
    static QString errorLevelToString(ErrorLevel level);

private:
    ErrorHandler(const ErrorHandler&)=delete;
    ErrorHandler& operator=(const ErrorHandler&)=delete;

    QFile *logFile; //当前打开的日志文件句柄 可能为空nullptr
    QTextStream *logStream; //配套文本流 复制写入编码与刷新
    QMutex logMutex;   //保护lofFile  logStream的互斥锁
    bool logingEnabled; //总开关

    //初始化 切换当前日志 创建目录与文件
    void initializelogFile();

    // 不加锁版本的 setLogFile，供已持有 logMutex 的内部函数调用（避免自锁死锁）
    void setLogFile_unlocked(const QString &filename);

    //在持有锁状态下 写入日志并刷新
    void writeToLog(const QString &message);

    //按大小滚动日志文件
    void rolloverIfNeeded_unlocked(qint64 maxBytes=5*1024*1024);

    //当前日志文件路径
    QString currentLogPath;

    //按日志切换日志 需要先持有锁
    void reopenForToday_unlocked();

};

//订阅宏 统一日志格式与默认等级
#define LOG_ERROR(context, message) \
ErrorHandler::instance().LogError(context, message, ErrorHandler::Critical) //记录严重错误

#define LOG_Warning(context, message) \
ErrorHandler::instance().LogError(context, message, ErrorHandler::Warning)   //记录警告

#define LOG_Info(context, message) \
ErrorHandler::instance().LogError(context, message, ErrorHandler::Info)  //记录信息


#define HANDLE_ERROR(type,level,message,parent) \
ErrorHandler::instance().handleError(type,level,message,parent)  //弹出并记录 统一入口



#endif // ERRORHANDLER_H
