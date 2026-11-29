#include "formdateexchange.h"
#include "ui_formdateexchange.h"

FormDateExChange::FormDateExChange(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormDateExChange)
{
    ui->setupUi(this);
}

FormDateExChange::~FormDateExChange()
{
    delete ui;
}
