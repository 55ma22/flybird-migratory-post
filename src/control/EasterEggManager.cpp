#include "EasterEggManager.h"

#include <algorithm>

EasterEggManager::EasterEggManager()
    : m_catalog()
{
}

void EasterEggManager::startRound(int levelId, bool isRetry)
{
    if (!isRetry || levelId != m_levelId) {
        m_sessionCounts.clear();
        m_sessionShown.clear();
    }

    m_roundCounts.clear();
    m_roundShown.clear();
    m_levelId = levelId;
    m_roundActive = true;
}

void EasterEggManager::resetRound(int levelId, bool isRetry)
{
    startRound(levelId, isRetry);
}

QVector<const EasterEggRule *> EasterEggManager::evaluate(GameEvent event,
                                                          const EventContext &context)
{
    Q_UNUSED(context);

    QVector<const EasterEggRule *> candidates;
    for (const EasterEggRule &rule : m_catalog.rules()) {
        if (rule.event != event) {
            continue;
        }

        const bool alreadyShown = rule.crossRetry
            ? m_sessionShown.contains(rule.id)
            : m_roundShown.contains(rule.id);
        if (alreadyShown) {
            continue;
        }

        int &count = rule.crossRetry ? m_sessionCounts[rule.id] : m_roundCounts[rule.id];
        ++count;
        if (count < rule.threshold || m_uiCooldown > 0.0) {
            continue;
        }

        candidates.append(&rule);
    }

    std::sort(candidates.begin(), candidates.end(),
              [](const EasterEggRule *left, const EasterEggRule *right) {
                  return left->id < right->id;
              });
    return candidates;
}

void EasterEggManager::recordShown(int eggId)
{
    const EasterEggRule *rule = m_catalog.rule(eggId);
    if (rule == nullptr) {
        return;
    }

    if (rule->crossRetry) {
        m_sessionShown.insert(eggId);
    } else {
        m_roundShown.insert(eggId);
    }
    m_uiCooldown = 8.0;
}

void EasterEggManager::update(qreal dt)
{
    if (dt > 0.0) {
        m_uiCooldown = qMax(0.0, m_uiCooldown - dt);
    }
}

int EasterEggManager::selectCandidate(const QVector<const EasterEggRule *> &candidates)
{
    if (candidates.isEmpty()) {
        return -1;
    }

    bool hasTen = false;
    bool hasEleven = false;
    int lowestId = candidates.first()->id;
    for (const EasterEggRule *rule : candidates) {
        hasTen = hasTen || rule->id == 10;
        hasEleven = hasEleven || rule->id == 11;
        lowestId = qMin(lowestId, rule->id);
    }
    if (hasTen && hasEleven) {
        return 11;
    }
    return lowestId;
}

const EasterEggCatalog &EasterEggManager::catalog() const
{
    return m_catalog;
}

int EasterEggManager::levelId() const
{
    return m_levelId;
}

bool EasterEggManager::isRoundActive() const
{
    return m_roundActive;
}

qreal EasterEggManager::uiCooldown() const
{
    return m_uiCooldown;
}

int EasterEggManager::roundCount(int eggId) const
{
    return m_roundCounts.value(eggId, 0);
}

int EasterEggManager::sessionCount(int eggId) const
{
    return m_sessionCounts.value(eggId, 0);
}

bool EasterEggManager::isShown(int eggId) const
{
    const EasterEggRule *rule = m_catalog.rule(eggId);
    if (rule == nullptr) {
        return false;
    }
    return rule->crossRetry ? m_sessionShown.contains(eggId) : m_roundShown.contains(eggId);
}
