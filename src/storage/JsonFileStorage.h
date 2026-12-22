#ifndef JSONFILESTORAGE_H
#define JSONFILESTORAGE_H

#include "ISaveStorage.h"

#include <QString>

class JsonFileStorage : public ISaveStorage
{
public:
    explicit JsonFileStorage(const QString &path = QString());

    bool readRawBytes(QByteArray &out) override;
    bool writeRawBytes(const QByteArray &data) override;
    bool quarantineCorruptFile() override;
    QString path() const override;
    bool exists() const override;

    static QString defaultPath();

private:
    QString m_path;
};

#endif // JSONFILESTORAGE_H
