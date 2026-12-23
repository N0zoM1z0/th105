#include "battle/BattleObjectManager.hpp"
#include "battle/background/BackgroundDerived.hpp"

namespace th105 {

void BattleObjectManager::dispatch_request(unsigned background_id, float fade_in_delta)
{
    BackgroundBase *created;
    switch (background_id) {
    case 0:
        created = new BGCommon(0, 0);
        break;
    case 1:
        created = new BGCommon(1, 0);
        break;
    case 2:
        created = new BG02();
        break;
    case 3:
        created = new BGCommon(3, 0);
        break;
    case 4:
        created = new BG04();
        break;
    case 5:
        created = new BGCommon(5, 0);
        break;
    case 6:
        created = new BGCommon(6, 0);
        break;
    case 10:
        created = new BGCommon(10, 86);
        break;
    case 11:
        created = new BGCommon(11, 86);
        break;
    case 12:
        created = new BGCommon(12, 86);
        break;
    case 13:
        created = new BGCommon(13, 86);
        break;
    case 14:
        created = new BGCommon(14, 0);
        break;
    case 15:
        created = new BGCommon(15, 86);
        break;
    case 16:
        created = new BG16();
        break;
    case 17:
        created = new BGCommon(17, 86);
        break;
    case 18:
        created = new BGCommon(18, 0);
        break;
    default:
        created = new BGCommon(0, 0);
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
