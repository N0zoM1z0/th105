#include "MenuContinueEnd.hpp"
#include "battle/GameMode.hpp"
#include "config/ScoreData.hpp"
#include "ui/profile/ProfileUiFont.hpp"
#include "ui/scene/Title.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"

#include <string>

namespace th105 {

int __cdecl selector_random_roll(int limit);

extern unsigned char g_round_counter;
extern DesignTextureHandle g_profile_back_texture;

void CMenuEnd::initialize_runtime()
{
    g_title_resource_manager.release_title_resource_handle(
        g_profile_back_texture);

    int character_keys[2];
    switch (get_game_mode()) {
    case GAME_MODE_STORY:
    case GAME_MODE_ARCADE:
    case GAME_MODE_VS_COM:
    case GAME_MODE_NETWORK_SERVER:
        character_keys[0] = character_keys[1] =
            get_match_setup()->sides[0].character_key_00;
        break;
    case GAME_MODE_VS_PLAYER:
        character_keys[0] = get_match_setup()->sides[0].character_key_00;
        character_keys[1] = get_match_setup()->sides[1].character_key_00;
        break;
    case GAME_MODE_NETWORK_CLIENT:
        character_keys[0] = character_keys[1] =
            get_match_setup()->sides[1].character_key_00;
        break;
    default:
        break;
    }

    std::string name;
    std::string text;
    int index = 0;
    if (static_cast<signed char>(g_round_counter) > 0) {
        do {
            if (index >= 32)
                break;
            if (get_score_data()->select_story_display_name(
                    character_keys[selector_random_roll(2)], &name)) {
                text.append(name + "<br>", 0, static_cast<unsigned int>(-1));
            }
            ++index;
        } while (index < static_cast<signed char>(g_round_counter));
    }

    unsigned int handle = g_title_resource_manager.create_text_texture(
        text.c_str(), &profile_editor_records, 512, 512, 0, 0).value;
    g_profile_back_texture = handle;
    g_profile_tile.set_texture(handle, 0, 0, 512, 16);
    get_score_data()->persist_42d3f0();
}

} // namespace th105
