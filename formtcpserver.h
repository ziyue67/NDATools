#ifndef FORMTCPCSERVER_H
#define FORMTCPCSERVER_H

#include <QWidget>

namespace Ui {
class FormTCPServer;
}

class FormTCPServer : public QWidget
{
    Q_OBJECT

public:
    explicit FormTCPServer(QWidget *parent = nullptr);
    ~FormTCPServer();

private:
    Ui::FormTCPServer *ui;
};

#endif // FORMTCPCSERVER_H
