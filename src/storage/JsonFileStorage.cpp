#include "JsonFileStorage.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QStandardPaths>

JsonFileStorage::JsonFileStorage(const QString &path)
    : m_path(path.isEmpty() ? defaultPath() : path)
{
}

bool JsonFileStorage::readRawBytes(QByteArray &out)
{
    QFile file(m_path);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return false;
    }
    out = file.readAll();
    return file.error() == QFileDevice::NoError;
}

bool JsonFileStorage::writeRawBytes(const QByteArray &data)
{
    const QFileInfo info(m_path);
    if (!QDir().mkpath(info.absolutePath())) {
        return false;
    }

    QSaveFile file(m_path);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    if (file.write(data) != data.size()) {
        file.cancelWriting();
        return false;
    }
    return file.commit();
}

bool JsonFileStorage::quarantineCorruptFile()
{
    if (!QFile::exists(m_path)) {
        return false;
    }

    const QString stamp = QDateTime::currentDateTimeUtc().toString(QStringLiteral("yyyyMMdd-HHmmss"));
    QString backupPath = QStringLiteral("%1.corrupt-%2").arg(m_path, stamp);
    for (int suffix = 1; QFile::exists(backupPath) && suffix < 100; ++suffix) {
        backupPath = QStringLiteral("%1.corrupt-%2-%3").arg(m_path, stamp).arg(suffix);
    }
    return QFile::copy(m_path, backupPath);
}

QString JsonFileStorage::path() const
{
    return m_path;
}

bool JsonFileStorage::exists() const
{
    return QFileInfo::exists(m_path);
}

QString JsonFileStorage::defaultPath()
{
    const QString base = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    if (base.isEmpty()) {
        return QStringLiteral("save.json");
    }
    return QDir(base).filePath(QStringLiteral("MigratoryPost/save.json"));
}
