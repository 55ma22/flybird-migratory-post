#ifndef EASTEREGGCATALOG_H
#define EASTEREGGCATALOG_H

#include <QString>
#include <QVector>

#include "GameEvent.h"

struct EasterEggRule
{
    int id = 0;
    QString code;
    GameEvent event = GameEvent::EnterLevel;
    int threshold = 1;
    bool crossRetry = false;
    QString line;
    QString audioId;
};

class EasterEggCatalog
{
public:
    EasterEggCatalog();

    bool loadDefaultRules();
    QVector<const EasterEggRule *> byEvent(GameEvent event) const;
    const EasterEggRule *rule(int eggId) const;
    const QVector<EasterEggRule> &rules() const;
    int count() const;

private:
    QVector<EasterEggRule> m_rules;
};

#endif // EASTEREGGCATALOG_H
