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

int ScoreCounter::updateBest(int level, int score)
{
    if (level < 1 || level > 3) {
        return 0;
    }
    const std::size_t index = static_cast<std::size_t>(level - 1);
    if (score > m_bestScores[index]) {
        m_bestScores[index] = score;
    }
    return m_bestScores[index];
}

int ScoreCounter::bestScore(int level) const
{
    if (level < 1 || level > 3) {
        return 0;
    }
    return m_bestScores[static_cast<std::size_t>(level - 1)];
}

std::array<int, 3> ScoreCounter::bestScores() const
{
    return m_bestScores;
}

void ScoreCounter::setBestScores(const std::array<int, 3> &scores)
{
    m_bestScores = scores;
}
