#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <QHash>
#include <QObject>
#include <QString>
#include <QStringList>

class QSoundEffect;

class AudioManager : public QObject
{
public:
    explicit AudioManager(QObject *parent = nullptr);

    bool preload(const QStringList &names);
    void play(const QString &name);
    void stopAll();

    bool isEnabled() const;
    void setEnabled(bool enabled);
    QStringList missingNames() const;

private:
    QHash<QString, QSoundEffect *> m_effects;
    QStringList m_missing;
    bool m_enabled = true;
};

#endif // AUDIOMANAGER_H
