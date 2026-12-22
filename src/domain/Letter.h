#ifndef LETTER_H
#define LETTER_H

#include <QPointF>
#include <QString>

#include "Types.h"

class Letter
{
public:
    explicit Letter(const QString &id,
                    const QString &targetAddress,
                    const QPointF &initialPosition = QPointF());

    bool pickUp();
    bool launch(const QPointF &position, const QPointF &velocity);
    void updatePosition(qreal dt);
    void windForce(qreal liftAcceleration, qreal maxUpwardSpeed, qreal dt);
    bool land(const QPointF &position);
    bool recover();
    void relocate(const QPointF &position);
    bool markDelivered();
    bool canRecover(const QPointF &birdPosition) const;
    void reset();

    QString id() const;
    QString targetAddress() const;
    LetterState state() const;
    QPointF position() const;
    QPointF lastPosition() const;
    QPointF velocity() const;
    qreal landedDuration() const;

private:
    QString m_id;
    QString m_targetAddress;
    LetterState m_state = LetterState::PendingPickup;
    QPointF m_position;
    QPointF m_lastPosition;
    QPointF m_velocity;
    qreal m_landedDuration = 0.0;
};

#endif // LETTER_H
