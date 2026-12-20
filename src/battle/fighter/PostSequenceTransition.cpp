#include "battle/info/InfoManager.hpp"

#include <map>

namespace th105 {


typedef std::map<unsigned int, unsigned short> InfoEffectLookupMap;
extern InfoEffectLookupMap g_info_effect_lookup_map;
unsigned int __cdecl current_info_effect_key();

InfoEffectObject *CInfoManagerBase::publish_transition_effect(int effect_id)
{
    return hud_effects.spawn_effect(effect_id, 320.0f, 240.0f, 1, 0, 0);
}

void CInfoManagerBase::publish_transition_effect_at(float y)
{
    unsigned int key = current_info_effect_key();
    InfoEffectLookupMap::iterator it = g_info_effect_lookup_map.find(key);
    if (it != g_info_effect_lookup_map.end()) {
        hud_effects.spawn_effect(
            it->second,
            2000.0f, y, 1, 0, 0);
    }
}

} // namespace th105
