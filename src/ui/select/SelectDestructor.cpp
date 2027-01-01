#include "ui/select/SelectConstructor.hpp"

namespace th105 {
extern SelectEffectManager *g_tomori_select_effects; // SelectConstructor.cpp

CSelect::~CSelect()
{
    for (int i = 0; i < 15; ++i) {
        effects[i][0].clear_effects_and_resources();
        effects[i][1].clear_effects_and_resources();
    }
    g_tomori_select_effects->clear_effects_and_resources();
    delete g_tomori_select_effects;
    g_tomori_select_effects = 0;
    g_title_resource_manager.release_title_resource_handle(back_textures[0].value);
    g_title_resource_manager.release_title_resource_handle(back_textures[1].value);
    g_title_resource_manager.release_title_resource_handle(portrait_textures[0].value);
    g_title_resource_manager.release_title_resource_handle(portrait_textures[1].value);
    g_title_resource_manager.release_title_resource_handle(cursor_textures[0].value);
    g_title_resource_manager.release_title_resource_handle(cursor_textures[1].value);
    g_title_resource_manager.release_title_resource_handle(auxiliary_title_handle);
    g_title_resource_manager.release_title_resource_handle(random_name_texture.value);
    g_title_resource_manager.release_title_resource_handle(character_name_texture.value);
    g_title_resource_manager.release_title_resource_handle(character_backdrop_texture.value);
    character_design.virtual_cleanup();
    stage_design.virtual_cleanup();
    for (int i = 0; i < stage_choice_count; ++i) {
        g_title_resource_manager.release_title_resource_handle(stage_preview_textures[i].value);
        g_title_resource_manager.release_title_resource_handle(stage_name_textures[i].value);
    }
    g_title_resource_manager.release_title_resource_handle(bgm_label_texture.value);
}
}
