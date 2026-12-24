#include "battle/BattleObjectManager.hpp"
#include "battle/background/BackgroundDerived.hpp"
#include "battle/StageIds.hpp"

namespace th105 {

void BattleObjectManager::load_background(unsigned background_id, float fade_in_delta)
{
    BackgroundBase *created;
    switch (background_id) {
    case StageCollapsedShrine:
        created = new BGCommon(StageCollapsedShrine, 0);
        break;
    case StageForestOfMagic:
        created = new BGCommon(StageForestOfMagic, 0);
        break;
    case StageGenbuRavine:
        created = new BG02();
        break;
    case StageYoukaiMountain:
        created = new BGCommon(StageYoukaiMountain, 0);
        break;
    case StageSeaOfClouds:
        created = new BG04();
        break;
    case StageBhavaAgra:
        created = new BGCommon(StageBhavaAgra, 0);
        break;
    case StageAboveTheSky:
        created = new BGCommon(StageAboveTheSky, 0);
        break;
    case StageHakureiShrine:
        created = new BGCommon(StageHakureiShrine, 86);
        break;
    case StageKirisameMagicShop:
        created = new BGCommon(StageKirisameMagicShop, 86);
        break;
    case StageScarletClockTower:
        created = new BGCommon(StageScarletClockTower, 86);
        break;
    case StageForestOfDolls:
        created = new BGCommon(StageForestOfDolls, 86);
        break;
    case StageScarletLibrary:
        created = new BGCommon(StageScarletLibrary, 0);
        break;
    case StageNetherworld:
        created = new BGCommon(StageNetherworld, 86);
        break;
    case StageScarletLobby:
        created = new BG16();
        break;
    case StageHakugyokurouGarden:
        created = new BGCommon(StageHakugyokurouGarden, 86);
        break;
    case StageBambooForest:
        created = new BGCommon(StageBambooForest, 0);
        break;
    default:
        created = new BGCommon(StageCollapsedShrine, 0);
        break;
    }

    if (!active_backgrounds.empty()) {
        if (fade_in_delta != 0.0f)
            created->set_transition(BackgroundBase::FADE_IN, fade_in_delta);
        else
            created->set_transition(BackgroundBase::FADE_OPAQUE, 0.0f);

        for (std::list<BackgroundBase *>::iterator it = active_backgrounds.begin();
             it != active_backgrounds.end(); ++it)
            (*it)->set_transition(BackgroundBase::FADE_OUT, -0.01f);
    } else {
        created->set_transition(BackgroundBase::FADE_OPAQUE, 0.0f);
    }

    active_backgrounds.push_back(created);
}

} // namespace th105
