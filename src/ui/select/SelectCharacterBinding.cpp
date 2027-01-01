#include "ui/select/SelectConstructor.hpp"
#include "battle/fighter/CharacterStageBgmMaps.hpp"
#include "ui/menu/MenuSceneData.hpp"
#include <windows.h>
#include "characters/CharacterIds.hpp"
#include "characters/tomori/TomoriActions.hpp"
namespace th105 {
extern SelectEffectManager *g_tomori_select_effects; // SelectConstructor.cpp

void CSelect::bind_character(int side, int character)
{
    g_title_resource_manager.release_title_resource_handle(portrait_textures[side]);
    portrait_textures[side] = 0;
    selected_effects[side] = 0;
    { // the cell that stood for a random choice is Tomori's
        char path[260];
        unsigned width, height;
        wsprintfA(path, select_character_portrait_format, character_key_to_name(character));
        portrait_textures[side] = g_title_resource_manager.load_texture(path, &width, &height);
        ::CSprite *sprite = &portrait_images[side];
        sprite->set_texture(portrait_textures[side], 0, 0, width, height);
        if (side != 0) {
            sprite->scale_x = -1.0f;
            sprite->scale_y = 1.0f;
        }
        selected_effects[side] =
            character == CharacterTomori ? g_tomori_select_effects : &effects[character][0];
    }
}
}
