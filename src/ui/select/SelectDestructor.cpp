#include "ui/select/SelectConstructor.hpp"

namespace th105 {
CSelect::~CSelect()
{
    for(int i=0;i<15;++i) {
        effects[i][0].clear_effects_and_resources();
        effects[i][1].clear_effects_and_resources();
    }
    g_title_resource_manager.release_title_resource_handle(back_textures[0].value);
    g_title_resource_manager.release_title_resource_handle(back_textures[1].value);
    g_title_resource_manager.release_title_resource_handle(extra_textures[0].value);
    g_title_resource_manager.release_title_resource_handle(extra_textures[1].value);
    g_title_resource_manager.release_title_resource_handle(cursor_textures[0].value);
    g_title_resource_manager.release_title_resource_handle(cursor_textures[1].value);
    g_title_resource_manager.release_title_resource_handle(field_60c);
    g_title_resource_manager.release_title_resource_handle(random_names_3f4.value);
    g_title_resource_manager.release_title_resource_handle(names_34c.value);
    g_title_resource_manager.release_title_resource_handle(background_2b4.value);
    character_design.virtual_cleanup();
    stage_design.virtual_cleanup();
    for(int i=0;i<stage_choice_count;++i) {
        g_title_resource_manager.release_title_resource_handle(stage_preview_textures[i].value);
        g_title_resource_manager.release_title_resource_handle(stage_name_textures[i].value);
    }
    g_title_resource_manager.release_title_resource_handle(bgm_label_texture.value);
}
}
