#ifndef FORMCHILDDATACONVERSION_H
#define FORMCHILDDATACONVERSION_H

#include <QWidget>

namespace Ui {
class FormChildDataConversion;
}

class FormChildDataConversion : public QWidget
{
    Q_OBJECT

public:
    explicit FormChildDataConversion(QWidget *parent = nullptr);
    ~FormChildDataConversion();

private:
    Ui::FormChildDataConversion *ui;
};

#endif // FORMCHILDDATACONVERSION_H
