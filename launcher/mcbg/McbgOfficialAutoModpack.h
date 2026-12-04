// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <QByteArray>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QString>

namespace McbgOfficialAutoModpack {
inline bool sync(const QString& assetsDir, const QString& modsDir, QString* error = nullptr)
{
    const auto fail = [error](const QString& reason) {
        if (error) *error = reason;
        return false;
    };
    const QString name = QStringLiteral("automodpack-mc1.20.1-forge-4.0.7.jar");
    const QByteArray expected = QByteArray::fromHex("bfdabd369db011d028308cb380d184f602b89c643184e4b677f3864fdc641b2d");
    const auto hash = [](const QByteArray& bytes) {
        return QCryptographicHash::hash(bytes, QCryptographicHash::Sha256);
    };
    QFile source(QDir(assetsDir).filePath(name));
    if (!source.open(QIODevice::ReadOnly) || source.size() <= 0 || source.size() > 64 * 1024 * 1024)
        return fail(QStringLiteral("공식 AutoModpack 파일이 없거나 읽을 수 없습니다. 배포본을 다시 받아 주세요."));
    const QByteArray payload = source.readAll();
    if (source.error() != QFileDevice::NoError || hash(payload) != expected)
        return fail(QStringLiteral("공식 AutoModpack SHA-256 검증 실패. 게임을 시작하지 않습니다."));
    source.close();
    QDir target(modsDir);
    if (!target.mkpath(QStringLiteral(".")))
        return fail(QStringLiteral("모드 폴더 생성 실패"));
    const auto files = target.entryInfoList(QDir::Files | QDir::Hidden | QDir::System);
    for (const auto& file : files) {
        const QString n = file.fileName();
        if (!n.contains(QStringLiteral("automodpack"), Qt::CaseInsensitive) ||
            !n.endsWith(QStringLiteral(".jar"), Qt::CaseInsensitive)) continue;
        if (n != name || file.isSymLink())
            return fail(QStringLiteral("기존 AutoModpack 파일 충돌: %1\n게임을 종료한 상태에서 해당 파일을 mods 폴더 밖으로 옮긴 뒤 다시 시작해 주세요.").arg(n));
    }
    const QString destination = target.filePath(name);
    if (QFileInfo(destination).isSymLink())
        return fail(QStringLiteral("AutoModpack 대상 파일이 심볼릭 링크입니다."));
    QFile current(destination);
    if (current.exists()) {
        if (!current.open(QIODevice::ReadOnly))
            return fail(QStringLiteral("기존 AutoModpack을 읽을 수 없습니다."));
        QCryptographicHash existing(QCryptographicHash::Sha256);
        const bool matches = existing.addData(&current) && existing.result() == expected;
        current.close();
        if (matches) return true;
    }
    QSaveFile output(destination);
    output.setDirectWriteFallback(false);
    if (!output.open(QIODevice::WriteOnly))
        return fail(QStringLiteral("AutoModpack 교체 파일을 열 수 없습니다."));
    if (output.write(payload) != payload.size()) {
        output.cancelWriting();
        return fail(QStringLiteral("AutoModpack 파일 저장 실패"));
    }
    if (!output.commit())
        return fail(QStringLiteral("AutoModpack 파일 교체 실패"));
    return true;
}
}
