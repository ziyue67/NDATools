#include "formdataconversion.h"
#include "ui_formdataconversion.h"

FormDataConversion::FormDataConversion(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormDataConversion)
{
    ui->setupUi(this);
}

FormDataConversion::~FormDataConversion()
{
    delete ui;
}
