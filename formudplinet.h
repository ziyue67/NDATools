#ifndef FORMUDPLINET_H
#define FORMUDPLINET_H

#include <QWidget>

namespace Ui {
class FormUDPLinet;
}

class FormUDPLinet : public QWidget
{
    Q_OBJECT

public:
    explicit FormUDPLinet(QWidget *parent = nullptr);
    ~FormUDPLinet();

private:
    Ui::FormUDPLinet *ui;
};

#endif // FORMUDPLINET_H
