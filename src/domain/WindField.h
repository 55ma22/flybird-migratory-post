#ifndef WINDFIELD_H
#define WINDFIELD_H

#include <QPointF>
#include <QRectF>

#include "Types.h"

class WindField
{
public:
    WindField(const QRectF &range, bool temporary, qreal lifeSeconds = 0.0);

    bool contains(const QPointF &point) const;
    qreal liftFor(EntityType type) const;
    void update(qreal dt);

    bool isTemporary() const;
    bool isExpired() const;
    QRectF range() const;
    QPointF center() const;
    qreal remainingLife() const;

private:
    QRectF m_range;
    bool m_temporary = false;
    qreal m_remainingLife = 0.0;
};

#endif // WINDFIELD_H
