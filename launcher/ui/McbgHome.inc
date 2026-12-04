{
    const QString assets =
        APPLICATION->applicationDirPath() + "/mcbg_assets";

    QFile configFile(assets + "/mcbg_config.json");
    QJsonObject config;
    if (configFile.open(QIODevice::ReadOnly))
        config = QJsonDocument::fromJson(configFile.readAll()).object();

    const auto serverConfig = config.value("server").toObject();
    const auto uiConfig = config.value("ui").toObject();
    const auto links = config.value("links").toObject();

    const QString host =
        serverConfig.value("address").toString("mcbg.kr");
    const int port =
        serverConfig.value("port").toInt(25565);

    const QString id = "MCBG_BATTLEGROUNDS";

    auto* home = new QWidget(ui->centralWidget);
    home->setObjectName("MCBGHome");

    // MCBG_UI_V5

    home->setStyleSheet(R"(
        QWidget#MCBGHome {
            background:#141518;
            font-family:"Malgun Gothic";
        }
        QWidget#SideBar {
            background:#1C1D21;
        }
        QWidget#Panel {
            background:#232428;
            border-radius:12px;
        }
        QWidget#TopBar {
            background:#191A1D;
            border-bottom:1px solid #303135;
        }
        QWidget#Hero {
            background:#32343B;
            border-radius:14px;
        }
        QLabel {
            background:transparent;
            color:#EEEEEF;
            font-size:13px;
        }
        QPushButton {
            background:#303136;
            color:#EEEEEF;
            border:1px solid #414247;
            border-radius:8px;
            padding:10px 14px;
            font-size:14px;
        }
        QPushButton:hover {
            background:#414247;
        }
        QPushButton#Nav {
            background:transparent;
            border:none;
            text-align:left;
            padding:15px 16px;
            font-size:16px;
        }
        QPushButton#Nav:hover {
            background:#303136;
        }
        QPushButton#Selected {
            background:#42392C;
            border-left:3px solid #E9BA68;
            color:#F3D18F;
            text-align:left;
            padding:15px;
            font-size:16px;
            font-weight:bold;
        }
        QPushButton#Play {
            background:qlineargradient(
                x1:0,y1:0,x2:0,y2:1,
                stop:0 #F6D48D,
                stop:1 #DDA144);
            color:#231C11;
            border:1px solid #F4D89C;
            border-radius:10px;
            min-height:55px;
            font-size:25px;
            font-weight:900;
        }
        QPushButton#Play:hover {
            background:#FFE0A0;
        }
        QPushButton#AccountButton {
            background:#292A2E;
            border:1px solid #434449;
            border-radius:8px;
            font-weight:bold;
            padding:10px 20px;
        }
        QPushButton:disabled {
            color:#737478;
            background:#292A2D;
        }
    )");

    auto* layout = new QHBoxLayout(home);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);

    auto makeButton = [home](const QString& text) {
        auto* b = new QPushButton(text,home);
        b->setCursor(Qt::PointingHandCursor);
        return b;
    };

    auto makeLabel = [](const QString& text,QWidget* parent,
                        const QString& css) {
        auto* l = new QLabel(text,parent);
        l->setTextFormat(Qt::PlainText);
        l->setWordWrap(true);
        l->setStyleSheet(css);
        return l;
    };

    // LEFT NAVIGATION

    auto* side = new QWidget(home);
    side->setObjectName("SideBar");
    side->setFixedWidth(190);

    auto* sideLayout = new QVBoxLayout(side);
    sideLayout->setContentsMargins(10,22,10,15);
    sideLayout->setSpacing(8);

    // MCBG_BRAND_V1

    auto* brandRow = new QHBoxLayout();
    brandRow->setSpacing(9);

    auto* crownLogo = new QLabel(side);
    crownLogo->setFixedSize(42,48);
    crownLogo->setAlignment(Qt::AlignCenter);
    crownLogo->setPixmap(
        QIcon(assets + "/icons/brand.svg").pixmap(42,42));

    auto* brandText = new QVBoxLayout();
    brandText->setSpacing(1);

    auto* brandTitle = makeLabel(
        "MCBG",side,
        "font-size:27px;font-weight:900;color:white;");

    auto* brandSubtitle = makeLabel(
        "MINECRAFT\nBATTLEGROUNDS",side,
        "font-size:9px;color:#A5A5AA;");

    brandTitle->setWordWrap(false);
    brandSubtitle->setWordWrap(false);

    brandText->addWidget(brandTitle);
    brandText->addWidget(brandSubtitle);

    brandRow->addWidget(crownLogo);
    brandRow->addLayout(brandText,1);

    sideLayout->addLayout(brandRow);
    sideLayout->addSpacing(24);

    auto* homeTab = makeButton(QStringLiteral("⌂    홈"));
    homeTab->setObjectName("Selected");
    sideLayout->addWidget(homeTab);

    auto* infoTab = makeButton(QStringLiteral("◇    게임 정보"));
    auto* eventTab = makeButton(QStringLiteral("☆    대회 / 이벤트"));
    auto* rankTab = makeButton(QStringLiteral("▥    랭킹"));
    auto* guideTab = makeButton(QStringLiteral("▤    가이드"));
    auto* discord = makeButton(QStringLiteral("◎    고객지원"));

    for (auto* b : {infoTab,eventTab,rankTab,guideTab,discord}) {
        b->setObjectName("Nav");
        sideLayout->addWidget(b);
    }

    sideLayout->addStretch();

    auto* advanced = makeButton(QStringLiteral("고급 관리"));
    advanced->setObjectName("Nav");
    advanced->hide();
    sideLayout->addWidget(advanced);

    sideLayout->addWidget(makeLabel(
        "MCBG CLIENT",side,
        "color:#77787F;font-size:11px;"));

    layout->addWidget(side);

    // RIGHT CONTENT

    auto* body = new QWidget(home);
    auto* bodyLayout = new QVBoxLayout(body);
    bodyLayout->setContentsMargins(16,0,16,14);
    bodyLayout->setSpacing(13);

    auto* top = new QWidget(body);
    top->setObjectName("TopBar");

    auto* topLayout = new QHBoxLayout(top);
    topLayout->setContentsMargins(8,7,8,7);

    auto* player = makeLabel(
        QStringLiteral("로그인 전"),top,
        "color:#A3A4AA;font-size:12px;");

    auto* account = makeButton(QStringLiteral("로그인"));
    account->setObjectName("AccountButton");

    auto* settings = makeButton(QStringLiteral("게임 설정"));
    auto* settingsTop = makeButton(QStringLiteral("⚙"));

    topLayout->addWidget(makeLabel(
        QStringLiteral("MCBG 런처"),top,
        "color:#A0A1A7;font-size:15px;"));

    // MCBG_FRAME_V1
    class McbgDragArea final : public QLabel {
    public:
        using QLabel::QLabel;

    protected:
        void mousePressEvent(QMouseEvent* event) override {
            if (event->button() == Qt::LeftButton) {
                auto* handle = window()->windowHandle();
                if (handle && handle->startSystemMove()) {
                    event->accept();
                    return;
                }
            }
            QLabel::mousePressEvent(event);
        }

        void mouseDoubleClickEvent(QMouseEvent* event) override {
            if (event->button() == Qt::LeftButton) {
                if (window()->isMaximized())
                    window()->showNormal();
                else
                    window()->showMaximized();

                event->accept();
                return;
            }
            QLabel::mouseDoubleClickEvent(event);
        }
    };

    auto* dragArea = new McbgDragArea(top);
    dragArea->setMinimumHeight(36);
    topLayout->addWidget(dragArea,1);
    topLayout->addWidget(player);
    topLayout->addWidget(account);
    topLayout->addWidget(settingsTop);

    auto* minimizeWindow = new QPushButton(
        QStringLiteral("−"),top);

    auto* maximizeWindow = new QPushButton(
        QStringLiteral("□"),top);

    auto* closeWindow = new QPushButton(
        QStringLiteral("×"),top);

    for (auto* b :
         {minimizeWindow,maximizeWindow,closeWindow}) {

        b->setFixedSize(36,36);
        b->setCursor(Qt::PointingHandCursor);

        b->setStyleSheet(R"(
            QPushButton {
                background:transparent;
                border:none;
                border-radius:6px;
                color:#C8C8CC;
                font-size:22px;
                padding:0px;
            }
            QPushButton:hover {
                background:#38393E;
                color:white;
            }
        )");

        topLayout->addWidget(b);
    }

    closeWindow->setStyleSheet(R"(
        QPushButton {
            background:transparent;
            color:#CCCCCC;
            border:none;
            border-radius:6px;
            font-size:25px;
            padding:0px;
        }
        QPushButton:hover {
            background:#C83242;
            color:white;
        }
    )");

    minimizeWindow->setToolTip(
        QStringLiteral("최소화"));

    maximizeWindow->setToolTip(
        QStringLiteral("최대화 / 복원"));

    closeWindow->setToolTip(
        QStringLiteral("종료"));

    connect(minimizeWindow,&QPushButton::clicked,
        this,[this]() { showMinimized(); });

    connect(maximizeWindow,&QPushButton::clicked,
        this,[this]() {
            if (isMaximized())
                showNormal();
            else
                showMaximized();
        });

    connect(closeWindow,&QPushButton::clicked,
        this,[this]() { close(); });

    bodyLayout->addWidget(top);

    // HERO BANNER

    auto* hero = new QWidget(body);
    hero->setObjectName("Hero");
    hero->setMinimumHeight(285);

    QString bg = assets + "/branding/home_bg.png";
    if (!QFile::exists(bg))
        bg = assets + "/branding/login_bg.png";

    if (QFile::exists(bg)) {
        hero->setStyleSheet(QStringLiteral(
            "QWidget#Hero {"
            "border-image:url(\"%1\") 0 0 0 0 stretch stretch;"
            "border-radius:14px;"
            "}").arg(bg));
    }

    auto* heroLayout = new QHBoxLayout(hero);
    heroLayout->setContentsMargins(24,24,24,24);

    auto* heroLeft = new QVBoxLayout();

    heroLeft->addStretch();

    heroLeft->addWidget(makeLabel(
        "MCBG\nBATTLEGROUNDS",hero,
        "font-size:36px;font-weight:900;color:white;"));

    heroLeft->addWidget(makeLabel(
        QStringLiteral("Minecraft로 즐기는 배틀로얄,\n최후의 생존자가 되어라."),
        hero,"font-size:16px;color:#FFFFFF;"));

    heroLeft->addSpacing(10);

    heroLeft->addWidget(makeLabel(
        QStringLiteral("배틀로얄 생존전  |  다양한 맵과 모드"),
        hero,"font-size:13px;color:#E8E8E8;"));

    heroLayout->addLayout(heroLeft,3);
    heroLayout->addStretch(1);

    auto* heroRight = new QVBoxLayout();
    heroRight->addStretch();

    auto* play = makeButton(QStringLiteral("▶  게임 시작"));
    play->setObjectName("Play");
    play->setMinimumWidth(220);
    heroRight->addWidget(play);

    auto* version = makeLabel(
        "Forge 1.20.1 (MCBG)",hero,
        "font-size:12px;color:white;");

    version->setAlignment(Qt::AlignCenter);
    heroRight->addWidget(version);

    heroLayout->addLayout(heroRight,2);
    bodyLayout->addWidget(hero);

    // INFORMATION CARDS

    auto* grid = new QGridLayout();
    grid->setSpacing(12);
    grid->setColumnStretch(0,3);
    grid->setColumnStretch(1,3);
    grid->setColumnStretch(2,2);

    auto makePanel = [body,makeLabel](
        const QString& title) {

        auto* panel = new QWidget(body);
        panel->setObjectName("Panel");

        auto* v = new QVBoxLayout(panel);
        v->setContentsMargins(16,14,16,14);
        v->setSpacing(8);

        v->addWidget(makeLabel(title,panel,
            "font-size:18px;font-weight:bold;"));

        return panel;
    };

    // MCBG_CARDS_V1

    auto addCardHeader = [this](
        QWidget* panel,
        const QString& title,
        const QString& details) {

        auto* v = static_cast<QVBoxLayout*>(panel->layout());
        auto* heading = v->itemAt(0)->widget();
        v->removeWidget(heading);

        auto* row = new QHBoxLayout();
        row->addWidget(heading);
        row->addStretch();

        auto* more = new QPushButton(
            QStringLiteral("전체 보기  >"),panel);

        more->setCursor(Qt::PointingHandCursor);

        more->setStyleSheet(R"(
            QPushButton {
                background:transparent;
                border:none;
                color:#A6A6AD;
                padding:2px;
                font-size:11px;
            }
            QPushButton:hover {
                color:#E9BA68;
            }
        )");

        row->addWidget(more);
        v->insertLayout(0,row);

        auto* line = new QWidget(panel);
        line->setFixedHeight(1);
        line->setStyleSheet("background:#36373B;");
        v->addWidget(line);

        connect(more,&QPushButton::clicked,this,
            [this,panel,title,details]() {
                QDialog dialog(this);
                dialog.setWindowTitle(title);
                dialog.resize(620,440);

                auto* layout = new QVBoxLayout(&dialog);

                auto* text = new QPlainTextEdit(&dialog);
                text->setReadOnly(true);

                const auto cloudDetails =
                    panel->property("mcbgCloudDetails");

                text->setPlainText(
                    cloudDetails.isValid()
                        ? cloudDetails.toString()
                        : details);

                layout->addWidget(text,1);

                auto* closeButton = new QPushButton(
                    QStringLiteral("닫기"),&dialog);

                layout->addWidget(closeButton);

                connect(closeButton,&QPushButton::clicked,
                    &dialog,&QDialog::accept);

                dialog.exec();
            });
    };

    // MCBG_CLOUD_SYNC_V1

    auto* newsPanel = makePanel(QStringLiteral("공지사항"));

    addCardHeader(
        newsPanel,
        QStringLiteral("공지사항"),
        QStringLiteral("등록된 공지사항이 없습니다."));

    auto* newsRows = new QWidget(newsPanel);
    auto* newsRowsLayout = new QVBoxLayout(newsRows);

    newsRowsLayout->setContentsMargins(0,0,0,0);
    newsRowsLayout->setSpacing(8);

    auto* syncLabel = makeLabel(
        QStringLiteral("클라우드 연결 중..."),
        newsPanel,
        "font-size:10px;color:#999999;");

    newsPanel->layout()->addWidget(newsRows);
    newsPanel->layout()->addWidget(syncLabel);

    auto renderNotices = [
        newsPanel,newsRows,newsRowsLayout,makeLabel
    ](const QJsonArray& items) {

        while (auto* item = newsRowsLayout->takeAt(0)) {
            delete item->widget();
            delete item;
        }

        QStringList details;
        int shown = 0;

        for (const auto& entry : items) {

            const auto obj = entry.toObject();

            const QString category =
                obj.value("category").toString(
                    QStringLiteral("안내"));

            const QString title =
                obj.value("title").toString();

            const QString body =
                obj.value("body").toString();

            if (title.isEmpty())
                continue;

            details.append(
                "[" + category + "] " + title +
                "\n\n" + body);

            if (shown >= 3)
                continue;

            auto* row = new QWidget(newsRows);
            auto* h = new QHBoxLayout(row);

            h->setContentsMargins(0,4,0,4);
            h->setSpacing(8);

            auto* tag = new QLabel(
                category.left(5),row);

            tag->setTextFormat(Qt::PlainText);
            tag->setFixedWidth(42);
            tag->setAlignment(Qt::AlignCenter);

            tag->setStyleSheet(
                "background:#51432E;"
                "color:#EAC681;"
                "border-radius:5px;"
                "padding:4px;font-size:11px;");

            auto* headline = makeLabel(
                title.size() > 35
                    ? title.left(35) + "..."
                    : title,
                row,
                "font-size:12px;color:#DDDDDF;");

            headline->setToolTip(
                (title + "\n\n" + body).toHtmlEscaped());

            h->addWidget(tag);
            h->addWidget(headline,1);

            newsRowsLayout->addWidget(row);
            ++shown;
        }

        if (details.isEmpty()) {
            details.append(
                QStringLiteral(
                    "등록된 공지사항이 없습니다."));

            newsRowsLayout->addWidget(
                makeLabel(
                    details.first(),
                    newsRows,
                    "color:#AAAAAA;"));
        }

        newsPanel->setProperty(
            "mcbgCloudDetails",
            details.join("\n\n----------------\n\n"));
    };

    QJsonArray localNotices;

    for (const auto& entry :
         uiConfig.value("announcements").toArray()) {

        QJsonObject item;

        item.insert("category",
            QStringLiteral("안내"));

        item.insert("title",entry.toString());
        localNotices.append(item);
    }

    renderNotices(localNotices);

    auto* cloudNetwork =
        new QNetworkAccessManager(newsPanel);

    auto refreshCloud = [
        cloudNetwork,newsPanel,
        syncLabel,renderNotices
    ]() {

        if (cloudNetwork->property("busy").toBool())
            return;

        cloudNetwork->setProperty("busy",true);

        QNetworkRequest req{
            QUrl("https://cloud.mcbg.kr/api/notices")
        };

        req.setTransferTimeout(8000);

        req.setAttribute(
            QNetworkRequest::RedirectPolicyAttribute,
            QNetworkRequest::SameOriginRedirectPolicy);

        req.setRawHeader("Accept","application/json");

        auto* reply = cloudNetwork->get(req);

        QTimer::singleShot(10000,reply,[reply]() {
            if (reply->isRunning())
                reply->abort();
        });

        QObject::connect(
            reply,&QNetworkReply::finished,
            newsPanel,
            [reply,cloudNetwork,
             syncLabel,renderNotices]() {

                cloudNetwork->setProperty("busy",false);

                const auto payload = reply->readAll();

                const bool ok =
                    reply->error() ==
                        QNetworkReply::NoError &&
                    reply->attribute(
                        QNetworkRequest::HttpStatusCodeAttribute
                    ).toInt() == 200;

                reply->deleteLater();

                const auto doc =
                    QJsonDocument::fromJson(payload);

                if (!ok || !doc.isObject() ||
                    !doc.object().value("notices").isArray()) {

                    syncLabel->setText(
                        QStringLiteral(
                            "클라우드 연결 실패 · 기존 공지 표시"));

                    syncLabel->setStyleSheet(
                        "font-size:10px;color:#D6A05D;");

                    return;
                }

                renderNotices(
                    doc.object().value("notices").toArray());

                syncLabel->setText(
                    QStringLiteral("● 클라우드 동기화 완료"));

                syncLabel->setStyleSheet(
                    "font-size:10px;color:#55D779;");
            });
    };

    auto* cloudTimer = new QTimer(newsPanel);

    QObject::connect(
        cloudTimer,&QTimer::timeout,
        newsPanel,refreshCloud);

    cloudTimer->start(30000);

    QTimer::singleShot(
        0,newsPanel,refreshCloud);

    grid->addWidget(newsPanel,0,0);
    auto addThumbnail = [assets,makeLabel](
        QWidget* panel,
        const QString& filename,
        const QString& title,
        const QString& description) {

        auto* row = new QWidget(panel);
        auto* h = new QHBoxLayout(row);

        h->setContentsMargins(0,5,0,5);
        h->setSpacing(10);

        QPixmap image(assets + "/branding/" + filename);

        if (!image.isNull()) {
            auto* thumb = new QLabel(row);
            thumb->setFixedSize(92,76);

            auto scaled = image.scaled(
                92,76,Qt::KeepAspectRatioByExpanding,
                Qt::SmoothTransformation);

            thumb->setPixmap(scaled.copy(
                (scaled.width()-92)/2,
                (scaled.height()-76)/2,
                92,76));

            h->addWidget(thumb);
        }

        auto* texts = new QVBoxLayout();
        texts->setSpacing(5);

        texts->addWidget(makeLabel(title,row,
            "font-size:16px;font-weight:bold;"));

        texts->addWidget(makeLabel(description,row,
            "color:#B0B1B7;font-size:12px;"));

        texts->addStretch();

        h->addLayout(texts,1);
        panel->layout()->addWidget(row);
    };

    auto* updatePanel = makePanel(
        QStringLiteral("업데이트"));

    addCardHeader(
        updatePanel,
        QStringLiteral("업데이트"),
        QStringLiteral("클라이언트 개발 중\n자동 업데이트 시스템 준비 중"));

    addThumbnail(
        updatePanel,
        "update_thumb.png",
        "MCBG CLIENT",
        QStringLiteral("클라이언트 개발 및 업데이트 안내"));

    grid->addWidget(updatePanel,0,1);
    // MCBG_SERVER_LIVE_V1

    auto* serverPanel = makePanel(
        QStringLiteral("서버 상태"));

    auto* serverName = makeLabel(
        "MCBG.KR",serverPanel,
        "font-size:14px;font-weight:bold;");

    auto* serverStateLabel = makeLabel(
        QStringLiteral("서버 연결 확인 중..."),
        serverPanel,
        "color:#E9BA68;font-weight:bold;");

    auto* populationLabel = makeLabel(
        "-- / --",serverPanel,
        "font-size:25px;font-weight:bold;color:white;");

    auto* bar = new QProgressBar(serverPanel);
    bar->setRange(0,100);
    bar->setValue(0);
    bar->setTextVisible(false);
    bar->setFixedHeight(7);

    bar->setStyleSheet(R"(
        QProgressBar {
            background:#404146;
            border:none;
            border-radius:3px;
        }
        QProgressBar::chunk {
            background:#E9BA68;
            border-radius:3px;
        }
    )");

    serverPanel->layout()->addWidget(serverName);
    serverPanel->layout()->addWidget(serverStateLabel);
    serverPanel->layout()->addWidget(populationLabel);
    serverPanel->layout()->addWidget(bar);

    serverPanel->layout()->addWidget(makeLabel(
        QStringLiteral("15초마다 자동 갱신"),
        serverPanel,
        "font-size:10px;color:#929399;"));

    auto appendVar = [](QByteArray& data,quint32 value) {
        do {
            quint32 byte = value & 0x7F;
            value >>= 7;
            if (value)
                byte |= 0x80;
            data.append(char(byte));
        } while (value);
    };

    auto readVar = [](const QByteArray& data,
                      int& pos,quint32& value) {
        int offset = pos;
        value = 0;

        for (int i=0;i<5;++i) {
            if (offset >= data.size())
                return false;

            quint32 byte =
                static_cast<unsigned char>(data.at(offset++));

            if (i == 4 && (byte & 0xF0))
                return false;

            value |= (byte & 0x7F) << (7*i);

            if (!(byte & 0x80)) {
                pos = offset;
                return true;
            }
        }

        return false;
    };

    auto refreshServer = [
        serverPanel,serverStateLabel,
        populationLabel,bar,
        host,port,appendVar,readVar
    ]() {
        auto* socket = new QTcpSocket(serverPanel);
        socket->setReadBufferSize(262144);

        auto done = std::make_shared<bool>(false);
        auto buffer = std::make_shared<QByteArray>();

        auto finish = [
            socket,done,serverStateLabel,
            populationLabel,bar
        ](bool ok,int online,int maximum) {

            if (*done)
                return;

            *done = true;

            if (ok) {
                serverStateLabel->setText(
                    QStringLiteral("● 온라인"));

                serverStateLabel->setStyleSheet(
                    "color:#55D779;font-weight:bold;");

                if (online >= 0 && maximum > 0) {
                    populationLabel->setText(
                        QString::number(online) +
                        " / " + QString::number(maximum));

                    bar->setRange(0,maximum);
                    bar->setValue(qBound(0,online,maximum));
                } else {
                    populationLabel->setText("-- / --");
                    bar->setRange(0,100);
                    bar->setValue(0);
                }

            } else {
                serverStateLabel->setText(
                    QStringLiteral("● 응답 없음"));

                serverStateLabel->setStyleSheet(
                    "color:#E36B6B;font-weight:bold;");

                populationLabel->setText("-- / --");
                bar->setValue(0);
            }

            socket->abort();
            socket->deleteLater();
        };

        QObject::connect(
            socket,&QTcpSocket::connected,
            socket,[socket,host,port,appendVar]() {

                QByteArray handshake;
                QByteArray address = host.toUtf8();

                appendVar(handshake,0);
                appendVar(handshake,763);
                appendVar(handshake,address.size());

                handshake.append(address);

                handshake.append(char((port >> 8) & 0xFF));
                handshake.append(char(port & 0xFF));

                appendVar(handshake,1);

                QByteArray packet;
                appendVar(packet,handshake.size());
                packet.append(handshake);

                packet.append(char(1));
                packet.append(char(0));

                socket->write(packet);
            });

        QObject::connect(
            socket,&QTcpSocket::readyRead,
            socket,[socket,buffer,readVar,finish,done]() {

                if (*done)
                    return;

                buffer->append(socket->readAll());

                if (buffer->size() > 262144) {
                    finish(false,-1,-1);
                    return;
                }

                int pos = 0;
                quint32 length = 0;

                if (!readVar(*buffer,pos,length))
                    return;

                if (length == 0 || length > 262144) {
                    finish(false,-1,-1);
                    return;
                }

                if (buffer->size()-pos < int(length))
                    return;

                QByteArray body =
                    buffer->mid(pos,int(length));

                int offset = 0;
                quint32 packetId = 0;
                quint32 jsonLength = 0;

                if (!readVar(body,offset,packetId) ||
                    packetId != 0 ||
                    !readVar(body,offset,jsonLength) ||
                    jsonLength >
                        quint32(body.size()-offset)) {

                    finish(false,-1,-1);
                    return;
                }

                auto doc = QJsonDocument::fromJson(
                    body.mid(offset,int(jsonLength)));

                if (!doc.isObject()) {
                    finish(false,-1,-1);
                    return;
                }

                auto players = doc.object()
                    .value("players").toObject();

                finish(
                    true,
                    players.value("online").toInt(-1),
                    players.value("max").toInt(-1));
            });

        QObject::connect(
            socket,&QTcpSocket::errorOccurred,
            socket,[finish](QAbstractSocket::SocketError) {
                finish(false,-1,-1);
            });

        QTimer::singleShot(5000,socket,[finish]() {
            finish(false,-1,-1);
        });

        socket->connectToHost(host,quint16(port));
    };

    auto* serverRefreshTimer = new QTimer(serverPanel);

    QObject::connect(
        serverRefreshTimer,&QTimer::timeout,
        serverPanel,refreshServer);

    serverRefreshTimer->start(15000);

    QTimer::singleShot(0,serverPanel,refreshServer);

    grid->addWidget(serverPanel,0,2);


    auto* eventPanel = makePanel(
        QStringLiteral("이벤트"));

    addCardHeader(
        eventPanel,
        QStringLiteral("이벤트"),
        QStringLiteral("현재 등록된 이벤트가 없습니다."));

    addThumbnail(
        eventPanel,
        "event_thumb.png",
        "MCBG EVENT",
        QStringLiteral("새로운 이벤트 소식을 확인하세요."));

    grid->addWidget(eventPanel,1,0);
    auto* quickPanel = makePanel(QStringLiteral("빠른 시작"));

    auto* guide = makeButton(QStringLiteral("시작 가이드"));
    auto* folder = makeButton(QStringLiteral("게임 폴더"));

    quickPanel->layout()->addWidget(guide);
    quickPanel->layout()->addWidget(folder);

    grid->addWidget(quickPanel,1,1);

    auto* gamePanel = makePanel(QStringLiteral("게임 설정 정보"));

    gamePanel->layout()->addWidget(makeLabel(
        "Minecraft 1.20.1\nForge 47.4.10",
        gamePanel,"color:#D6D6DA;"));

    auto* status = makeLabel(
        QStringLiteral("게임 실행 준비 전"),
        gamePanel,"color:#A0A1A7;font-size:12px;");

    gamePanel->layout()->addWidget(status);
    gamePanel->layout()->addWidget(settings);

    grid->addWidget(gamePanel,1,2);

    bodyLayout->addLayout(grid,1);

    bodyLayout->addWidget(makeLabel(
        "MCBG Client - Unofficial Prism Launcher Fork",
        body,"font-size:10px;color:#77787F;"));

    layout->addWidget(body,1);

    connect(settingsTop,&QPushButton::clicked,
        settings,&QPushButton::click);

    connect(infoTab,&QPushButton::clicked,this,[this,host,port]() {
        QMessageBox::information(this,"MCBG",
            QStringLiteral("서버 주소: ") + host + ":" +
            QString::number(port) + "\nForge 1.20.1");
    });

    auto showGuide = [this]() {
        QMessageBox::information(this,"MCBG",
            QStringLiteral("1. Microsoft 계정 로그인\n"
                           "2. 게임 시작 버튼 클릭\n"
                           "3. 필수 모드 설치 후 서버 접속"));
    };

    connect(guide,&QPushButton::clicked,this,showGuide);
    connect(guideTab,&QPushButton::clicked,this,showGuide);

    connect(eventTab,&QPushButton::clicked,this,[this]() {
        QMessageBox::information(this,"MCBG",
            QStringLiteral("현재 등록된 이벤트가 없습니다."));
    });

    connect(rankTab,&QPushButton::clicked,this,[this]() {
        QMessageBox::information(this,"MCBG",
            QStringLiteral("랭킹 기능은 준비 중입니다."));
    });

    // MCBG_ICONS_V1

    auto applyIcon = [assets](QPushButton* button,
                              const QString& file,
                              const QString& text) {
        QIcon icon(assets + "/icons/" + file + ".svg");

        if (icon.pixmap(24,24).isNull())
            return;

        button->setIcon(icon);
        button->setIconSize(QSize(24,24));
        button->setText(text);
    };

    applyIcon(homeTab,"home",QStringLiteral("   홈"));
    applyIcon(infoTab,"game",QStringLiteral("   게임 정보"));
    applyIcon(eventTab,"trophy",QStringLiteral("   대회 / 이벤트"));
    applyIcon(rankTab,"rank",QStringLiteral("   랭킹"));
    applyIcon(guideTab,"guide",QStringLiteral("   가이드"));
    applyIcon(discord,"help",QStringLiteral("   고객지원"));
    applyIcon(account,"user",QStringLiteral("로그인"));

    // Align information cards consistently.
    for (auto* panel : {
        newsPanel,updatePanel,serverPanel,eventPanel
    }) {
        static_cast<QVBoxLayout*>(panel->layout())->addStretch();
    }

    // Improve banner text readability.
    for (int i=0;i<heroLeft->count();++i) {
        auto* widget = heroLeft->itemAt(i)->widget();

        if (!widget)
            continue;

        auto* shadow = new QGraphicsDropShadowEffect(widget);
        shadow->setBlurRadius(16);
        shadow->setColor(QColor(0,0,0,220));
        shadow->setOffset(0,2);
        widget->setGraphicsEffect(shadow);
    }

    ui->horizontalLayout->addWidget(home);

    auto showHome = [this,home]() {
        setProperty("mcbgHomeActive", true);
        home->show();
        view->hide();
        ui->mainToolBar->hide();
        ui->instanceToolBar->hide();
        ui->newsToolBar->hide();
        ui->menuBar->hide();
        ui->menuBar->setMaximumHeight(0);
        ui->statusBar->hide();
        setWindowTitle("MCBG CLIENT");

        if (!(windowFlags() & Qt::FramelessWindowHint)) {
            setWindowFlag(Qt::FramelessWindowHint,true);
            show();
        }
    };

    auto* back = new QAction(
        QStringLiteral("MCBG 홈"),this);

    ui->mainToolBar->addAction(back);
    connect(back,&QAction::triggered,this,showHome);

    connect(advanced,&QPushButton::clicked,
            this,[this,home]() {
        setProperty("mcbgHomeActive", false);
        home->hide();
        view->show();
        ui->mainToolBar->show();
        ui->instanceToolBar->show();
        ui->statusBar->show();
        ui->menuBar->setMaximumHeight(16777215);
        ui->menuBar->show();

        setWindowFlag(Qt::FramelessWindowHint,false);
        show();
    });

    auto hasAccount = []() {
        auto acc = APPLICATION->accounts()->defaultAccount();
        return acc && acc->ownsMinecraft()
            && acc->accountType() != AccountType::Offline;
    };

    auto loginAccount = [this]() {
        if (~APPLICATION->capabilities() & Application::SupportsMSA) {
            QMessageBox::warning(this,"MCBG",
                QStringLiteral("Microsoft 로그인 설정을 확인해 주세요."));
            return;
        }

        auto acc = MSALoginDialog::newAccount(this);

        if (!acc)
            return;

        if (!acc->ownsMinecraft() ||
            acc->accountType() == AccountType::Offline) {
            QMessageBox::warning(this,"MCBG",
                QStringLiteral("마인크래프트를 구매한 계정이 필요해요."));
            return;
        }

        APPLICATION->accounts()->addAccount(acc);
        APPLICATION->accounts()->setDefaultAccount(acc);
    };

        connect(account,&QPushButton::clicked,
            this,[this,hasAccount,loginAccount]() {

        auto acc = APPLICATION->accounts()->defaultAccount();
        const bool ready = hasAccount();

        QDialog dlg(this);
        dlg.setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        dlg.setMinimumWidth(390);

        dlg.setObjectName("McbgAccountDialog");

        dlg.setStyleSheet(R"(
            QDialog#McbgAccountDialog {
                background:#181818;
                border:1px solid #454545;
            }
            QLabel {
                color:#F1F1F1;
                font-family:"Malgun Gothic";
                font-size:15px;
            }
            QWidget#ActiveCard {
                background:#242424;
                border:1px solid #3D3D3D;
                border-radius:10px;
            }
            QPushButton {
                background:#292929;
                color:white;
                border:1px solid #4D4D4D;
                border-radius:7px;
                min-height:40px;
                font-size:15px;
                padding:5px 14px;
            }
            QPushButton:hover {
                background:#414141;
            }
            QPushButton#Red {
                background:#C52D35;
                border:1px solid #EC696D;
            }
            QPushButton#Red:hover {
                background:#E33B45;
            }
            QPushButton#Green {
                background:#169B49;
                border:1px solid #58C981;
                min-height:50px;
                font-size:21px;
            }
            QPushButton#Green:hover {
                background:#20B65A;
            }
        )");

        auto* v = new QVBoxLayout(&dlg);
        v->setContentsMargins(22,20,22,22);
        v->setSpacing(15);

        auto* header = new QHBoxLayout();

        auto* title = new QLabel(QStringLiteral("계정"),&dlg);
        title->setStyleSheet("font-size:22px;font-weight:bold;");

        auto* close = new QPushButton("X",&dlg);
        close->setObjectName("Red");
        close->setFixedWidth(44);

        header->addWidget(title);
        header->addStretch();
        header->addWidget(close);
        v->addLayout(header);

        connect(close,&QPushButton::clicked,&dlg,&QDialog::reject);

        auto* caption = new QLabel(QStringLiteral("활성 계정"),&dlg);
        caption->setStyleSheet("font-size:12px;color:#A0A0A0;");
        v->addWidget(caption);

        auto* card = new QWidget(&dlg);
        card->setObjectName("ActiveCard");

        auto* cardLayout = new QHBoxLayout(card);

        auto* avatar = new QLabel("Java",card);
        avatar->setAlignment(Qt::AlignCenter);
        avatar->setFixedSize(58,58);
        avatar->setStyleSheet(
            "background:#383838;border:1px solid #686868;"
            "border-radius:6px;font-weight:bold;");

        auto* name = new QLabel(
            ready && acc
                ? acc->displayName()
                : QStringLiteral("연결된 계정이 없습니다."),
            card);

        name->setTextFormat(Qt::PlainText);
        name->setWordWrap(true);
        name->setStyleSheet("font-size:18px;font-weight:bold;");

        cardLayout->addWidget(avatar);
        cardLayout->addWidget(name,1);

        v->addWidget(card);

        if (ready) {
            auto* actions = new QHBoxLayout();

            auto* profile = new QPushButton(
                QStringLiteral("프로필"),&dlg);

            auto* logout = new QPushButton(
                QStringLiteral("로그아웃"),&dlg);

            logout->setObjectName("Red");

            actions->addWidget(profile);
            actions->addWidget(logout);
            v->addLayout(actions);

            connect(profile,&QPushButton::clicked,
                &dlg,[&dlg]() { dlg.done(2); });

            connect(logout,&QPushButton::clicked,
                &dlg,[&dlg]() { dlg.done(3); });
        }

        v->addSpacing(8);

        auto* add = new QPushButton(
            QStringLiteral("＋ 계정 추가"),&dlg);

        add->setObjectName("Green");
        v->addWidget(add);

        connect(add,&QPushButton::clicked,
            &dlg,[&dlg]() { dlg.done(4); });

        const int result = dlg.exec();

        if (result == 2) {
            on_actionManageAccounts_triggered();
        } else if (result == 3 && acc) {
            if (QMessageBox::question(this,"MCBG",
                    QStringLiteral("이 계정을 로그아웃할까요?"))
                    == QMessageBox::Yes) {

                auto* accounts = APPLICATION->accounts();

                for (int i=0;i<accounts->count();++i) {
                    if (accounts->at(i) == acc) {
                        accounts->removeAccount(
                            accounts->index(i,0,QModelIndex()));
                        break;
                    }
                }
            }
        } else if (result == 4) {
            loginAccount();
        }
    });

    connect(settings,&QPushButton::clicked,
            this,[this]() {
        on_actionSettings_triggered();
    });

    connect(folder,&QPushButton::clicked,
            this,[this,id]() {
        auto* inst = APPLICATION->instances()
            ->getInstanceById(id);

        if (inst)
            DesktopServices::openPath(
                inst->gameRoot(),true);
        else
            QMessageBox::information(this,"MCBG",
                QStringLiteral("게임을 먼저 실행해 주세요."));
    });

    connect(discord,&QPushButton::clicked,
            this,[this,links]() {
        QUrl url(links.value("discord_invite").toString());

        if (url.isValid() &&
            url.scheme() == "https" &&
            (url.host() == "discord.gg" ||
             url.host() == "discord.com"))
            DesktopServices::openUrl(url);
        else
            QMessageBox::information(this,"MCBG",
                QStringLiteral("디스코드 주소를 설정해 주세요."));
    });

    connect(play,&QPushButton::clicked,
            this,[this,id,assets,host,port,status,hasAccount,loginAccount]() {

        auto acc = APPLICATION->accounts()->defaultAccount();

        if (!hasAccount()) {
            loginAccount();
            return;
        }

        auto* list = APPLICATION->instances();
        auto* inst = list->getInstanceById(id);

        if (!inst) {
            if (list->primaryDir().isEmpty()) {
                QMessageBox::critical(this,"MCBG",
                    QStringLiteral("게임 설치 경로가 없습니다."));
                return;
            }

            const QString root =
                QDir(list->primaryDir()).filePath(id);

            if (!QDir().mkpath(root)) {
                QMessageBox::critical(this,"MCBG",
                    QStringLiteral("게임 폴더 생성 실패"));
                return;
            }

            auto write = [](const QString& path,
                            const QByteArray& data) {
                if (QFile::exists(path))
                    return true;
                QSaveFile f(path);
                return f.open(QIODevice::WriteOnly)
                    && f.write(data) == data.size()
                    && f.commit();
            };

            bool ok = write(root + "/instance.cfg",
                "InstanceType=OneSix\n"
                "name=MCBG BATTLEGROUNDS\n"
                "iconKey=default\n"
                "OverrideMemory=false\n");

            ok = ok && write(root + "/mmc-pack.json",R"(
{
    "formatVersion": 1,
    "components": [
        {
            "uid": "net.minecraft",
            "version": "1.20.1",
            "important": true
        },
        {
            "uid": "net.minecraftforge",
            "version": "47.4.10"
        }
    ]
}
)");

            if (!ok) {
                QMessageBox::critical(this,"MCBG",
                    QStringLiteral("게임 설정 파일 생성 실패"));
                return;
            }

            APPLICATION->settings()->set(
                "AutomaticJavaSwitch",true);
            APPLICATION->settings()->set(
                "AutomaticJavaDownload",true);

            list->loadList();
            inst = list->getInstanceById(id);
        }

        if (!inst || inst->isRunning()) {
            QMessageBox::information(this,"MCBG",
                QStringLiteral("게임 설치 또는 실행 상태를 확인해 주세요."));
            return;
        }

        if (!QDir().mkpath(inst->modsRoot())) {
            QMessageBox::critical(this,"MCBG",
                QStringLiteral("모드 폴더 생성 실패"));
            return;
        }

        QDir src(assets + "/automodpack");
        QDir dst(inst->modsRoot());

        QStringList jars = src.entryList(
            QStringList() << "*.jar",QDir::Files);

        QStringList installed = dst.entryList(
            QStringList() << "*automodpack*.jar",
            QDir::Files);

        if (installed.isEmpty()) {
            if (jars.size() != 1 ||
                !QFile::copy(
                    src.filePath(jars.first()),
                    dst.filePath(jars.first()))) {
                QMessageBox::critical(this,"MCBG",
                    QStringLiteral("AutoModpack 설치 실패"));
                return;
            }
        }

        const QString options =
            inst->gameRoot() + "/options.txt";

        if (!QFile::exists(options)) {
            if (!QFile::copy(
                    assets + "/default_options.txt",
                    options)) {
                QMessageBox::critical(this,"MCBG",
                    QStringLiteral("기본 키 설정 설치 실패"));
                return;
            }
        }

        auto target = std::make_shared<MinecraftTarget>(
            MinecraftTarget::parse(
                host + ":" + QString::number(port),false));

        status->setText(
            QStringLiteral("게임 실행 준비 중..."));

        if (!APPLICATION->launch(
                inst,LaunchMode::Normal,target,acc))
            status->setText(
                QStringLiteral("게임 실행 실패"));
    });

    auto* timer = new QTimer(home);

    connect(timer,&QTimer::timeout,home,
        [player,play,id,account,advanced,hasAccount]() {

        auto acc = APPLICATION->accounts()->defaultAccount();
        const bool ready = hasAccount();

        account->setText(ready && acc
            ? acc->displayName() + QStringLiteral("  ▼")
            : QStringLiteral("로그인"));

        player->setText(ready
            ? QStringLiteral("계정 연결 완료")
            : QStringLiteral("로그인 전"));

        advanced->setVisible(ready);
        advanced->setEnabled(ready);

        auto* inst = APPLICATION->instances()
            ->getInstanceById(id);

        play->setEnabled(!inst || !inst->isRunning());
    });

    timer->start(500);

    resize(1280,800);
    QTimer::singleShot(0,this,showHome);
}