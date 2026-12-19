#include "battle/collision/Collision.hpp"
#include "CharacterWaveHandle.hpp"
#include "FighterResources.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "battle/spell/SpellData.hpp"

#include "ui/scene/Title.hpp"

#include <deque>

template __declspec(noinline) void std::deque<unsigned>::push_back(const unsigned &);

namespace th105 {

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *destination,
    const char *format,
    ...);
const char *__cdecl character_key_to_name(int character_key);

// Native load_wave returns a four-byte aggregate through a hidden result
// pointer and returns that pointer in EAX. Keep this call boundary for the
// immediate dereference while linking to the same WaveServiceLifetime body.
struct OpaqueWaveHandleService {
    unsigned *load_wave_handle(unsigned *out_handle, const char *path);
};
extern OpaqueWaveHandleService g_wave_handle_service;

void Character::load_indexed_character_wave_resources()
{
    unsigned loaded_handle;
    char path[260];
    const char *const character_name = character_key_to_name(character_key_330);

    for (int index = 0; index < 64; ++index) {
        wsprintfA(
            path,
            "data/se/%s/%03d.wav",
            character_name,
            index);
        (*reinterpret_cast<WaveHandle **>(
            reinterpret_cast<unsigned char *>(this) + 0x164))[index].value =
            *g_wave_handle_service.load_wave_handle(&loaded_handle, path);
    }
}

void SpellCutIn::load(
    int character_key,
    int portrait_side)
{
    unsigned first_loader_extent;
    unsigned second_loader_extent;
    unsigned loaded_handle;
    char path[260];

    side = portrait_side;
    wsprintfA(
        path,
        "data/stand/cutin/%s.bmp",
        character_key_to_name(character_key));
    sprite.set_texture(
        handle = *g_title_resource_manager.load_texture(
            &loaded_handle,
            path,
            &first_loader_extent,
            &second_loader_extent),
        0,
        0,
        first_loader_extent - 1,
        second_loader_extent);

    CSprite *const portrait = &sprite;
    if (side == 1) {
        portrait->scale_x = -1.0f;
        portrait->scale_y = 1.0f;
    }
    state = -1;
}

void Character::initialize_fighter_spell_resources()
{
    unsigned first_loader_extent;
    unsigned second_loader_extent;
    unsigned loaded_handle;
    char path[260];

    load_pat_data_and_palette_resources();
    load_indexed_character_wave_resources();

    spell_deck.load_spell_data(
        character_key_330,
        fighter_category == 2,
        0);

    const char *const character_name = character_key_to_name(character_key_330);
    wsprintfA(
        path,
        "data/character/%s/face/face%03d.bmp",
        character_name,
        0);

    face_sprite.set_texture(
        face_texture = *g_title_resource_manager.load_texture(
            &loaded_handle,
            path,
            &first_loader_extent,
            &second_loader_extent),
        0,
        0,
        first_loader_extent,
        second_loader_extent);

    CSprite *const sprite = &face_sprite;
    if (player_index == 1) {
        sprite->scale_x = -1.0f;
        sprite->scale_y = 1.0f;
    }

    std::deque<unsigned> *const back_resources =
        reinterpret_cast<std::deque<unsigned> *>(
            reinterpret_cast<unsigned char *>(this) + 0x68c);
    for (int index = 0; index < 10; ++index) {
        wsprintfA(
            path,
            "data/character/%s/back/spell%03d.bmp",
            character_name,
            index);
        g_title_resource_manager.load_texture(
            &loaded_handle,
            path,
            0,
            0);
        if (loaded_handle == 0) {
            break;
        }
        back_resources->push_back(loaded_handle);
    }

    cut_in.load(character_key_330, static_cast<signed char>(player_index));
}

} // namespace th105
