#ifndef EVENTCONTEXT_H
#define EVENTCONTEXT_H

#include <QPointF>
#include <QString>
#include <QtGlobal>

#include "GameEvent.h"

struct EventContext
{
    int levelId = 0;
    GameEvent event = GameEvent::EnterLevel;
    qreal roundTime = 0.0;
    qreal remainingTime = 0.0;
    int carriedCount = 0;
    int deliveredCount = 0;
    QPointF birdPosition;
    QString letterId;
    QString mailboxAddress;
    QString objectKey;
    bool isRetry = false;
};

#endif // EVENTCONTEXT_H
