#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QHostAddress>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->label_status->setText(tr("Disconnected"));
    set_connected_ui(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::set_connected_ui(bool connected)
{
    ui->pushButton_connect->setEnabled(!connected);
    ui->pushButton_disconnect->setEnabled(connected);
    ui->pushButton_forward->setEnabled(connected);
    ui->pushButton_backward->setEnabled(connected);
    ui->pushButton_left->setEnabled(connected);
    ui->pushButton_right->setEnabled(connected);
    ui->pushButton_stop->setEnabled(connected);
}

void MainWindow::on_pushButton_connect_clicked()
{
    const QString address_text = ui->lineEdit_address->text().trimmed();
    QHostAddress addr;
    if (!addr.setAddress(address_text)) {
        ui->label_status->setText(tr("Invalid address"));
        return;
    }

    bool port_ok = false;
    const uint port_value = ui->lineEdit_port->text().trimmed().toUInt(&port_ok);
    if (!port_ok || port_value == 0 || port_value > 65535) {
        ui->label_status->setText(tr("Invalid port"));
        return;
    }

    ui->label_status->setText(tr("Connecting..."));
    ui->pushButton_connect->setEnabled(false);
    ui->pushButton_disconnect->setEnabled(true);

    emit this->net_connect(addr, static_cast<quint16>(port_value));
}

void MainWindow::net_on_connected()
{
    set_connected_ui(true);
    ui->label_status->setText(tr("Connected"));
}

void MainWindow::net_on_disconnected()
{
    set_connected_ui(false);
    ui->label_status->setText(tr("Disconnected"));
}

void MainWindow::net_on_error(const QString &message)
{
    set_connected_ui(false);
    ui->label_status->setText(tr("Connection error: %1").arg(message));
}

void MainWindow::on_pushButton_disconnect_clicked()
{
    emit this->net_disconnet();
}

void MainWindow::on_pushButton_forward_pressed()
{
    emit this->machine_direction(machine_forward);
}

void MainWindow::on_pushButton_forward_released()
{
    emit this->machine_direction(machine_stop);
}

void MainWindow::on_pushButton_stop_clicked()
{
    emit this->machine_direction(machine_stop);
}

void MainWindow::on_pushButton_left_pressed()
{
    emit this->machine_direction(machine_left);
}

void MainWindow::on_pushButton_left_released()
{
    emit this->machine_direction(machine_stop);
}

void MainWindow::on_pushButton_right_pressed()
{
    emit this->machine_direction(machine_right);
}

void MainWindow::on_pushButton_right_released()
{
    emit this->machine_direction(machine_stop);
}

void MainWindow::on_pushButton_backward_pressed()
{
    emit this->machine_direction(machine_backward);
}

void MainWindow::on_pushButton_backward_released()
{
    emit this->machine_direction(machine_stop);
}
