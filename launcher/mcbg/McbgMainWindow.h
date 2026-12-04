#pragma once
#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QProgressBar>
#include <QListWidget>
#include "minecraft/auth/MinecraftAccount.h"
#include "McbgBootstrapManager.h"
#include "McbgServerPinger.h"

class McbgMainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit McbgMainWindow(QWidget* parent = nullptr);

private slots:
    void onAccountListChanged();
    void onLoginClicked();
    void onLogoutClicked();
    void onPlayClicked();
    void onServerStatusUpdated(bool online, int onlinePlayers, int maxPlayers, int pingMs);
    void onBootstrapProgress(int percent, const QString& statusMessage);
    void onBootstrapFinished(bool success, const QString& errorMessage);
    void onGameStarted();
    void onGameExited(int exitCode);

private:
    void setupUi();
    void applyBattlegroundsStyle();
    void refreshAccountUi();

    QLabel* m_logoLabel = nullptr;
    QLabel* m_playerNameLabel = nullptr;
    QLabel* m_accountStatusLabel = nullptr;
    QPushButton* m_loginBtn = nullptr;
    QPushButton* m_logoutBtn = nullptr;
    QLabel* m_bannerLabel = nullptr;
    QListWidget* m_noticeList = nullptr;
    QLabel* m_serverStatusIndicator = nullptr;
    QLabel* m_serverPlayerCountLabel = nullptr;
    QLabel* m_progressStatusLabel = nullptr;
    QProgressBar* m_progressBar = nullptr;
    QPushButton* m_playButton = nullptr;

    McbgBootstrapManager* m_bootstrapper = nullptr;
    McbgServerPinger* m_serverPinger = nullptr;
    bool m_isGameRunning = false;
};
