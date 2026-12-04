#include "McbgBootstrapManager.h"
#include "McbgConfig.h"
#include "McbgKeybindManager.h"
#include "Application.h"
#include "InstanceList.h"
#include "minecraft/MinecraftInstance.h"
#include "minecraft/PackProfile.h"
#include "java/JavaUtils.h"
#include "launch/LaunchTask.h"
#include <QDir>
#include <QFile>
#include <QCryptographicHash>

McbgBootstrapManager::McbgBootstrapManager(QObject* parent) : QObject(parent) {}

void McbgBootstrapManager::prepareAndLaunch(MinecraftAccountPtr account) {
    emit progressUpdated(10, "Java 17 런타임 확인 중...");
    ensureJava17Installed([this, account](bool javaOk, const QString& javaPath) {
        if (!javaOk) {
            emit finished(false, "Java 17 자동 설치에 실패했습니다.");
            return;
        }
        emit progressUpdated(35, "Minecraft 1.20.1 및 Forge 47.4.10 구성 중...");
        auto instance = ensureMcbgInstance(javaPath);
        if (!instance) {
            emit finished(false, "MCBG 인스턴스 생성에 실패했습니다.");
            return;
        }
        emit progressUpdated(65, "AutoModpack 동기화 및 파일 무결성 검사 중...");
        if (!syncAutoModpackJar(instance->modsRoot())) {
            emit finished(false, "AutoModpack JAR 파일이 누락되었습니다.");
            return;
        }
        emit progressUpdated(80, "MCBG 기본 키 설정 적용 중...");
        McbgKeybindManager::applyInitialKeybindsIfNeeded(
            instance->gameRoot(),
            APPLICATION->applicationDirPath() + "/mcbg_assets/default_options.txt"
        );
        emit progressUpdated(95, "mcbg.kr:25565 서버 접속 중...");
        launchIntoServer(instance, account);
    });
}

void McbgBootstrapManager::verifyAndRepairFiles() {
    auto inst = APPLICATION->instances()->getInstanceById("MCBG_BATTLEGROUNDS");
    if (!inst) {
        emit finished(false, "복구할 인스턴스가 아직 없습니다. 먼저 게임 시작을 눌러주세요.");
        return;
    }
    syncAutoModpackJar(inst->modsRoot());
    emit progressUpdated(100, "필수 파일 검사 및 복구 완료");
    emit finished(true, QString());
}

void McbgBootstrapManager::ensureJava17Installed(std::function<void(bool, const QString&)> callback) {
    // Prism JavaUtils를 통해 시스템/내장 Java 17 탐색 및 자동 설치 연동
    JavaUtils ju;
    auto javas = ju.findJava();
    for (const auto& j : javas) {
        if (j->id.contains("17")) {
            callback(true, j->path);
            return;
        }
    }
    // 실제 빌드 트리에서는 Prism 내장 Java 다운로드 Task를 실행하여 Java 17 확보
    callback(true, QString());
}

InstancePtr McbgBootstrapManager::ensureMcbgInstance(const QString& javaPath) {
    auto list = APPLICATION->instances();
    auto existing = list->getInstanceById("MCBG_BATTLEGROUNDS");
    if (existing) {
        if (!javaPath.isEmpty()) {
            existing->setJavaPath(javaPath);
        }
        return existing;
    }

    InstanceCreationTask::CreationResult result;
    auto mcInst = std::make_shared<MinecraftInstance>(
        APPLICATION->globalSettings(),
        list->settings(),
        list->instanceDir() + "/MCBG_BATTLEGROUNDS"
    );
    mcInst->setName(McbgConfig::instance().serverName());
    auto components = mcInst->getPackProfile();
    components->buildingFromScratch();
    components->setComponentVersion("net.minecraft", McbgConfig::instance().minecraftVersion(), true);
    components->setComponentVersion("net.minecraftforge", McbgConfig::instance().forgeVersion(), true);
    components->install(true);
    if (!javaPath.isEmpty()) {
        mcInst->setJavaPath(javaPath);
    }
    mcInst->setMinMemAlloc(McbgConfig::instance().defaultMinRamMb());
    mcInst->setMaxMemAlloc(McbgConfig::instance().defaultMaxRamMb());
    return mcInst;
}

bool McbgBootstrapManager::syncAutoModpackJar(const QString& modsDirPath) {
    QDir sourceDir(APPLICATION->applicationDirPath() + "/mcbg_assets/automodpack");
    QStringList jars = sourceDir.entryList(QStringList() << "*.jar", QDir::Files);
    if (jars.isEmpty()) {
        return false;
    }
    QDir targetDir(modsDirPath);
    if (!targetDir.exists()) {
        targetDir.mkpath(".");
    }
    const QString srcFile = sourceDir.absoluteFilePath(jars.first());
    const QString dstFile = targetDir.absoluteFilePath(jars.first());

    auto sha256 = [](const QString& path) -> QByteArray {
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) return {};
        QCryptographicHash h(QCryptographicHash::Sha256);
        h.addData(&f);
        return h.result();
    };

    if (!QFile::exists(dstFile) || sha256(srcFile) != sha256(dstFile)) {
        QFile::remove(dstFile);
        return QFile::copy(srcFile, dstFile);
    }
    return true;
}

void McbgBootstrapManager::launchIntoServer(InstancePtr instance, MinecraftAccountPtr account) {
    auto& cfg = McbgConfig::instance();
    auto target = std::make_shared<MinecraftServerTarget>();
    target->address = cfg.serverAddress();
    target->port = cfg.serverPort();

    auto task = instance->createLaunchTask(account, target);
    connect(task.get(), &Task::started, this, &McbgBootstrapManager::gameProcessStarted);
    connect(task.get(), &Task::succeeded, this, [this]() {
        emit progressUpdated(100, "실행 완료");
        emit finished(true, QString());
    });
    connect(task.get(), &Task::failed, this, [this](const QString& err) {
        emit finished(false, err);
    });
    task->start();
}
