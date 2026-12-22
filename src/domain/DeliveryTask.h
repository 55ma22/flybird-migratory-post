#ifndef DELIVERYTASK_H
#define DELIVERYTASK_H

#include <QPointF>
#include <QString>
#include <QStringList>

#include <memory>
#include <vector>

#include "Letter.h"

class DeliveryTask
{
public:
    explicit DeliveryTask(int levelId = 1);

    bool resetRound(int levelId);
    bool load(const QStringList &ids);
    void startRound();
    bool selectLetter(const QString &id);
    Letter *launchCurrent(const QPointF &origin, const QPointF &velocity);
    bool recoverLetter(const QString &id);
    bool markDelivered(const QString &id);

    // Both return true while the challenge still has time left.
    bool advanceTime(qreal seconds);
    bool applyPenalty(qreal seconds);

    // Marks that all three letters have been delivered and the bird is back
    // at the post office. Only valid after all letters are delivered.
    bool markReturned();
    bool markSettled();

    const std::vector<std::unique_ptr<Letter>> &letters() const;
    const Letter *letter(const QString &id) const;
    Letter *letter(const QString &id);
    const Letter *currentLetter() const;
    Letter *currentLetter();

    QString currentLetterId() const;
    qreal remainingTime() const;
    int carriedCount() const;
    int deliveredCount() const;
    int letterCount() const;
    int levelId() const;
    bool started() const;
    bool returned() const;
    bool settled() const;
    bool timeExpired() const;
    bool canSucceed() const;

private:
    QString firstCarriedId() const;

    int m_levelId = 1;
    std::vector<std::unique_ptr<Letter>> m_letters;
    qreal m_remainingTime = 180.0;
    QString m_currentLetterId;
    bool m_started = false;
    bool m_returned = false;
    bool m_settled = false;
};

#endif // DELIVERYTASK_H
