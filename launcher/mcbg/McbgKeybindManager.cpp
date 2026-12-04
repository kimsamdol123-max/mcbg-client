#include "McbgKeybindManager.h"
#include <QFile>
#include <QTextStream>
#include <QMap>

void McbgKeybindManager::applyInitialKeybindsIfNeeded(const QString& gameDir, const QString& defaultOptionsPath) {
    const QString markerPath = gameDir + "/.mcbg_keys_initialized";
    if (QFile::exists(markerPath)) {
        return;
    }
    restoreDefaultKeybinds(gameDir, defaultOptionsPath);
    QFile marker(markerPath);
    if (marker.open(QIODevice::WriteOnly)) {
        marker.write("initialized=1\n");
    }
}

bool McbgKeybindManager::restoreDefaultKeybinds(const QString& gameDir, const QString& defaultOptionsPath) {
    QFile defFile(defaultOptionsPath);
    if (!defFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QMap<QString, QString> defaultKeys;
    QTextStream in(&defFile);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith('#') || !line.contains(':')) continue;
        int sep = line.indexOf(':');
        defaultKeys[line.left(sep)] = line.mid(sep + 1);
    }

    const QString optionsPath = gameDir + "/options.txt";
    QMap<QString, QString> currentOptions;
    QFile optFile(optionsPath);
    if (optFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream optIn(&optFile);
        while (!optIn.atEnd()) {
            QString line = optIn.readLine().trimmed();
            int sep = line.indexOf(':');
            if (sep > 0) {
                currentOptions[line.left(sep)] = line.mid(sep + 1);
            }
        }
        optFile.close();
    }

    for (auto it = defaultKeys.constBegin(); it != defaultKeys.constEnd(); ++it) {
        currentOptions[it.key()] = it.value();
    }

    if (!optFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return false;
    }
    QTextStream out(&optFile);
    for (auto it = currentOptions.constBegin(); it != currentOptions.constEnd(); ++it) {
        out << it.key() << ":" << it.value() << "\n";
    }
    return true;
}
