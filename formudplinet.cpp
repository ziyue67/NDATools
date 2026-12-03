#include "formudplinet.h"
#include "ui_formudplinet.h"



FormUDPLinet::FormUDPLinet(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormUDPLinet)
{
    ui->setupUi(this);
}

FormUDPLinet::~FormUDPLinet()
{
    delete ui;
}

void FormUDPLinet::on_pushButton_TCPClinetSendMsg_clicked()
{

}


void FormUDPLinet::on_pushButton_TDPClinetConnect_clicked()
{

}


void FormUDPLinet::on_pushButton_UDPClinetDiscoonect_clicked()
{

}


void FormUDPLinet::on_pushButton_UDPClinetClose_clicked()
{

}



