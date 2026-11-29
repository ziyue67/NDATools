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

private slots:
    void on_pushButton_TCPClinetSendMsg_clicked();

private:
    Ui::FormUDPLinet *ui;
};

#endif // FORMUDPLINET_H
