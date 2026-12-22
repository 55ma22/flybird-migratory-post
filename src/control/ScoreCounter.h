#ifndef SCORECOUNTER_H
#define SCORECOUNTER_H

#include <QtGlobal>

class ScoreCounter
{
public:
    int calculate(qreal remainingSeconds);
    void resetCurrent();

    int currentScore() const;

private:
    int m_currentScore = 0;
};

#endif // SCORECOUNTER_H
