#include "McbgServerPinger.h"
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QJsonObject>

static void writeVarInt(QByteArray& buf, int value) {
    while (true) {
        if ((value & ~0x7F) == 0) {
            buf.append(static_cast<char>(value));
            return;
        }
        buf.append(static_cast<char>((value & 0x7F) | 0x80));
        value = static_cast<unsigned int>(value) >> 7;
    }
}

static int readVarInt(const QByteArray& buf, int& offset) {
    int numRead = 0;
    int result = 0;
    while (true) {
        if (offset >= buf.size()) return -1;
        unsigned char read = static_cast<unsigned char>(buf.at(offset++));
        int value = (read & 0x7F);
        result |= (value << (7 * numRead));
        numRead++;
        if (numRead > 5) return -1;
        if ((read & 0x80) == 0) break;
    }
    return result;
}

McbgServerPinger::McbgServerPinger(QObject* parent) : QObject(parent) {
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &McbgServerPinger::pingOnce);
}

void McbgServerPinger::startPolling(const QString& host, quint16 port, int intervalMs) {
    m_host = host;
    m_port = port;
    pingOnce();
    m_timer->start(intervalMs);
}

void McbgServerPinger::pingOnce() {
    QTcpSocket socket;
    QElapsedTimer timer;
    timer.start();
    socket.connectToHost(m_host, m_port);
    if (!socket.waitForConnected(2500)) {
        emit statusUpdated(false, 0, 50, -1);
        return;
    }

    QByteArray handshakeBody;
    writeVarInt(handshakeBody, 0x00);
    writeVarInt(handshakeBody, 763); // 1.20.1 protocol version
    QByteArray hostUtf8 = m_host.toUtf8();
    writeVarInt(handshakeBody, hostUtf8.size());
    handshakeBody.append(hostUtf8);
    handshakeBody.append(static_cast<char>((m_port >> 8) & 0xFF));
    handshakeBody.append(static_cast<char>(m_port & 0xFF));
    writeVarInt(handshakeBody, 1); // status state

    QByteArray handshakePacket;
    writeVarInt(handshakePacket, handshakeBody.size());
    handshakePacket.append(handshakeBody);

    QByteArray statusReqPacket;
    writeVarInt(statusReqPacket, 1);
    writeVarInt(statusReqPacket, 0x00);

    socket.write(handshakePacket);
    socket.write(statusReqPacket);
    socket.flush();

    QByteArray response;
    while (socket.waitForReadyRead(2500)) {
        response.append(socket.readAll());
        if (response.size() > 64) break;
    }
    int elapsed = static_cast<int>(timer.elapsed());

    int offset = 0;
    int pktLen = readVarInt(response, offset);
    if (pktLen <= 0 || offset >= response.size()) {
        emit statusUpdated(true, 0, 50, elapsed);
        return;
    }
    int pktId = readVarInt(response, offset);
    if (pktId == 0x00) {
        int jsonLen = readVarInt(response, offset);
        if (jsonLen > 0 && offset + jsonLen <= response.size()) {
            QJsonDocument doc = QJsonDocument::fromJson(response.mid(offset, jsonLen));
            QJsonObject players = doc.object().value("players").toObject();
            int online = players.value("online").toInt(0);
            int max = players.value("max").toInt(50);
            emit statusUpdated(true, online, max, elapsed);
            return;
        }
    }
    emit statusUpdated(true, 0, 50, elapsed);
}
