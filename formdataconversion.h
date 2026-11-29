#ifndef FORMDATACONVERSION_H
#define FORMDATACONVERSION_H

#include <QWidget>

namespace Ui {
class FormDataConversion;
}

class FormDataConversion : public QWidget
{
    Q_OBJECT

public:
    explicit FormDataConversion(QWidget *parent = nullptr);
    ~FormDataConversion();

private:
    Ui::FormDataConversion *ui;
};

#endif // FORMDATACONVERSION_H
