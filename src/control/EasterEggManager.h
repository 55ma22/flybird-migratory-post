#ifndef EASTEREGGMANAGER_H
#define EASTEREGGMANAGER_H

#include <QHash>
#include <QSet>
#include <QVector>
#include <QtGlobal>

#include "EasterEggCatalog.h"
#include "EventContext.h"

class EasterEggManager
{
public:
    EasterEggManager();

    void startRound(int levelId, bool isRetry);
    void resetRound(int levelId, bool isRetry);

    QVector<const EasterEggRule *> evaluate(GameEvent event, const EventContext &context);
    void recordShown(int eggId);
    void update(qreal dt);

    static int selectCandidate(const QVector<const EasterEggRule *> &candidates);

    const EasterEggCatalog &catalog() const;
    int levelId() const;
    bool isRoundActive() const;
    qreal uiCooldown() const;

    // Test/inspection helpers.
    int roundCount(int eggId) const;
    int sessionCount(int eggId) const;
    bool isShown(int eggId) const;

private:
    EasterEggCatalog m_catalog;
    int m_levelId = 0;
    bool m_roundActive = false;
    QHash<int, int> m_roundCounts;
    QHash<int, int> m_sessionCounts;
    QSet<int> m_roundShown;
    QSet<int> m_sessionShown;
    qreal m_uiCooldown = 0.0;
};

#endif // EASTEREGGMANAGER_H
