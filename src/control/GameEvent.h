#ifndef GAMEEVENT_H
#define GAMEEVENT_H

enum class GameEvent
{
    EnterLevel,
    OpenLoadout,
    ConfirmLoadout,
    StartFlying,
    DropLetter,
    LetterLanded,
    RecoverLetter,
    MarkDelivered,
    MissLetter,
    CollectWind,
    ReleaseWind,
    WindFieldExpired,
    Collision,
    EnterNarrowPassage,
    OpenHelp,
    LevelSuccess,
    LevelFail,
    RetryLevel,
    ToggleSound,
    QuitRequest
};

#endif // GAMEEVENT_H
