#ifndef GAMECLOCK_H
#define GAMECLOCK_H

#include <QElapsedTimer>
#include <QtGlobal>

class GameClock
{
public:
    GameClock();

    void start();
    void pause();
    void resume();
    void reset();

    bool isRunning() const;
    qreal takeDt();

private:
    QElapsedTimer m_timer;
    bool m_running = false;
};

#endif // GAMECLOCK_H
