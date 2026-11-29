#include "errorhandler.h"

ErrorHandler::ErrorHandler(QObject *parent)
    : QObject{parent}
{}


ErrorHandler::~ErrorHandler(){
    if(logStream){
        delete logStream;   //先删流在关文件
    }
    if(logFile){
        logFile->close();  //确保落盘
        delete logStream;

    }
}

ErrorHandler &ErrorHandler::instance(){
    static ErrorHandler instance; //首次调用创建 进程结束后自动析构
    return instance; //返回音乐 避免拷贝
}
