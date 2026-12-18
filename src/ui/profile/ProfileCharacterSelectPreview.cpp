#include "ui/profile/ProfileSubmenus.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);
extern "C" const char profile_stand_path_format[];

namespace th105 {
const char *__cdecl character_key_to_name(int character_key);

void CProfileCharacterSelect::refresh_character_preview()
{
    g_title_resource_manager.release_texture(texture);
    if (character == -1)
        return;

    char path[260];
    wsprintfA(path, profile_stand_path_format, character_key_to_name(character));
    unsigned handle;
    texture = *g_title_resource_manager.load_texture(&handle, path, 0, 0);
    if (texture == 0)
        return;
    stand.set_texture(texture, 0, 0, 512, 480);
    stand.set_color(0xff808080u);
}
} // namespace th105
