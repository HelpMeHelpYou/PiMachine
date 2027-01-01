#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

#include "iconnect.h"
#include "imachine_controll.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow, iconnect, imachine_controll
{
    Q_OBJECT
    Q_INTERFACES(iconnect)
    Q_INTERFACES(imachine_controll)

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void net_connect(QHostAddress, quint16 port);
    void net_disconnet();

    void machine_direction(direction_machine_controll_t);

public slots:
    void net_on_connected(void) override;
    void net_on_disconnected(void) override;
    void net_on_error(const QString &message);

private slots:
    void on_pushButton_disconnect_clicked();

    void on_pushButton_connect_clicked();

    void on_pushButton_forward_pressed();
    void on_pushButton_forward_released();

    void on_pushButton_stop_clicked();

    void on_pushButton_left_pressed();
    void on_pushButton_left_released();

    void on_pushButton_right_pressed();
    void on_pushButton_right_released();

    void on_pushButton_backward_pressed();
    void on_pushButton_backward_released();

private:
    void set_connected_ui(bool connected);
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
