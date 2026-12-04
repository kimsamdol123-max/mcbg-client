#include "McbgMainWindow.h"
#include "McbgConfig.h"
#include "Application.h"
#include "minecraft/auth/AccountList.h"
#include "ui/dialogs/MSALoginDialog.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDesktopServices>
#include <QUrl>
#include <QMessageBox>
#include <QPixmap>

McbgMainWindow::McbgMainWindow(QWidget* parent) : QMainWindow(parent) {
    setFixedSize(1120, 660);
    setupUi();
    applyBattlegroundsStyle();

    m_bootstrapper = new McbgBootstrapManager(this);
    m_serverPinger = new McbgServerPinger(this);

    auto accounts = APPLICATION->accounts();
    connect(accounts.get(), &AccountList::listChanged, this, &McbgMainWindow::onAccountListChanged);
    connect(accounts.get(), &AccountList::defaultAccountChanged, this, &McbgMainWindow::onAccountListChanged);

    connect(m_bootstrapper, &McbgBootstrapManager::progressUpdated, this, &McbgMainWindow::onBootstrapProgress);
    connect(m_bootstrapper, &McbgBootstrapManager::finished, this, &McbgBootstrapManager::onBootstrapFinished);
    connect(m_bootstrapper, &McbgBootstrapManager::gameProcessStarted, this, &McbgMainWindow::onGameStarted);
    connect(m_bootstrapper, &McbgBootstrapManager::gameProcessFinished, this, &McbgMainWindow::onGameExited);
    connect(m_serverPinger, &McbgServerPinger::statusUpdated, this, &McbgMainWindow::onServerStatusUpdated);

    refreshAccountUi();
    m_serverPinger->startPolling(McbgConfig::instance().serverAddress(), McbgConfig::instance().serverPort(), 10000);
}

void McbgMainWindow::setupUi() {
    auto* central = new QWidget(this);
    central->setObjectName("MainCanvas");
    setCentralWidget(central);

    auto* rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto* sidebar = new QWidget(this);
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(250);
    auto* sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(20, 24, 20, 24);
    sideLayout->setSpacing(14);

    m_logoLabel = new QLabel("MCBG\nBATTLEGROUNDS", this);
    m_logoLabel->setObjectName("BrandLogo");
    m_logoLabel->setAlignment(Qt::AlignCenter);
    QPixmap logoPix(APPLICATION->applicationDirPath() + "/mcbg_assets/branding/logo.png");
    if (!logoPix.isNull()) {
        m_logoLabel->setPixmap(logoPix.scaled(200, 72, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    sideLayout->addWidget(m_logoLabel);

    auto* navHomeBtn = new QPushButton("홈 / 배틀로얄", this);
    auto* navRepairBtn = new QPushButton("파일 검사 및 복구", this);
    auto* navDiscordBtn = new QPushButton("디스코드 바로가기", this);
    navHomeBtn->setObjectName("NavButtonActive");
    navRepairBtn->setObjectName("NavButton");
    navDiscordBtn->setObjectName("DiscordButton");

    sideLayout->addWidget(navHomeBtn);
    sideLayout->addWidget(navRepairBtn);
    sideLayout->addWidget(navDiscordBtn);
    sideLayout->addStretch();

    auto* profileCard = new QWidget(this);
    profileCard->setObjectName("ProfileCard");
    auto* profileLayout = new QVBoxLayout(profileCard);

    m_playerNameLabel = new QLabel("로그인 필요", this);
    m_playerNameLabel->setObjectName("PlayerName");
    m_accountStatusLabel = new QLabel("Microsoft 정품 계정", this);
    m_accountStatusLabel->setObjectName("AccountSub");
    m_loginBtn = new QPushButton("Microsoft 로그인", this);
    m_loginBtn->setObjectName("GoldOutlineButton");
    m_logoutBtn = new QPushButton("계정 변경 / 로그아웃", this);
    m_logoutBtn->setObjectName("SubActionButton");

    profileLayout->addWidget(m_playerNameLabel);
    profileLayout->addWidget(m_accountStatusLabel);
    profileLayout->addWidget(m_loginBtn);
    profileLayout->addWidget(m_logoutBtn);
    sideLayout->addWidget(profileCard);
    rootLayout->addWidget(sidebar);

    auto* rightArea = new QWidget(this);
    auto* rightLayout = new QVBoxLayout(rightArea);
    rightLayout->setContentsMargins(28, 24, 28, 24);
    rightLayout->setSpacing(18);

    m_bannerLabel = new QLabel(this);
    m_bannerLabel->setObjectName("SeasonBanner");
    m_bannerLabel->setFixedHeight(220);
    m_bannerLabel->setText(
        QString("<div style='padding:20px;'>"
                "<span style='color:#D4AF37; font-size:13px; font-weight:bold;'>MCBG CLIENT</span><br>"
                "<span style='color:#FFFFFF; font-size:28px; font-weight:900;'>%1</span><br>"
                "<span style='color:#CCCCCC; font-size:14px;'>%2</span></div>")
            .arg(McbgConfig::instance().seasonTitle(), McbgConfig::instance().seasonSubtitle()));
    rightLayout->addWidget(m_bannerLabel);

    auto* noticeHeader = new QLabel("공지사항", this);
    noticeHeader->setObjectName("SectionHeader");
    rightLayout->addWidget(noticeHeader);

    m_noticeList = new QListWidget(this);
    m_noticeList->setObjectName("NoticeList");
    for (const QString& line : McbgConfig::instance().announcements()) {
        m_noticeList->addItem(line);
    }
    rightLayout->addWidget(m_noticeList, 1);

    auto* bottomBar = new QWidget(this);
    bottomBar->setObjectName("BottomLaunchBar");
    auto* bottomLayout = new QHBoxLayout(bottomBar);
    bottomLayout->setContentsMargins(18, 14, 18, 14);

    auto* statusCol = new QVBoxLayout();
    m_serverStatusIndicator = new QLabel("● 서버 상태 확인 중...", this);
    m_serverPlayerCountLabel = new QLabel("접속 인원: - / 50명", this);
    m_progressStatusLabel = new QLabel("대기 중", this);
    m_progressBar = new QProgressBar(this);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    m_progressBar->setTextVisible(false);
    m_progressBar->setFixedHeight(6);

    statusCol->addWidget(m_serverStatusIndicator);
    statusCol->addWidget(m_serverPlayerCountLabel);
    statusCol->addWidget(m_progressStatusLabel);
    statusCol->addWidget(m_progressBar);
    bottomLayout->addLayout(statusCol, 1);

    m_playButton = new QPushButton("게임 시작", this);
    m_playButton->setObjectName("PlayButton");
    m_playButton->setFixedSize(260, 64);
    bottomLayout->addWidget(m_playButton);
    rightLayout->addWidget(bottomBar);
    rootLayout->addWidget(rightArea, 1);

    connect(m_loginBtn, &QPushButton::clicked, this, &McbgMainWindow::onLoginClicked);
    connect(m_logoutBtn, &QPushButton::clicked, this, &McbgMainWindow::onLogoutClicked);
    connect(m_playButton, &QPushButton::clicked, this, &McbgMainWindow::onPlayClicked);
    connect(navDiscordBtn, &QPushButton::clicked, this, []() {
        QDesktopServices::openUrl(QUrl(McbgConfig::instance().discordInvite()));
    });
    connect(navRepairBtn, &QPushButton::clicked, this, [this]() {
        m_bootstrapper->verifyAndRepairFiles();
    });
}

void McbgMainWindow::onAccountListChanged() {
    refreshAccountUi();
}

void McbgMainWindow::onLoginClicked() {
    auto account = MSALoginDialog::newAccount(this);
    if (account) {
        APPLICATION->accounts()->addAccount(account);
        APPLICATION->accounts()->setDefaultAccount(account);
        refreshAccountUi();
    }
}

void McbgMainWindow::onLogoutClicked() {
    auto accounts = APPLICATION->accounts();
    if (auto def = accounts->defaultAccount()) {
        accounts->removeAccount(def->internalId());
    }
    refreshAccountUi();
}

void McbgMainWindow::refreshAccountUi() {
    auto def = APPLICATION->accounts()->defaultAccount();
    if (def && def->ownsMinecraft()) {
        m_playerNameLabel->setText(def->profileName());
        m_accountStatusLabel->setText("정품 인증 완료");
        m_loginBtn->setVisible(false);
        m_logoutBtn->setVisible(true);
        m_playButton->setEnabled(!m_isGameRunning);
    } else if (def && !def->ownsMinecraft()) {
        m_playerNameLabel->setText("정품 계정 아님");
        m_accountStatusLabel->setText("Minecraft 정품 보유 필요");
        m_loginBtn->setVisible(false);
        m_logoutBtn->setVisible(true);
        m_playButton->setEnabled(false);
    } else {
        m_playerNameLabel->setText("로그인 필요");
        m_accountStatusLabel->setText("Microsoft 정품 계정");
        m_loginBtn->setVisible(true);
        m_logoutBtn->setVisible(false);
        m_playButton->setEnabled(false);
    }
}

void McbgMainWindow::onPlayClicked() {
    if (m_isGameRunning) return;
    auto acc = APPLICATION->accounts()->defaultAccount();
    if (!acc || !acc->ownsMinecraft()) {
        QMessageBox::warning(this, "로그인 필요", "Minecraft 정품 Microsoft 계정으로 로그인해 주세요.");
        return;
    }
    m_playButton->setEnabled(false);
    m_playButton->setText("준비 중...");
    m_bootstrapper->prepareAndLaunch(acc);
}

void McbgMainWindow::onServerStatusUpdated(bool online, int onlinePlayers, int maxPlayers, int pingMs) {
    if (online) {
        m_serverStatusIndicator->setText(QString("● 서버 온라인 (%1ms)").arg(pingMs));
        m_serverStatusIndicator->setStyleSheet("color: #4ADE80; font-weight: bold;");
        m_serverPlayerCountLabel->setText(QString("접속 인원: %1 / %2명").arg(onlinePlayers).arg(maxPlayers));
    } else {
        m_serverStatusIndicator->setText("● 서버 오프라인");
        m_serverStatusIndicator->setStyleSheet("color: #F87171; font-weight: bold;");
        m_serverPlayerCountLabel->setText(QString("접속 인원: 0 / %1명").arg(maxPlayers));
    }
}

void McbgMainWindow::onBootstrapProgress(int percent, const QString& statusMessage) {
    m_progressBar->setValue(percent);
    m_progressStatusLabel->setText(statusMessage);
}

void McbgMainWindow::onBootstrapFinished(bool success, const QString& errorMessage) {
    if (!success) {
        m_playButton->setEnabled(true);
        m_playButton->setText("게임 시작");
        QMessageBox::critical(this, "실행 오류", errorMessage);
    }
}

void McbgMainWindow::onGameStarted() {
    m_isGameRunning = true;
    m_playButton->setText("실행 중");
    if (McbgConfig::instance().closeLauncherOnLaunch()) {
        close();
    }
}

void McbgMainWindow::onGameExited(int exitCode) {
    m_isGameRunning = false;
    m_playButton->setEnabled(true);
    m_playButton->setText("게임 시작");
    if (exitCode != 0) {
        QMessageBox::warning(this, "종료 알림", QString("게임이 코드 %1로 종료되었습니다.").arg(exitCode));
    }
}

void McbgMainWindow::applyBattlegroundsStyle() {
    setStyleSheet(R"(
        QWidget#MainCanvas { background-color: #0D0E12; color: #F2F2F2; }
        QWidget#Sidebar { background-color: #14161D; border-right: 1px solid #2A2D38; }
        QLabel#BrandLogo { color: #D4AF37; font-size: 22px; font-weight: 900; }
        QPushButton#NavButton, QPushButton#NavButtonActive {
            text-align: left; padding: 12px 16px; border-radius: 6px; font-size: 14px; font-weight: bold; border: none;
        }
        QPushButton#NavButton { background-color: transparent; color: #A0A5B5; }
        QPushButton#NavButtonActive { background-color: #242014; color: #F5C542; border-left: 3px solid #D4AF37; }
        QPushButton#DiscordButton { background-color: #1C2033; color: #8EA1E1; padding: 11px 16px; border-radius: 6px; font-weight: bold; text-align: left; }
        QWidget#ProfileCard { background-color: #1A1D26; border: 1px solid #2E3240; border-radius: 8px; padding: 10px; }
        QLabel#PlayerName { color: #FFFFFF; font-size: 15px; font-weight: bold; }
        QLabel#AccountSub { color: #D4AF37; font-size: 12px; }
        QLabel#SeasonBanner { background-color: #181A22; border: 1px solid #3A321C; border-radius: 10px; }
        QLabel#SectionHeader { color: #D4AF37; font-size: 15px; font-weight: bold; }
        QListWidget#NoticeList { background-color: #14161D; border: 1px solid #262934; border-radius: 8px; padding: 8px; color: #E0E0E0; }
        QWidget#BottomLaunchBar { background-color: #14161D; border: 1px solid #2C281B; border-radius: 10px; }
        QPushButton#PlayButton {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #C59B27, stop:1 #F2C94C);
            color: #0B0C0E; font-size: 20px; font-weight: 900; border-radius: 8px; border: none;
        }
        QPushButton#GoldOutlineButton { background-color: #D4AF37; color: #0D0E12; font-weight: bold; padding: 8px; border-radius: 5px; }
        QPushButton#SubActionButton { background-color: #252936; color: #CCCCCC; padding: 6px; border-radius: 5px; font-size: 12px; }
        QProgressBar { background-color: #232631; border-radius: 3px; }
        QProgressBar::chunk { background-color: #D4AF37; border-radius: 3px; }
    )");
}
