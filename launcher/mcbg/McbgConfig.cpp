#include "McbgConfig.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

McbgConfig& McbgConfig::instance() {
    static McbgConfig inst;
    return inst;
}

bool McbgConfig::loadFromDisk(const QString& jsonPath) {
    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    QJsonParseError err{};
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        return false;
    }
    QJsonObject root = doc.object();
    m_launcherName = root.value("launcher_name").toString(m_launcherName);
    m_launcherVersion = root.value("launcher_version").toString(m_launcherVersion);

    QJsonObject srv = root.value("server").toObject();
    m_serverName = srv.value("name").toString(m_serverName);
    m_serverAddress = srv.value("address").toString(m_serverAddress);
    m_serverPort = static_cast<quint16>(srv.value("port").toInt(m_serverPort));
    m_maxPlayers = srv.value("max_players").toInt(m_maxPlayers);

    QJsonObject game = root.value("game").toObject();
    m_minecraftVersion = game.value("minecraft_version").toString(m_minecraftVersion);
    m_forgeVersion = game.value("forge_version").toString(m_forgeVersion);
    m_requiredJavaMajor = game.value("required_java_major").toInt(m_requiredJavaMajor);
    m_defaultMinRamMb = game.value("default_min_ram_mb").toInt(m_defaultMinRamMb);
    m_defaultMaxRamMb = game.value("default_max_ram_mb").toInt(m_defaultMaxRamMb);
    m_autoJoin = game.value("auto_join").toBool(m_autoJoin);
    m_closeLauncherOnLaunch = game.value("close_launcher_on_launch").toBool(m_closeLauncherOnLaunch);

    QJsonObject links = root.value("links").toObject();
    m_discordInvite = links.value("discord_invite").toString(m_discordInvite);

    QJsonObject ui = root.value("ui").toObject();
    m_seasonTitle = ui.value("season_title").toString(m_seasonTitle);
    m_seasonSubtitle = ui.value("season_subtitle").toString(m_seasonSubtitle);
    if (ui.contains("announcements") && ui.value("announcements").isArray()) {
        m_announcements.clear();
        for (const auto& item : ui.value("announcements").toArray()) {
            m_announcements.append(item.toString());
        }
    }
    return true;
}
