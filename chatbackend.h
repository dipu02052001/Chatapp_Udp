#ifndef CHATBACKEND_H
#define CHATBACKEND_H

#include <QObject>
#include <QUdpSocket>
#include <QTcpSocket>

class ChatBackend : public QObject {
    Q_OBJECT
public:
    explicit ChatBackend(QObject *parent = nullptr);

    Q_INVOKABLE void sendMessage(const QString &msg);
    Q_INVOKABLE void setUserName(const QString &name);

signals:
    void messageReceived(const QString &msg);

private slots:
    void readUdp();

private:
    QUdpSocket *udp;
    QString userName;
};


#endif // CHATBACKEND_H
