#pragma once
#include <QString>
#include <QStringList>

class McbgConfig {
public:
    static McbgConfig& instance();
    bool loadFromDisk(const QString& jsonPath);

    QString launcherName() const { return m_launcherName; }
    QString launcherVersion() const { return m_launcherVersion; }
    QString serverName() const { return m_serverName; }
    QString serverAddress() const { return m_serverAddress; }
    quint16 serverPort() const { return m_serverPort; }
    int maxPlayers() const { return m_maxPlayers; }
    QString minecraftVersion() const { return m_minecraftVersion; }
    QString forgeVersion() const { return m_forgeVersion; }
    int requiredJavaMajor() const { return m_requiredJavaMajor; }
    int defaultMinRamMb() const { return m_defaultMinRamMb; }
    int defaultMaxRamMb() const { return m_defaultMaxRamMb; }
    bool autoJoin() const { return m_autoJoin; }
    bool closeLauncherOnLaunch() const { return m_closeLauncherOnLaunch; }
    QString discordInvite() const { return m_discordInvite; }
    QString seasonTitle() const { return m_seasonTitle; }
    QString seasonSubtitle() const { return m_seasonSubtitle; }
    QStringList announcements() const { return m_announcements; }

private:
    McbgConfig() = default;
    QString m_launcherName = "MCBG CLIENT";
    QString m_launcherVersion = "1.0.0";
    QString m_serverName = "MCBG BATTLEGROUNDS";
    QString m_serverAddress = "mcbg.kr";
    quint16 m_serverPort = 25565;
    int m_maxPlayers = 50;
    QString m_minecraftVersion = "1.20.1";
    QString m_forgeVersion = "47.4.10";
    int m_requiredJavaMajor = 17;
    int m_defaultMinRamMb = 2048;
    int m_defaultMaxRamMb = 4096;
    bool m_autoJoin = true;
    bool m_closeLauncherOnLaunch = true;
    QString m_discordInvite = "https://discord.gg/mcbg";
    QString m_seasonTitle = "SEASON 1 : ERANGEL DROP";
    QString m_seasonSubtitle = "최후의 1인이 되어 치킨을 획득하라!";
    QStringList m_announcements;
};
