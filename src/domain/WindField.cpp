#include "WindField.h"

#include "GameConstants.h"

#include <QtGlobal>

WindField::WindField(const QRectF &range, bool temporary, qreal lifeSeconds)
    : m_range(range)
    , m_temporary(temporary)
    , m_remainingLife(temporary ? lifeSeconds : 0.0)
{
}

bool WindField::contains(const QPointF &point) const
{
    return m_range.contains(point);
}

qreal WindField::liftFor(EntityType type) const
{
    return type == EntityType::Bird
        ? GameConstants::BirdWindLiftAcceleration
        : GameConstants::LetterWindLiftAcceleration;
}

void WindField::update(qreal dt)
{
    if (!m_temporary || dt <= 0.0) {
        return;
    }
    m_remainingLife = qMax(0.0, m_remainingLife - dt);
}

bool WindField::isTemporary() const
{
    return m_temporary;
}

bool WindField::isExpired() const
{
    return m_temporary && m_remainingLife <= 0.0;
}

QRectF WindField::range() const
{
    return m_range;
}

QPointF WindField::center() const
{
    return m_range.center();
}

qreal WindField::remainingLife() const
{
    return m_remainingLife;
}
