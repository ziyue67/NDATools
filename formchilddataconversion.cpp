#include "formchilddataconversion.h"
#include "ui_formchilddataconversion.h"

FormChildDataConversion::FormChildDataConversion(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormChildDataConversion)
{
    ui->setupUi(this);
}

FormChildDataConversion::~FormChildDataConversion()
{
    delete ui;
}
