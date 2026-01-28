#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "chatbackend.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);

    qmlRegisterType<ChatBackend>("Chat", 1, 0, "ChatBackend");

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/LetsChat/Main.qml")));

    if (engine.rootObjects().isEmpty()) {
        qCritical() << "QML failed to load";
        return -1;
    }
    qDebug() << "App started";


    return app.exec();
}
