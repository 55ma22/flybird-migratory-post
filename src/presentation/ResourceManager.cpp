#include "ResourceManager.h"

#include <QColor>
#include <QDebug>

ResourceManager::ResourceManager() = default;

bool ResourceManager::preload(const QStringList &paths)
{
    bool allPresent = true;
    for (const QString &path : paths) {
        if (pixmap(path).isNull()) {
            allPresent = false;
        }
    }
    return allPresent;
}

const QPixmap &ResourceManager::pixmap(const QString &path)
{
    const auto cached = m_cache.constFind(path);
    if (cached != m_cache.constEnd()) {
        return cached.value();
    }

    ensureFallback();

    QPixmap loaded(path);
    if (loaded.isNull()) {
        if (path != QStringLiteral(":/assets/common/missing_placeholder.png")
            && !m_missing.contains(path)) {
            m_missing.append(path);
            qWarning() << "Missing resource:" << path;
        }
        loaded = m_fallback;
    }

    m_cache.insert(path, loaded);
    return m_cache.constFind(path).value();
}

QStringList ResourceManager::missingKeys() const
{
    return m_missing;
}

void ResourceManager::clear()
{
    m_cache.clear();
    m_missing.clear();
}

void ResourceManager::ensureFallback()
{
    if (!m_fallback.isNull()) {
        return;
    }

    m_fallback = QPixmap(QStringLiteral(":/assets/common/missing_placeholder.png"));
    if (m_fallback.isNull()) {
        m_fallback = QPixmap(32, 32);
        m_fallback.fill(QColor(255, 0, 255));
    }
}
