#ifndef WINDSOURCE_H
#define WINDSOURCE_H

#include <QPointF>
#include <QString>

#include "WindField.h"

class WindSource
{
public:
    WindSource(const QString &id,
               const QPointF &markerPosition,
               const WindField &fixedField,
               qreal radius,
               qreal refreshSeconds);

    QString id() const;
    QPointF markerPosition() const;
    const WindField &fixedField() const;
    qreal radius() const;
    qreal refreshSeconds() const;

    bool collect();
    void update(qreal dt);
    void reset();

    bool isAvailable() const;
    bool isOnCooldown() const;
    qreal refreshRemaining() const;

private:
    QString m_id;
    QPointF m_markerPosition;
    WindField m_fixedField;
    qreal m_radius = 36.0;
    qreal m_refreshSeconds = 8.0;
    qreal m_refreshRemaining = 0.0;
    bool m_available = true;
};

#endif // WINDSOURCE_H
