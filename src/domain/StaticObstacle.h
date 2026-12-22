#ifndef STATICOBSTACLE_H
#define STATICOBSTACLE_H

#include <QPointF>
#include <QRectF>
#include <QString>

#include "Types.h"

class StaticObstacle
{
public:
    StaticObstacle(const QString &id,
                   const QRectF &bounds,
                   bool topSafe = false,
                   const QString &recoveryPointId = QString());

    QString id() const;
    QRectF bounds() const;
    bool topSafe() const;
    QString recoveryPointId() const;

    ContactSide contactSide(const QRectF &rect) const;
    bool contains(const QPointF &point) const;

private:
    QString m_id;
    QRectF m_bounds;
    bool m_topSafe = false;
    QString m_recoveryPointId;
};

#endif // STATICOBSTACLE_H
