#include "formudpsever.h"
#include "ui_formudpsever.h"

FormUDPSever::FormUDPSever(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormUDPSever)
{
    ui->setupUi(this);
}

FormUDPSever::~FormUDPSever()
{
    delete ui;
}
