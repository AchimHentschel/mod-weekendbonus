#ifndef MOD_WEEKENDBONUS_H
#define MOD_WEEKENDBONUS_H

#include "ScriptMgr.h"
#include <vector>

class WeekendBonus : public PlayerScript, WorldScript
{
public:
    WeekendBonus();

    // PlayerScript
    void OnPlayerLogin(Player* /*player*/) override;

    // WorldScript
    void OnAfterConfigLoad(bool /*reload*/) override;
    void OnStartup() override;
    void OnUpdate(uint32 /*diff*/) override;

private:
    void LoadDefaultValues();
    void SetRates(bool /*active*/);
    bool HasActiveMultipliers();

    bool IsAnyEventActive() const;
    uint32 GetActiveEventId() const;
    time_t GetTimeUntilNextEvent() const;

    bool Triggered;
    time_t LocalTime;
    Milliseconds CheckFrequency;
    Milliseconds CheckTime;
    Milliseconds AnnouncementFrequency;
    Milliseconds AnnouncementTime;

    float ExperienceMultiplier;
    float MoneyMultiplier;
    uint32 ProfessionsMultiplier;
    float ReputationMultiplier;
    uint32 ProficienciesMultiplier;
    float HonorMultiplier;

    std::vector<uint32> EventIds;

    float DefaultExperienceMultiplier[6];
    float DefaultBattlegroundExperienceMultiplier[6];
    uint32 DefaultProfessionsMultiplier[2];
    uint32 DefaultProficienciesMultiplier[2];
    float DefaultMoneyMultiplier;
    float DefaultReputationMultiplier;
    float DefaultHonorMultiplier;
};

#endif
