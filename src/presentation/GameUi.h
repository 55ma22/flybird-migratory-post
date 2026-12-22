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

#include <array>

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

class AudioManager;
class Bird;
class DeliveryTask;
class Level;
class ResourceManager;
class WindField;

class GameUi : public QObject
{
    Q_OBJECT

public:
    explicit GameUi(QGraphicsView *view, ResourceManager *resources, AudioManager *audio,
                    QObject *parent = nullptr);
    ~GameUi() override;

    void bind(QGraphicsScene *scene);
    void showMainMenu(int unlockedLevel, const std::array<int, 3> &bestScores);
    void showHelp();
    void setSoundEnabled(bool enabled);
    void showLoadout(const Level *level, const DeliveryTask *task);
    void showStatusBar(int score, qreal remainingTime, int carriedCount,
                       bool hasStoredWind, const QString &targetAddress,
                       int deliveredCount = 0);
    void showPause();
    void showResult(bool success, int score, const QString &reason);
    void showHint(const QString &text);
    void showFeedback(const QString &eggCode, const QString &text);
    bool isHintVisible() const;
    void showError(const QString &text);
    void clearOverlays();
    void clearWorld();
    void syncWorld(const Level *level, const DeliveryTask *task, const Bird *bird,
                   const WindField *tempWindField = nullptr);
    void relayout();

signals:
    void levelSelected(int levelId);
    void quitRequested();
    void loadoutSubmitted(const QStringList &ids);
    void loadoutCancelled();
    void resumeRequested();
    void retryRequested();
    void mainMenuRequested();
    void helpRequested();
    void helpClosed();
    void soundToggleRequested();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void buildOverlay();
    void buildMenuPanel();
    void buildLoadoutPanel();
    void buildPausePanel();
    void buildResultPanel();
    void buildHelpPanel();
    void updateLevelButtons(int unlockedLevel, const std::array<int, 3> &bestScores);
    void applyStyle();
    void rebuildLoadoutRows(const Level *level, const DeliveryTask *task);
    void updateLoadoutButtons();
    void clearLayout(QLayout *layout);
    void hideAllPanels();
    void setHudVisible(bool visible);
    void buildWorld(const Level *level, const DeliveryTask *task, const Bird *bird,
                    const WindField *tempWindField);
    void updateWorld(const Level *level, const DeliveryTask *task, const Bird *bird,
                     const WindField *tempWindField);
    void addWorldItem(QGraphicsItem *item);
    QPixmap birdPixmap(const QString &pose) const;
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
    AudioManager *m_audio = nullptr;

    QWidget *m_overlay = nullptr;
    QLabel *m_menuBackdrop = nullptr;
    QWidget *m_centerArea = nullptr;
    QFrame *m_hudBar = nullptr;
    QLabel *m_scoreLabel = nullptr;
    QLabel *m_timeLabel = nullptr;
    QLabel *m_carriedLabel = nullptr;
    QLabel *m_deliveredLabel = nullptr;
    QLabel *m_windIcon = nullptr;
    QLabel *m_targetLabel = nullptr;
    QPushButton *m_hudSoundButton = nullptr;
    QFrame *m_hintBar = nullptr;
    QLabel *m_hintLabel = nullptr;
    QTimer *m_hintTimer = nullptr;
    QLabel *m_bubble = nullptr;
    QTimer *m_bubbleTimer = nullptr;

    QFrame *m_menuPanel = nullptr;
    QFrame *m_loadoutPanel = nullptr;
    QFrame *m_pausePanel = nullptr;
    QFrame *m_resultPanel = nullptr;
    QFrame *m_helpPanel = nullptr;
    QLabel *m_menuMessage = nullptr;
    QList<QPushButton *> m_levelButtons;
    QPushButton *m_menuHelpButton = nullptr;
    QPushButton *m_menuSoundButton = nullptr;
    QPushButton *m_pauseHelpButton = nullptr;
    QPushButton *m_helpBackButton = nullptr;
    bool m_soundEnabled = true;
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
    QGraphicsPixmapItem *m_birdGlowItem = nullptr;
    QGraphicsPixmapItem *m_tempWindFieldItem = nullptr;
    QHash<QString, QGraphicsPixmapItem *> m_letterItems;
    QHash<QString, QGraphicsPixmapItem *> m_mailboxItems;
    QHash<QString, QGraphicsPixmapItem *> m_windSourceItems;
    QString m_birdPose;

    const Level *m_level = nullptr;
    const DeliveryTask *m_task = nullptr;
    const Bird *m_bird = nullptr;
};

#endif // GAMEUI_H
