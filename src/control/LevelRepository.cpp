#include "LevelRepository.h"

#include "domain/GameConstants.h"
#include "domain/Level.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSet>
#include <QtGlobal>

namespace {

bool readNumber(const QJsonObject &object, const QString &key, qreal &value)
{
    const QJsonValue candidate = object.value(key);
    if (!candidate.isDouble()) {
        return false;
    }
    value = candidate.toDouble();
    return true;
}

bool readString(const QJsonObject &object, const QString &key, QString &value)
{
    const QJsonValue candidate = object.value(key);
    if (!candidate.isString()) {
        return false;
    }
    value = candidate.toString();
    return true;
}

bool rectFromObject(const QJsonObject &object, QRectF &rectangle)
{
    qreal x = 0.0;
    qreal y = 0.0;
    qreal width = 0.0;
    qreal height = 0.0;
    if (!readNumber(object, QStringLiteral("x"), x)
        || !readNumber(object, QStringLiteral("y"), y)
        || !readNumber(object, QStringLiteral("width"), width)
        || !readNumber(object, QStringLiteral("height"), height)) {
        return false;
    }
    if (width <= 0.0 || height <= 0.0) {
        return false;
    }
    rectangle = QRectF(x, y, width, height);
    return true;
}

bool withinWorld(const QRectF &rectangle, const QSizeF &world)
{
    return rectangle.left() >= 0.0
        && rectangle.top() >= 0.0
        && rectangle.right() <= world.width()
        && rectangle.bottom() <= world.height();
}

void setError(QString *error, const QString &message)
{
    if (error != nullptr) {
        *error = message;
    }
}

} // namespace

LevelRepository::LevelRepository(const QString &basePath)
    : m_basePath(basePath)
{
}

std::unique_ptr<Level> LevelRepository::load(int levelId, QString *error) const
{
    if (error != nullptr) {
        error->clear();
    }
    if (levelId < 1 || levelId > GameConstants::LevelCount) {
        setError(error, QStringLiteral("关卡编号必须在 1～3 之间"));
        return nullptr;
    }

    const QString path = QStringLiteral("%1/level%2.json").arg(m_basePath).arg(levelId);
    QFile file(path);
    if (!file.exists()) {
        setError(error, QStringLiteral("找不到关卡配置：%1").arg(path));
        return nullptr;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        setError(error, QStringLiteral("无法读取关卡配置：%1").arg(path));
        return nullptr;
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        setError(error, QStringLiteral("关卡配置不是有效的 JSON 对象：%1").arg(parseError.errorString()));
        return nullptr;
    }

    const QJsonObject root = document.object();

    qreal fileLevelId = 0.0;
    if (!readNumber(root, QStringLiteral("id"), fileLevelId)
        || static_cast<int>(fileLevelId) != levelId) {
        setError(error, QStringLiteral("关卡配置中的 id 与请求的关卡编号不一致"));
        return nullptr;
    }

    QString name;
    if (!readString(root, QStringLiteral("name"), name) || name.isEmpty()) {
        name = QStringLiteral("第%1关").arg(levelId);
    }

    const QJsonValue worldValue = root.value(QStringLiteral("world"));
    if (!worldValue.isObject()) {
        setError(error, QStringLiteral("缺少 world 配置"));
        return nullptr;
    }
    const QJsonObject worldObject = worldValue.toObject();
    qreal worldWidth = 0.0;
    qreal worldHeight = 0.0;
    if (!readNumber(worldObject, QStringLiteral("width"), worldWidth)
        || !readNumber(worldObject, QStringLiteral("height"), worldHeight)) {
        setError(error, QStringLiteral("world 缺少 width 或 height"));
        return nullptr;
    }
    if (!qFuzzyCompare(worldWidth, GameConstants::WorldWidth)
        || !qFuzzyCompare(worldHeight, GameConstants::WorldHeight)) {
        setError(error, QStringLiteral("世界尺寸必须为 3200×1080"));
        return nullptr;
    }
    const QSizeF worldSize(worldWidth, worldHeight);

    const QJsonValue postOfficeValue = root.value(QStringLiteral("postOffice"));
    if (!postOfficeValue.isObject()) {
        setError(error, QStringLiteral("缺少 postOffice 配置"));
        return nullptr;
    }
    QRectF postOffice;
    if (!rectFromObject(postOfficeValue.toObject(), postOffice)
        || !withinWorld(postOffice, worldSize)) {
        setError(error, QStringLiteral("postOffice 配置无效或超出世界范围"));
        return nullptr;
    }

    const QJsonValue birdStartValue = root.value(QStringLiteral("birdStart"));
    if (!birdStartValue.isObject()) {
        setError(error, QStringLiteral("缺少 birdStart 配置"));
        return nullptr;
    }
    qreal birdStartX = 0.0;
    qreal birdStartY = 0.0;
    if (!readNumber(birdStartValue.toObject(), QStringLiteral("x"), birdStartX)
        || !readNumber(birdStartValue.toObject(), QStringLiteral("y"), birdStartY)) {
        setError(error, QStringLiteral("birdStart 缺少 x 或 y"));
        return nullptr;
    }
    const QPointF birdStart(birdStartX, birdStartY);
    if (birdStartX < 0.0 || birdStartX > worldWidth
        || birdStartY < 0.0 || birdStartY > worldHeight) {
        setError(error, QStringLiteral("birdStart 超出世界范围"));
        return nullptr;
    }

    QHash<QString, QPointF> recoveryPoints;
    const QJsonValue recoveryValue = root.value(QStringLiteral("recoveryPoints"));
    if (!recoveryValue.isUndefined() && !recoveryValue.isArray()) {
        setError(error, QStringLiteral("recoveryPoints 必须是数组"));
        return nullptr;
    }
    if (recoveryValue.isArray()) {
        for (const QJsonValue &entry : recoveryValue.toArray()) {
            if (!entry.isObject()) {
                setError(error, QStringLiteral("recoveryPoints 中存在非对象条目"));
                return nullptr;
            }
            const QJsonObject object = entry.toObject();
            QString id;
            qreal x = 0.0;
            qreal y = 0.0;
            if (!readString(object, QStringLiteral("id"), id) || id.isEmpty()
                || !readNumber(object, QStringLiteral("x"), x)
                || !readNumber(object, QStringLiteral("y"), y)) {
                setError(error, QStringLiteral("回收点条目缺少 id/x/y"));
                return nullptr;
            }
            if (x < 0.0 || x > worldWidth || y < 0.0 || y > worldHeight) {
                setError(error, QStringLiteral("回收点 %1 超出世界范围").arg(id));
                return nullptr;
            }
            if (recoveryPoints.contains(id)) {
                setError(error, QStringLiteral("回收点编号重复：%1").arg(id));
                return nullptr;
            }
            recoveryPoints.insert(id, QPointF(x, y));
        }
    }

    std::vector<std::unique_ptr<Mailbox>> mailboxes;
    const QJsonValue mailboxValue = root.value(QStringLiteral("mailboxes"));
    if (!mailboxValue.isArray()) {
        setError(error, QStringLiteral("缺少 mailboxes 数组"));
        return nullptr;
    }
    const QJsonArray mailboxArray = mailboxValue.toArray();
    if (mailboxArray.size() != GameConstants::MaxLetters) {
        setError(error, QStringLiteral("每关必须恰好有三个邮箱（A/B/C）"));
        return nullptr;
    }
    QSet<QString> addresses;
    for (const QJsonValue &entry : mailboxArray) {
        if (!entry.isObject()) {
            setError(error, QStringLiteral("mailboxes 中存在非对象条目"));
            return nullptr;
        }
        const QJsonObject object = entry.toObject();
        QString address;
        if (!readString(object, QStringLiteral("address"), address)
            || (address != QStringLiteral("A")
                && address != QStringLiteral("B")
                && address != QStringLiteral("C"))) {
            setError(error, QStringLiteral("邮箱地址必须是 A/B/C"));
            return nullptr;
        }
        if (addresses.contains(address)) {
            setError(error, QStringLiteral("邮箱地址重复：%1").arg(address));
            return nullptr;
        }
        addresses.insert(address);
        QRectF receiveArea;
        if (!rectFromObject(object, receiveArea) || !withinWorld(receiveArea, worldSize)) {
            setError(error, QStringLiteral("邮箱 %1 的收件区无效或超出世界范围").arg(address));
            return nullptr;
        }
        mailboxes.push_back(std::make_unique<Mailbox>(address, receiveArea));
    }

    std::vector<std::unique_ptr<StaticObstacle>> obstacles;
    QSet<QString> obstacleIds;
    const QJsonValue obstacleValue = root.value(QStringLiteral("obstacles"));
    if (!obstacleValue.isUndefined() && !obstacleValue.isArray()) {
        setError(error, QStringLiteral("obstacles 必须是数组"));
        return nullptr;
    }
    if (obstacleValue.isArray()) {
        for (const QJsonValue &entry : obstacleValue.toArray()) {
            if (!entry.isObject()) {
                setError(error, QStringLiteral("obstacles 中存在非对象条目"));
                return nullptr;
            }
            const QJsonObject object = entry.toObject();
            QString id;
            if (!readString(object, QStringLiteral("id"), id) || id.isEmpty()) {
                setError(error, QStringLiteral("障碍物缺少 id"));
                return nullptr;
            }
            if (obstacleIds.contains(id)) {
                setError(error, QStringLiteral("障碍物 id 重复：%1").arg(id));
                return nullptr;
            }
            obstacleIds.insert(id);
            QRectF bounds;
            if (!rectFromObject(object, bounds) || !withinWorld(bounds, worldSize)) {
                setError(error, QStringLiteral("障碍物 %1 的边界无效或超出世界范围").arg(id));
                return nullptr;
            }
            const QJsonValue topSafeValue = object.value(QStringLiteral("topSafe"));
            if (!topSafeValue.isBool()) {
                setError(error, QStringLiteral("障碍物 %1 缺少布尔字段 topSafe").arg(id));
                return nullptr;
            }
            QString recoveryPointId;
            if (object.contains(QStringLiteral("recoveryPointId"))) {
                if (!readString(object, QStringLiteral("recoveryPointId"), recoveryPointId)) {
                    setError(error, QStringLiteral("障碍物 %1 的 recoveryPointId 不是字符串").arg(id));
                    return nullptr;
                }
            }
            if (!recoveryPointId.isEmpty() && !recoveryPoints.contains(recoveryPointId)) {
                setError(error, QStringLiteral("障碍物 %1 的 recoveryPointId 不存在：%2")
                                  .arg(id, recoveryPointId));
                return nullptr;
            }
            obstacles.push_back(std::make_unique<StaticObstacle>(
                id, bounds, topSafeValue.toBool(), recoveryPointId));
        }
    }

    std::vector<QRectF> narrowPassages;
    const QJsonValue narrowValue = root.value(QStringLiteral("narrowPassages"));
    if (!narrowValue.isUndefined() && !narrowValue.isArray()) {
        setError(error, QStringLiteral("narrowPassages 必须是数组"));
        return nullptr;
    }
    if (narrowValue.isArray()) {
        for (const QJsonValue &entry : narrowValue.toArray()) {
            if (!entry.isObject()) {
                setError(error, QStringLiteral("narrowPassages 中存在非对象条目"));
                return nullptr;
            }
            QRectF area;
            if (!rectFromObject(entry.toObject(), area) || !withinWorld(area, worldSize)) {
                setError(error, QStringLiteral("窄道区域无效或超出世界范围"));
                return nullptr;
            }
            narrowPassages.push_back(area);
        }
    }

    auto level = std::make_unique<Level>(levelId, name, worldSize, postOffice, birdStart);
    for (auto &mailbox : mailboxes) {
        level->addMailbox(std::move(mailbox));
    }
    for (auto &obstacle : obstacles) {
        level->addObstacle(std::move(obstacle));
    }
    for (auto it = recoveryPoints.constBegin(); it != recoveryPoints.constEnd(); ++it) {
        level->addRecoveryPoint(it.key(), it.value());
    }
    for (const QRectF &passage : narrowPassages) {
        level->addNarrowPassage(passage);
    }
    return level;
}

std::vector<std::unique_ptr<Level>> LevelRepository::loadAll(QString *error) const
{
    std::vector<std::unique_ptr<Level>> levels;
    for (int levelId = 1; levelId <= GameConstants::LevelCount; ++levelId) {
        QString levelError;
        auto level = load(levelId, &levelError);
        if (!level) {
            setError(error, levelError);
            return {};
        }
        levels.push_back(std::move(level));
    }
    return levels;
}

int LevelRepository::levelCount() const
{
    int count = 0;
    for (int levelId = 1; levelId <= GameConstants::LevelCount; ++levelId) {
        if (QFile::exists(QStringLiteral("%1/level%2.json").arg(m_basePath).arg(levelId))) {
            ++count;
        }
    }
    return count;
}

QString LevelRepository::basePath() const
{
    return m_basePath;
}
