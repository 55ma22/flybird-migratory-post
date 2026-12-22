#ifndef ISAVESTORAGE_H
#define ISAVESTORAGE_H

#include <QByteArray>
#include <QString>

class ISaveStorage
{
public:
    virtual ~ISaveStorage() = default;

    virtual bool readRawBytes(QByteArray &out) = 0;
    virtual bool writeRawBytes(const QByteArray &data) = 0;
    virtual bool quarantineCorruptFile() = 0;
    virtual QString path() const = 0;
    virtual bool exists() const = 0;
};

#endif // ISAVESTORAGE_H
