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
