#include "formtcpclinet.h"
#include "ui_formtcpclinet.h"

FormTCPClinet::FormTCPClinet(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormTCPClinet)
{
    ui->setupUi(this);
}

FormTCPClinet::~FormTCPClinet()
{
    delete ui;
}
