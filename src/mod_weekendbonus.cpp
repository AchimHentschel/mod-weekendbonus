#include "mod_weekendbonus.h"
#include "GameEventMgr.h"

WeekendBonus::WeekendBonus() : PlayerScript("WeekendBonusPlayerScript"), WorldScript("WeekendBonusWorldScript") {}

void Addmod_weekendbonusScripts()
{
    new WeekendBonus();
}

bool WeekendBonus::IsAnyEventActive() const
{
    for (uint32 id : EventIds)
    {
        if (sGameEventMgr->IsActiveEvent(id))
        {
            return true;
        }
    }
    return false;
}

uint32 WeekendBonus::GetActiveEventId() const
{
    for (uint32 id : EventIds)
    {
        if (sGameEventMgr->IsActiveEvent(id))
        {
            return id;
        }
    }
    return 0;
}

time_t WeekendBonus::GetTimeUntilNextEvent() const
{
    time_t now = time(nullptr);
    time_t earliestStart = 0;

    for (uint32 id : EventIds)
    {
        if (id >= sGameEventMgr->GetEventMap().size() || sGameEventMgr->IsActiveEvent(uint16(id)))
            continue;

        // NextCheck returns the seconds until the next state change (start or stop).
        // For inactive events, it returns the time until the event starts.
        // If the event has permanently ended, it returns max_ge_check_delay.
        uint32 delay = sGameEventMgr->NextCheck(uint16(id));
        if (delay < max_ge_check_delay)
        {
            time_t nextStart = now + delay;
            if (earliestStart == 0 || nextStart < earliestStart)
                earliestStart = nextStart;
        }
    }

    return earliestStart;
}
