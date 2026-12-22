#ifndef SCORECOUNTER_H
#define SCORECOUNTER_H

#include <QtGlobal>

#include <array>

class ScoreCounter
{
public:
    int calculate(qreal remainingSeconds);
    void resetCurrent();

    int currentScore() const;

    int updateBest(int level, int score);
    int bestScore(int level) const;
    std::array<int, 3> bestScores() const;
    void setBestScores(const std::array<int, 3> &scores);

private:
    int m_currentScore = 0;
    std::array<int, 3> m_bestScores = {0, 0, 0};
};

#endif // SCORECOUNTER_H
