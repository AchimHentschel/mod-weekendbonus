#include "mod_weekendbonus.h"

#include "WorldSessionMgr.h"

void WeekendBonus::OnStartup()
{
    if (!HasActiveMultipliers())
    {
        return;
    }

    Triggered = false;
    SetRates(IsAnyEventActive());
}

void WeekendBonus::OnUpdate(uint32 diff)
{
    if (!HasActiveMultipliers())
    {
        return;
    }

    CheckTime += Milliseconds(diff);
    if (CheckTime > CheckFrequency)
    {
        bool currentlyActive = IsAnyEventActive();

        if (currentlyActive && !Triggered)
        {
            sWorldSessionMgr->SendServerMessage(SERVER_MSG_STRING, "The event bonus is now active, enjoy the boosts!");
            SetRates(true);
        }
        else if (!currentlyActive && Triggered)
        {
            sWorldSessionMgr->SendServerMessage(SERVER_MSG_STRING, "The event bonus is no longer active. Take a break or go to bed.");
            SetRates(false);
        }

        CheckTime = 0s;
    }

    if (Triggered)
    {
        AnnouncementTime += Milliseconds(diff);
        if (AnnouncementTime > AnnouncementFrequency)
        {
            sWorldSessionMgr->SendServerMessage(SERVER_MSG_STRING, "The event bonus is active, enjoy the boosts!");
            AnnouncementTime = 0s;
        }
    }
}

bool WeekendBonus::HasActiveMultipliers()
{
    if (ExperienceMultiplier > 1 || MoneyMultiplier > 1 || ProfessionsMultiplier > 1 || ReputationMultiplier > 1 || ProficienciesMultiplier > 1 || HonorMultiplier > 1)
    {
        return true;
    }

    return false;
}
