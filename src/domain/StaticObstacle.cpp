#include "StaticObstacle.h"

#include <QtGlobal>

StaticObstacle::StaticObstacle(const QString &id,
                               const QRectF &bounds,
                               bool topSafe,
                               const QString &recoveryPointId)
    : m_id(id)
    , m_bounds(bounds)
    , m_topSafe(topSafe)
    , m_recoveryPointId(recoveryPointId)
{
}

QString StaticObstacle::id() const
{
    return m_id;
}

QRectF StaticObstacle::bounds() const
{
    return m_bounds;
}

bool StaticObstacle::topSafe() const
{
    return m_topSafe;
}

QString StaticObstacle::recoveryPointId() const
{
    return m_recoveryPointId;
}

ContactSide StaticObstacle::contactSide(const QRectF &rect) const
{
    if (!rect.intersects(m_bounds)) {
        return ContactSide::None;
    }

    const qreal topOverlap = rect.bottom() - m_bounds.top();
    const qreal bottomOverlap = m_bounds.bottom() - rect.top();
    const qreal leftOverlap = rect.right() - m_bounds.left();
    const qreal rightOverlap = m_bounds.right() - rect.left();

    const qreal minimum = qMin(qMin(topOverlap, bottomOverlap),
                               qMin(leftOverlap, rightOverlap));

    // The OOD requires Top to win ties so safe top surfaces are usable.
    if (topOverlap <= minimum + 1e-9) {
        return ContactSide::Top;
    }
    if (leftOverlap <= minimum + 1e-9) {
        return ContactSide::Left;
    }
    if (rightOverlap <= minimum + 1e-9) {
        return ContactSide::Right;
    }
    return ContactSide::Bottom;
}

bool StaticObstacle::contains(const QPointF &point) const
{
    return m_bounds.contains(point);
}
