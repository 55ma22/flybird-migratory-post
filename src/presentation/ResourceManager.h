#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include <QHash>
#include <QPixmap>
#include <QString>
#include <QStringList>

class ResourceManager
{
public:
    ResourceManager();

    bool preload(const QStringList &paths);
    const QPixmap &pixmap(const QString &path);
    QStringList missingKeys() const;
    void clear();

private:
    void ensureFallback();

    QHash<QString, QPixmap> m_cache;
    QStringList m_missing;
    QPixmap m_fallback;
};

#endif // RESOURCEMANAGER_H
