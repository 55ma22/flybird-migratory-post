#include "AudioManager.h"

#include <QFile>
#include <QSoundEffect>
#include <QUrl>

AudioManager::AudioManager(QObject *parent)
    : QObject(parent)
{
}

bool AudioManager::preload(const QStringList &names)
{
    bool allPresent = true;
    for (const QString &name : names) {
        if (m_effects.contains(name)) {
            continue;
        }

        const QString resourcePath = QStringLiteral(":/assets/audio/%1.wav").arg(name);
        if (!QFile::exists(resourcePath)) {
            if (!m_missing.contains(name)) {
                m_missing.append(name);
            }
            allPresent = false;
            continue;
        }

        auto *effect = new QSoundEffect(this);
        effect->setSource(QUrl(QStringLiteral("qrc:/assets/audio/%1.wav").arg(name)));
        effect->setLoopCount(1);
        effect->setVolume(1.0);
        m_effects.insert(name, effect);
    }
    return allPresent;
}

void AudioManager::play(const QString &name)
{
    if (!m_enabled) {
        return;
    }
    QSoundEffect *effect = m_effects.value(name, nullptr);
    if (effect != nullptr) {
        effect->play();
    }
}

void AudioManager::stopAll()
{
    for (QSoundEffect *effect : m_effects) {
        effect->stop();
    }
}

bool AudioManager::isEnabled() const
{
    return m_enabled;
}

void AudioManager::setEnabled(bool enabled)
{
    m_enabled = enabled;
    if (!enabled) {
        stopAll();
    }
}

QStringList AudioManager::missingNames() const
{
    return m_missing;
}
