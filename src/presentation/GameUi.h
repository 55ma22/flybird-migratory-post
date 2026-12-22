#ifndef GAMEUI_H
#define GAMEUI_H

#include <QHash>
#include <QList>
#include <QObject>
#include <QPointF>
#include <QPixmap>
#include <QRectF>
#include <QString>
#include <QStringList>

#include <QGraphicsPixmapItem>

class QCheckBox;
class QEvent;
class QFrame;
class QGraphicsItem;
class QGraphicsScene;
class QGraphicsView;
class QLabel;
class QLayout;
class QPushButton;
class QTimer;
class QVBoxLayout;
class QWidget;

class Bird;
class DeliveryTask;
class Level;
class ResourceManager;

class GameUi : public QObject
{
    Q_OBJECT

public:
    explicit GameUi(QGraphicsView *view, ResourceManager *resources, QObject *parent = nullptr);
    ~GameUi() override;

    void bind(QGraphicsScene *scene);
    void showMainMenu();
    void showLoadout(const Level *level, const DeliveryTask *task);
    void showStatusBar(int score, qreal remainingTime, int carriedCount,
                       bool hasStoredWind, const QString &targetAddress,
                       int deliveredCount = 0);
    void showPause();
    void showResult(bool success, int score, const QString &reason);
    void showHint(const QString &text);
    void showError(const QString &text);
    void clearOverlays();
    void clearWorld();
    void syncWorld(const Level *level, const DeliveryTask *task, const Bird *bird);
    void relayout();

signals:
    void startGameRequested();
    void quitRequested();
    void loadoutSubmitted(const QStringList &ids);
    void loadoutCancelled();
    void resumeRequested();
    void retryRequested();
    void mainMenuRequested();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void buildOverlay();
    void buildMenuPanel();
    void buildLoadoutPanel();
    void buildPausePanel();
    void buildResultPanel();
    void applyStyle();
    void rebuildLoadoutRows(const Level *level, const DeliveryTask *task);
    void updateLoadoutButtons();
    void clearLayout(QLayout *layout);
    void hideAllPanels();
    void setHudVisible(bool visible);
    void buildWorld(const Level *level, const DeliveryTask *task, const Bird *bird);
    void updateWorld(const Level *level, const DeliveryTask *task, const Bird *bird);
    void addWorldItem(QGraphicsItem *item);
    QGraphicsPixmapItem *createPixmapItem(const QPixmap &pixmap,
                                          const QRectF &rect,
                                          qreal zValue) const;
    QGraphicsPixmapItem *createCenteredPixmapItem(const QPixmap &pixmap,
                                                  const QPointF &position,
                                                  qreal zValue) const;
    QLabel *makeTitle(const QString &text);
    QLabel *makeBodyLabel(const QString &text);
    QPushButton *makeButton(const QString &text);

    QGraphicsView *m_view = nullptr;
    QGraphicsScene *m_scene = nullptr;
    ResourceManager *m_resources = nullptr;

    QWidget *m_overlay = nullptr;
    QLabel *m_menuBackdrop = nullptr;
    QWidget *m_centerArea = nullptr;
    QFrame *m_hudBar = nullptr;
    QLabel *m_scoreLabel = nullptr;
    QLabel *m_timeLabel = nullptr;
    QLabel *m_carriedLabel = nullptr;
    QLabel *m_deliveredLabel = nullptr;
    QLabel *m_targetLabel = nullptr;
    QFrame *m_hintBar = nullptr;
    QLabel *m_hintLabel = nullptr;
    QTimer *m_hintTimer = nullptr;

    QFrame *m_menuPanel = nullptr;
    QFrame *m_loadoutPanel = nullptr;
    QFrame *m_pausePanel = nullptr;
    QFrame *m_resultPanel = nullptr;
    QLabel *m_menuMessage = nullptr;
    QLabel *m_loadoutTitle = nullptr;
    QLabel *m_loadoutInfo = nullptr;
    QWidget *m_loadoutList = nullptr;
    QVBoxLayout *m_loadoutListLayout = nullptr;
    QList<QCheckBox *> m_loadoutChecks;
    QStringList m_loadoutCheckIds;
    bool m_loadoutStarted = false;
    QPushButton *m_loadoutSubmit = nullptr;
    QPushButton *m_loadoutContinue = nullptr;
    QPushButton *m_loadoutBack = nullptr;
    QLabel *m_pauseInfo = nullptr;
    QLabel *m_resultTitle = nullptr;
    QLabel *m_resultReason = nullptr;
    QLabel *m_resultScore = nullptr;

    QList<QGraphicsItem *> m_worldItems;
    QGraphicsPixmapItem *m_birdItem = nullptr;
    QHash<QString, QGraphicsPixmapItem *> m_letterItems;
    QHash<QString, QGraphicsPixmapItem *> m_mailboxItems;

    const Level *m_level = nullptr;
    const DeliveryTask *m_task = nullptr;
    const Bird *m_bird = nullptr;
};

#endif // GAMEUI_H
