#pragma once
#include <QString>

class McbgKeybindManager {
public:
    static void applyInitialKeybindsIfNeeded(const QString& gameDir, const QString& defaultOptionsPath);
    static bool restoreDefaultKeybinds(const QString& gameDir, const QString& defaultOptionsPath);
};
