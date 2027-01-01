#include "mainwindow.h"

#include <QAbstractSocket>
#include <QApplication>

#include "tcp_client.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    tcp_client client;

    QObject::connect(&client, &QTcpSocket::connected,
                     &w, &MainWindow::net_on_connected);
    QObject::connect(&client, &QTcpSocket::disconnected,
                     &w, &MainWindow::net_on_disconnected);
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    QObject::connect(&client, &QAbstractSocket::errorOccurred,
                     &w, [&client, &w](QAbstractSocket::SocketError) {
                         w.net_on_error(client.errorString());
                     });
#else
    QObject::connect(&client,
                     static_cast<void (QAbstractSocket::*)(QAbstractSocket::SocketError)>(&QAbstractSocket::error),
                     &w, [&client, &w](QAbstractSocket::SocketError) {
                         w.net_on_error(client.errorString());
                     });
#endif

    QObject::connect(&w, &MainWindow::net_connect,
                     &client, &tcp_client::connect_to_host);
    QObject::connect(&w, &MainWindow::net_disconnet,
                     &client, &tcp_client::disconnect);
    QObject::connect(&w, &MainWindow::machine_direction,
                     &client, &tcp_client::send_command);

    w.show();

    return a.exec();
}
