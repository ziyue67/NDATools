#ifndef FORMTCPCLINET_H
#define FORMTCPCLINET_H

#include <QWidget>

namespace Ui {
class FormTCPClinet;
}

class FormTCPClinet : public QWidget
{
    Q_OBJECT

public:
    explicit FormTCPClinet(QWidget *parent = nullptr);
    ~FormTCPClinet();

private:
    Ui::FormTCPClinet *ui;
};

#endif // FORMTCPCLINET_H
