#include "ui/select/SelectConstructor.hpp"
#include "battle/fighter/CharacterPolicyMaps.hpp"
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *,const char *,...);
namespace th105 {
extern "C" const char select_character_portrait_format[];
void CSelect::bind_character(int side,int character)
{
    g_title_resource_manager.release_title_resource_handle(extra_textures[side]);
    extra_textures[side]=0;
    void **selected_effects=selected_effects_1954;
    selected_effects[side]=0;
    if(character!=15) {
        char path[260];
        unsigned width,height;
        wsprintfA(path,select_character_portrait_format,character_key_to_name(character));
        extra_textures[side]=g_title_resource_manager.load_texture(path,&width,&height);
        ::CSprite *sprite=&extra_images[side];
        sprite->set_texture(extra_textures[side],0,0,width,height);
        if(side!=0) {
            sprite->scale_x=-1.0f;
            sprite->scale_y=1.0f;
        }
        selected_effects[side]=&effects[character][0];
    }
}
}
