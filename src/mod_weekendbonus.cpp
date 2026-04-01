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
        if (sGameEventMgr->IsActiveEvent(id))
            continue;

        time_t nextStart = sGameEventMgr->GetNextEventUpdateTime(id);
        
        // If the event is in the future and earlier than what we found so far
        if (nextStart > now)
        {
            if (earliestStart == 0 || nextStart < earliestStart)
            {
                earliestStart = nextStart;
            }
        }
    }

    return earliestStart;
}
