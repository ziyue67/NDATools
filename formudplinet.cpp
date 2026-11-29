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
