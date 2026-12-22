#include "ScoreCounter.h"

#include "domain/GameConstants.h"

#include <QtMath>

int ScoreCounter::calculate(qreal remainingSeconds)
{
    m_currentScore = GameConstants::ScoreBase
        + static_cast<int>(qFloor(qMax(0.0, remainingSeconds)));
    return m_currentScore;
}

void ScoreCounter::resetCurrent()
{
    m_currentScore = 0;
}

int ScoreCounter::currentScore() const
{
    return m_currentScore;
}
