#include "Config.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"

// Spell IDs for the actual damage projectiles fired by gunship cannons.
// Spells 69401 (Alliance) and 70174 (Horde) are the launcher spells handled by
// spell_igb_incinerating_blast in the core; those manually cast these trigger spells
// with custom base point values derived from cannon energy.
static constexpr uint32 SPELL_INCINERATING_BLAST_A = 69402;
static constexpr uint32 SPELL_INCINERATING_BLAST_H = 70175;

class SoloGunshipUnitScript : public UnitScript
{
public:
    SoloGunshipUnitScript() : UnitScript("SoloGunshipUnitScript", true, {
        UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN
    }) { }

    void ModifySpellDamageTaken(Unit* target, Unit* /*attacker*/, int32& damage, SpellInfo const* spellInfo) override
    {
        if (!sConfigMgr->GetOption<bool>("SoloGunship.Enable", true))
            return;

        if (spellInfo->Id != SPELL_INCINERATING_BLAST_A && spellInfo->Id != SPELL_INCINERATING_BLAST_H)
            return;

        Map* map = target->GetMap();
        if (!map || !map->IsDungeon())
            return;

        if (map->GetPlayersCountExceptGMs() != 1)
            return;

        float multiplier = sConfigMgr->GetOption<float>("SoloGunship.IncineratingBlastMultiplier", 20.0f);
        damage = static_cast<int32>(damage * multiplier);
    }
};

void AddSC_SoloGunship()
{
    new SoloGunshipUnitScript();
}
