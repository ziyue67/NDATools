#ifndef FORMDATEEXCHANGE_H
#define FORMDATEEXCHANGE_H

#include <QWidget>

namespace Ui {
class FormDateExChange;
}

class FormDateExChange : public QWidget
{
    Q_OBJECT

public:
    explicit FormDateExChange(QWidget *parent = nullptr);
    ~FormDateExChange();

private:
    Ui::FormDateExChange *ui;
};

#endif // FORMDATEEXCHANGE_H
