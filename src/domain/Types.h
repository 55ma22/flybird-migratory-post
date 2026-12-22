#ifndef DOMAIN_TYPES_H
#define DOMAIN_TYPES_H

enum class ContactSide
{
    None,
    Top,
    Left,
    Right,
    Bottom
};

enum class LetterState
{
    PendingPickup,
    Carried,
    InFlight,
    Landed,
    Delivered
};

#endif // DOMAIN_TYPES_H
