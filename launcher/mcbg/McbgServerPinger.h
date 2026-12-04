#pragma once
#include <QObject>
#include <QString>
#include <QTimer>
#include <QTcpSocket>

class McbgServerPinger : public QObject {
    Q_OBJECT
public:
    explicit McbgServerPinger(QObject* parent = nullptr);
    void startPolling(const QString& host, quint16 port, int intervalMs = 10000);

signals:
    void statusUpdated(bool online, int onlinePlayers, int maxPlayers, int pingMs);

private slots:
    void pingOnce();

private:
    QString m_host;
    quint16 m_port = 25565;
    QTimer* m_timer = nullptr;
};
