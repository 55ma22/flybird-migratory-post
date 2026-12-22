#include "EasterEggCatalog.h"

namespace {

// PROVISIONAL: The threshold/dialogue data below is a temporary, self-consistent
// 18-item set because SRS V1.1 is not available in the repository. Replace this
// table with the official V1.1 data without changing the manager/UI interfaces.
EasterEggRule makeRule(int id,
                       GameEvent event,
                       int threshold,
                       bool crossRetry,
                       const QString &line)
{
    EasterEggRule rule;
    rule.id = id;
    rule.code = QStringLiteral("EG-%1").arg(id, 2, 10, QLatin1Char('0'));
    rule.event = event;
    rule.threshold = threshold;
    rule.crossRetry = crossRetry;
    rule.line = line;
    rule.audioId = QStringLiteral("easter_egg_chime");
    return rule;
}

} // namespace

EasterEggCatalog::EasterEggCatalog()
{
    loadDefaultRules();
}

bool EasterEggCatalog::loadDefaultRules()
{
    m_rules = {
        makeRule(1, GameEvent::EnterLevel, 1, false,
                 QStringLiteral("邮局的风铃响了，第一封信正等你。")),
        makeRule(2, GameEvent::OpenLoadout, 2, false,
                 QStringLiteral("又回到装载页了，别把信落下。")),
        makeRule(3, GameEvent::ConfirmLoadout, 1, false,
                 QStringLiteral("邮票贴稳了，带着信出发吧！")),
        makeRule(4, GameEvent::StartFlying, 1, false,
                 QStringLiteral("晨雾散开，沿着海风去找邮箱。")),
        makeRule(5, GameEvent::DropLetter, 1, false,
                 QStringLiteral("信封划出一道彩色弧线。")),
        makeRule(6, GameEvent::LetterLanded, 1, false,
                 QStringLiteral("信落地了，靠近它会自动回收。")),
        makeRule(7, GameEvent::RecoverLetter, 1, false,
                 QStringLiteral("失而复得，找准角度再投一次。")),
        makeRule(8, GameEvent::MarkDelivered, 1, false,
                 QStringLiteral("第一封信顺利投进邮箱！")),
        makeRule(9, GameEvent::MarkDelivered, 3, false,
                 QStringLiteral("三封信都送达了，只差返航。")),
        makeRule(10, GameEvent::Collision, 1, false,
                 QStringLiteral("撞到障碍会损失 5 秒。")),
        makeRule(11, GameEvent::Collision, 3, false,
                 QStringLiteral("连续碰撞可不行，稳住方向。")),
        makeRule(12, GameEvent::CollectWind, 1, false,
                 QStringLiteral("收集到上升气流，按 E 可释放。")),
        makeRule(13, GameEvent::ReleaseWind, 1, false,
                 QStringLiteral("风场升起，借它飞得更高吧。")),
        makeRule(14, GameEvent::WindFieldExpired, 1, false,
                 QStringLiteral("临时风场散去，再去找风源。")),
        makeRule(15, GameEvent::RetryLevel, 3, true,
                 QStringLiteral("第三次重新出发，这次一定行。")),
        makeRule(16, GameEvent::OpenLoadout, 3, true,
                 QStringLiteral("第三次打开装载页，路线记住了。")),
        makeRule(17, GameEvent::LevelFail, 1, false,
                 QStringLiteral("时间不够了，下次少撞障碍吧。")),
        makeRule(18, GameEvent::LevelSuccess, 1, false,
                 QStringLiteral("三封信送达并返航，邮局为你亮灯。")),
    };
    return m_rules.size() == 18;
}

QVector<const EasterEggRule *> EasterEggCatalog::byEvent(GameEvent event) const
{
    QVector<const EasterEggRule *> result;
    for (const EasterEggRule &rule : m_rules) {
        if (rule.event == event) {
            result.append(&rule);
        }
    }
    return result;
}

const EasterEggRule *EasterEggCatalog::rule(int eggId) const
{
    for (const EasterEggRule &rule : m_rules) {
        if (rule.id == eggId) {
            return &rule;
        }
    }
    return nullptr;
}

const QVector<EasterEggRule> &EasterEggCatalog::rules() const
{
    return m_rules;
}

int EasterEggCatalog::count() const
{
    return m_rules.size();
}
