#pragma once
#include <QObject>
#include <QString>
#include <functional>
#include "minecraft/auth/MinecraftAccount.h"
#include "BaseInstance.h"

class McbgBootstrapManager : public QObject {
    Q_OBJECT
public:
    explicit McbgBootstrapManager(QObject* parent = nullptr);
    void prepareAndLaunch(MinecraftAccountPtr account);
    void verifyAndRepairFiles();

signals:
    void progressUpdated(int percent, const QString& statusMessage);
    void finished(bool success, const QString& errorMessage);
    void gameProcessStarted();
    void gameProcessFinished(int exitCode);

private:
    void ensureJava17Installed(std::function<void(bool, const QString&)> callback);
    InstancePtr ensureMcbgInstance(const QString& javaPath);
    bool syncAutoModpackJar(const QString& modsDirPath);
    void launchIntoServer(InstancePtr instance, MinecraftAccountPtr account);
};
