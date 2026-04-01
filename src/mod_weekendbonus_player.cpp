#include "Chat.h"
#include "mod_weekendbonus.h"
#include "Player.h"

void WeekendBonus::OnPlayerLogin(Player* player)
{
    if (IsAnyEventActive())
    {
        ChatHandler(player->GetSession()).SendSysMessage("The event bonus is currently active. Enjoy the boosts!");
    }
    else
    {
        time_t nextStart = GetTimeUntilNextEvent();
        time_t now = time(nullptr);

        if (nextStart > now)
        {
            long diff = static_cast<long>(difftime(nextStart, now));
            int hours = diff / 3600;
            int minutes = (diff % 3600) / 60;

            player->GetSession()->SendNotification("The next event bonus will start in %d hours and %d minutes.", hours, minutes);
        }
    }
}
