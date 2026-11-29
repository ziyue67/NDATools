#ifndef FORMUDPSEVER_H
#define FORMUDPSEVER_H

#include <QWidget>

namespace Ui {
class FormUDPSever;
}

class FormUDPSever : public QWidget
{
    Q_OBJECT

public:
    explicit FormUDPSever(QWidget *parent = nullptr);
    ~FormUDPSever();

private:
    Ui::FormUDPSever *ui;
};

#endif // FORMUDPSEVER_H
