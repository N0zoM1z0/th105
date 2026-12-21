#include "battle/collision/Collision.hpp"
#include "CharacterWaveHandle.hpp"
#include "FighterResources.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "battle/spell/SpellData.hpp"

#include "ui/scene/Title.hpp"
#include "audio/WaveService.hpp"

#include <deque>

template __declspec(noinline) void std::deque<unsigned>::push_back(const unsigned &);

namespace th105 {

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *destination,
    const char *format,
    ...);
const char *__cdecl character_key_to_name(int character_key);


void Character::load_indexed_character_wave_resources()
{
    char path[260];
    const char *const character_name = character_key_to_name(character_key_330);

    for (int index = 0; index < 64; ++index) {
        wsprintfA(
            path,
            "data/se/%s/%03d.wav",
            character_name,
            index);
        attack_state.wave_handles[index].value =
            g_wave_service_lifetime.load_wave(path).value;
    }
}

void SpellCutIn::load(
    int character_key,
    int portrait_side)
{
    unsigned width;
    unsigned height;
    char path[260];

    side = portrait_side;
    wsprintfA(
        path,
        "data/stand/cutin/%s.bmp",
        character_key_to_name(character_key));
    handle = g_title_resource_manager.load_texture(
        path, &width, &height);
    sprite.set_texture(
        handle,
        0,
        0,
        width - 1,
        height);

    CSprite *const portrait = &sprite;
    if (side == 1) {
        portrait->scale_x = -1.0f;
        portrait->scale_y = 1.0f;
    }
    state = -1;
}

void Character::initialize_fighter_spell_resources()
{
    unsigned width;
    unsigned height;
    char path[260];

    load_pat_data_and_palette_resources();
    load_indexed_character_wave_resources();

    spell_deck.load_spell_data(
        character_key_330,
        fighter_category == FighterCategoryStoryOpponent,
        0);

    const char *const character_name = character_key_to_name(character_key_330);
    wsprintfA(
        path,
        "data/character/%s/face/face%03d.bmp",
        character_name,
        0);

    face_texture = g_title_resource_manager.load_texture(
        path, &width, &height);
    face_sprite.set_texture(
        face_texture,
        0,
        0,
        width,
        height);

    CSprite *const sprite = &face_sprite;
    if (player_index == 1) {
        sprite->scale_x = -1.0f;
        sprite->scale_y = 1.0f;
    }

    for (int index = 0; index < 10; ++index) {
        wsprintfA(
            path,
            "data/character/%s/back/spell%03d.bmp",
            character_name,
            index);
        const DesignTextureHandle loaded_handle =
            g_title_resource_manager.load_texture(path, 0, 0);
        if (loaded_handle.value == 0) {
            break;
        }
        spell_background_handles.push_back(loaded_handle.value);
    }

    cut_in.load(character_key_330, static_cast<signed char>(player_index));
}

} // namespace th105
