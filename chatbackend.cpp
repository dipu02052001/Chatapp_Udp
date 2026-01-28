#include "chatbackend.h"
#include <QHostAddress>

ChatBackend::ChatBackend(QObject *parent)
    : QObject(parent)
{
    userName = "Me";   // default

    udp = new QUdpSocket(this);
    udp->bind(45454, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);

    connect(udp, &QUdpSocket::readyRead,
            this, &ChatBackend::readUdp);
}

void ChatBackend::setUserName(const QString &name)
{
    userName = name;
}

void ChatBackend::sendMessage(const QString &msg)
{
    if (msg.trimmed().isEmpty())
        return;

    QString packet = userName + "|" + msg;

    udp->writeDatagram(packet.toUtf8(),
                       QHostAddress::Broadcast, 45454);
}

void ChatBackend::readUdp()
{
    while (udp->hasPendingDatagrams()) {
        QByteArray data;
        data.resize(udp->pendingDatagramSize());
        udp->readDatagram(data.data(), data.size());

        QString packet = QString::fromUtf8(data);
        QString sender, message;

        if (packet.contains("|")) {
            sender = packet.section("|", 0, 0);
            message = packet.section("|", 1);
        } else {
            sender = "Unknown";
            message = packet;
        }

        emit messageReceived(sender + ": " + message);
    }
}
