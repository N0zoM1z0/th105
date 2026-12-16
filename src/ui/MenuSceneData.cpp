extern "C" {

int g_scene_mode = 22;
int g_next_scene_mode = -1;

extern const char title_design_path[] = "data/scene/title/title.dat";
extern const char title_menu_item_path[] = "data/scene/title/menu_item.bmp";
extern const char title_base_path[] = "data/scene/title/base.bmp";
extern const char ending_staffroll_path[] = "data/scene/staffroll/staffroll.txt";
extern const char guide_texture_path_format[] = "data/guide/%02d.bmp";

extern const char select_ctor_bg[] = "data/scene/select/bg.bmp";
extern const char select_ctor_bg_design[] = "data/scene/select/bg/bg.dat";
extern const char select_ctor_bg_name_format[] = "data/scene/select/bg/bg_name%02d.bmp";
extern const char select_ctor_bg_picture_format[] = "data/scene/select/bg/bg_pict%02d.bmp";
extern const char select_ctor_music[] = "data/scene/select/bg/bg_music.bmp";

extern const char select_ctor_character_design[] = "data/scene/select/character/character.dat";
extern const char select_ctor_names[] = "data/scene/select/character/chr_name.bmp";
extern const char select_ctor_rnd_names[] = "data/scene/select/character/chr_name_rnd.bmp";
extern const char select_ctor_back1[] = "data/scene/select/character/back1.bmp";
extern const char select_ctor_back2[] = "data/scene/select/character/back2.bmp";
extern const char select_ctor_cursor_format[] = "data/scene/select/character/chr_cursor%dp.bmp";
extern const char select_ctor_palette_format[] = "data/scene/select/character/%s/palette%03d.bmp";
extern const char select_ctor_stand_format[] = "data/scene/select/character/%s/stand.pat";
extern const char select_character_portrait_format[] = "data/scene/select/character/cha_%s.bmp";

// Parallel entries describe the stage's default and alternative music choices.
extern const int select_ids_6208[16] = {99, 0, 1, 2, 3, 4, 5, 10, 11, 12, 13, 14, 15, 16, 17, 18};
extern const int select_ids_6248[16] = {99, 0, 1, 2, 3, 4, 5, 10, 11, 12, 13, 15, 14, 17, 16, 20};
extern const int select_ids_6288[16] = {-1, 19, 18, 22, 21, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
extern const int select_character_ids_61c8[16] = {0, 2, 5, 1, 3, 6, 7, 4, 8, 10, 11, 9, 12, 13, 14, 15};

} // extern "C"
