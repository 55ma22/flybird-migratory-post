#include "WindSource.h"

#include <QtGlobal>

WindSource::WindSource(const QString &id,
                       const QPointF &markerPosition,
                       const WindField &fixedField,
                       qreal radius,
                       qreal refreshSeconds)
    : m_id(id)
    , m_markerPosition(markerPosition)
    , m_fixedField(fixedField)
    , m_radius(radius)
    , m_refreshSeconds(refreshSeconds)
{
}

QString WindSource::id() const
{
    return m_id;
}

QPointF WindSource::markerPosition() const
{
    return m_markerPosition;
}

const WindField &WindSource::fixedField() const
{
    return m_fixedField;
}

qreal WindSource::radius() const
{
    return m_radius;
}

qreal WindSource::refreshSeconds() const
{
    return m_refreshSeconds;
}

bool WindSource::collect()
{
    if (!m_available) {
        return false;
    }
    m_available = false;
    m_refreshRemaining = m_refreshSeconds;
    return true;
}

void WindSource::update(qreal dt)
{
    if (m_available || dt <= 0.0) {
        return;
    }
    m_refreshRemaining = qMax(0.0, m_refreshRemaining - dt);
    if (m_refreshRemaining <= 0.0) {
        m_available = true;
    }
}

void WindSource::reset()
{
    m_available = true;
    m_refreshRemaining = 0.0;
}

bool WindSource::isAvailable() const
{
    return m_available;
}

bool WindSource::isOnCooldown() const
{
    return !m_available;
}

qreal WindSource::refreshRemaining() const
{
    return m_refreshRemaining;
}
