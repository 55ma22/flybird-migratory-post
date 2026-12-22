#include "GameClock.h"

#include "domain/GameConstants.h"

#include <QtGlobal>

GameClock::GameClock() = default;

void GameClock::start()
{
    m_timer.start();
    m_running = true;
}

void GameClock::pause()
{
    m_running = false;
}

void GameClock::resume()
{
    if (!m_running) {
        m_timer.restart();
        m_running = true;
    }
}

void GameClock::reset()
{
    m_running = false;
    m_timer.invalidate();
}

bool GameClock::isRunning() const
{
    return m_running;
}

qreal GameClock::takeDt()
{
    if (!m_running || !m_timer.isValid()) {
        return 0.0;
    }
    const qint64 nanoseconds = m_timer.nsecsElapsed();
    m_timer.restart();
    const qreal seconds = static_cast<qreal>(nanoseconds) / 1000000000.0;
    return qBound(0.0, seconds, GameConstants::MaxFrameSeconds);
}
