// The select scene constructor (0x004231A0), with its natural member unwinding.
#include "SelectConstructor.hpp"
#include "battle/GameMode.hpp"
#include "network/NetworkOwners.hpp"
#include "ui/design/DesignObjects.hpp"
#include "assets/CBitmapData.hpp"
#include "assets/PaletteData.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "battle/fighter/CharacterStageBgmMaps.hpp"
#include "config/ScoreData.hpp"
#include "input/InputSelection.hpp"
#include "characters/tomori/TomoriActions.hpp"
#include <windows.h>
void CSpriteEx::set_texture(th105::DesignTextureHandle handle, int x, int y, int width, int height)
{
    set_texture_options(handle, x, y, width, height, 0, 0);
}
#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "ui/design/DesignObjectLookup.cpp"
#endif

namespace th105 {
// The scene has room for fifteen fighters.
SelectEffectManager *g_tomori_select_effects = 0;

CSelect::CSelect()
    : character_backdrop_texture(0), character_name_texture(0), random_name_texture(0),
      auxiliary_title_handle(0), stage_preview_textures(), stage_name_textures(),
      bgm_label_texture(0)
{
    unsigned width, height;
    char path[260];
    char name[128];
    character_backdrop_texture =
        g_title_resource_manager.load_texture(select_ctor_bg, &width, &height);
    character_backdrop.set_texture(character_backdrop_texture, 0, 0, width, height);
    character_name_texture =
        g_title_resource_manager.load_texture(select_ctor_names, &width, &height);
    character_name_tiles.set_texture(character_name_texture, 0, 0, 256, 64);
    random_name_texture =
        g_title_resource_manager.load_texture(select_ctor_rnd_names, &width, &height);
    random_name_image.set_texture(random_name_texture, 0, 0, 256, 64);
    character_design.load(select_ctor_character_design);
    int flags;
    CNetworkBase *network = get_network_session();
    if (network) {
        player_name_sprites[0] = &network->sprites[0];
        player_name_sprites[1] = &network->sprites[1];
        flags = network->score_flags;
        bonus_characters_locked = false;
    } else {
        player_name_sprites[0] = &get_player_slot_record(0)->name_sprite;
        player_name_sprites[1] = &get_player_slot_record(1)->name_sprite;
        flags = get_score_data()->story_progress_flags;
        bonus_characters_locked = flags == 0;
    }
    for (int i = 0; i < 16; ++i) {
        character_design.bind_object_alt(&character_cell_anchors[i], i + 100);
        character_cell_anchors[i]->enabled = true;
    }
    if (bonus_characters_locked) {
        character_cell_anchors[13]->enabled = false;
        character_cell_anchors[14]->enabled = false;
    }
    if (flags & ScoreData::FINAL_STORY_ROUTE_CLEARED) {
        for (int i = 0; i < 16; ++i) {
            stage_ids.push_back(select_stage_ids[i]);
            default_bgm_ids.push_back(select_default_bgm_ids[i]);
            alternate_bgm_ids.push_back(select_alternate_bgm_ids[i]);
        }
    } else if (flags != 0) {
        for (int i = 0; i < 7; ++i) {
            stage_ids.push_back(select_stage_ids[i]);
            default_bgm_ids.push_back(select_default_bgm_ids[i]);
            alternate_bgm_ids.push_back(-1);
        }
    } else {
        for (int i = 0; i < 5; ++i) {
            stage_ids.push_back(select_stage_ids[i]);
            default_bgm_ids.push_back(select_default_bgm_ids[i]);
            alternate_bgm_ids.push_back(-1);
        }
    }
    stage_choice_count = stage_ids.size();
    for (int i = 0; i < 2; ++i) {
        wsprintfA(path, select_ctor_cursor_format, i + 1);
        cursor_textures[i] = g_title_resource_manager.load_texture(path, &width, &height);
        cursor_images[i].set_texture(cursor_textures[i], 0, 0, width, height);
        character_design.find_object(&character_name_anchors[i], i + 200);
        character_design.bind_object_alt(&player_info_anchors[i], i + 300);
    }
    character_design.find_object(&scrolling_backdrop_anchor, 400);
    back_textures[0] = g_title_resource_manager.load_texture(select_ctor_back1, &width, &height);
    back_textures[1] = g_title_resource_manager.load_texture(select_ctor_back2, &width, &height);
    for (int i = 0; i < 2; ++i) {
        back_images[i].set_texture(back_textures[i], 0, 0, width, height);
        back_images[i].reset_transform();
        back_images[i].translate(scrolling_backdrop_anchor->position_x,
                                 scrolling_backdrop_anchor->position_y, 0);
    }
    stage_design.load(select_ctor_bg_design);
    for (int i = 0; i < stage_choice_count; ++i) {
        wsprintfA(path, select_ctor_bg_picture_format, stage_ids[i]);
        stage_preview_textures[i] = g_title_resource_manager.load_texture(path, &width, &height);
        stage_preview_images[i].set_texture(stage_preview_textures[i], 0, 0, width, height);
        wsprintfA(path, select_ctor_bg_name_format, stage_ids[i]);
        stage_name_textures[i] = g_title_resource_manager.load_texture(path, &width, &height);
        stage_name_images[i].set_texture(stage_name_textures[i], 0, 0, width, height);
    }
    bgm_label_texture = g_title_resource_manager.load_texture(select_ctor_music, &width, &height);
    bgm_labels.set_texture(bgm_label_texture, 0, 0, 512, 16);
    stage_design.find_object(&stage_preview_anchor, 100);
    stage_design.find_object(&stage_name_anchor, 200);
    stage_design.find_object(&bgm_label_anchor, 300);
    for (int i = 0; i < 3; ++i)
        stage_design.bind_object_alt(&stage_controls[i], i + 500);
    stage_controls[0]->enabled = true;
    stage_controls[1]->enabled = true;
    stage_scroll_start_offset = 0;
    stage_row_offset = 0;
    stage_scroll_ticks = 0;
    stage_panel_alpha = 0;
    backdrop_scroll_phase = 0;
    if (get_game_mode() == GAME_MODE_NETWORK_SERVER ||
        get_game_mode() == GAME_MODE_NETWORK_CLIENT) {
        guides[0].load(3);
        guides[1].load(4);
    } else {
        guides[0].load(90);
        guides[1].load(91);
    }
    g_tomori_select_effects = new SelectEffectManager;
    for (int i = 0; i <= CharacterTomori; ++i) {
        wsprintfA(name, select_ctor_palette_format, character_key_to_name(i), 0);
        g_asset_format.load_palette(name, &g_texture_palette, BitmapArgb1555);
        wsprintfA(name, select_ctor_stand_format, character_key_to_name(i));
        SelectEffectManager &manager =
            i == CharacterTomori ? *g_tomori_select_effects : effects[i][0];
        manager.load_effect_resource_and_preallocate(name, 0);
        manager.spawn_effect(0, player_info_anchors[0]->position_x + 32.0,
                             player_info_anchors[0]->position_y + 8.0, 1, 0, 0);
        manager.spawn_effect(0, player_info_anchors[1]->position_x + 32.0,
                             player_info_anchors[1]->position_y + 8.0, 1, 1, 0);
    }
}
}
