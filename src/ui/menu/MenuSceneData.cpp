#include "engine/SceneIds.hpp"
#include "ui/menu/MenuSceneData.hpp"
#include "battle/StageIds.hpp"
#include "characters/CharacterIds.hpp"

using namespace th105;

extern "C" {

int g_scene_mode = th105::SceneNoRequest;
int g_next_scene_mode = -1;

extern const char title_design_path[] = "data/scene/title/title.dat";
extern const char title_menu_item_path[] = "data/scene/title/menu_item.bmp";
extern const char title_base_path[] = "data/scene/title/base.bmp";
extern const char ending_staffroll_path[] = "data/scene/staffroll/staffroll.txt";
extern const char guide_texture_path_format[] = "data/guide/%02d.bmp";

extern const char battle_menu_story_path[] = "data/menu/battle/pauseStory.dat";
extern const char battle_menu_normal_path[] = "data/menu/battle/pause.dat";
extern const char battle_menu_practice_path[] = "data/menu/battle/pausePractice.dat";
extern const char menu_continue_design_path[] = "data/menu/continue/continue.dat";
extern const char menu_end_design_path[] = "data/menu/result/result.dat";
extern const char menu_select_design_path[] = "data/menu/select/select.dat";
extern const char select_background_path[] = "data/scene/select/bg.bmp";
extern const char select_clear_path[] = "data/scene/select/scenario/clear.bmp";
extern const char select_character_name_path[] = "data/scene/select/scenario/chr_name.bmp";
extern const char select_design_path[] = "data/scene/select/scenario/sc.dat";
extern const char scenario_stand_path_format[] = "data/stand/%s.bmp";
extern const char profile_stand_path_format[] = "data/stand/%s.bmp";
extern const char profile_character_select_design_path[] = "data/profile/deck1/deck1.dat";

// The menu font/texture pipeline consumes CP932 rather than UTF-8.
extern const char continue_save_prompt[] = "\x83\x8a\x83\x76\x83\x8c\x83\x43\x82\xf0\x95\xdb\x91"
                                           "\xb6\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern const char continue_save_success[] =
    "\x83\x8a\x83\x76\x83\x8c\x83\x43\x82\xf0\x95\xdb\x91\xb6\x82\xb5\x82\xdc\x82\xb5\x82\xbd";
extern const char continue_count_prompt_format[] =
    "\x83\x52\x83\x93\x83\x65\x83\x42\x83\x6a\x83\x85\x81\x5b\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81"
    "\x48\x20\x20\x20\x82\xa0\x82\xc6\x25\x64\x89\xf1";
extern const char battle_save_select_prompt[] =
    "\x83\x5a\x83\x8c\x83\x4e\x83\x67\x82\xd6\x96\xdf\x82\xe8\x82\xdc\x82\xb7\x81\x42\x83\x8a\x83"
    "\x76\x83\x8c\x83\x43\x82\xf0\x95\xdb\x91\xb6\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern const char battle_save_title_prompt[] =
    "\x83\x5e\x83\x43\x83\x67\x83\x8b\x82\xc9\x96\xdf\x82\xe8\x82\xdc\x82\xb7\x81\x42\x83\x8a\x83"
    "\x76\x83\x8c\x83\x43\x82\xf0\x95\xdb\x91\xb6\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern const char battle_save_success[] =
    "\x83\x8a\x83\x76\x83\x8c\x83\x43\x82\xf0\x95\xdb\x91\xb6\x82\xb5\x82\xdc\x82\xb5\x82\xbd";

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
extern const int select_stage_ids[16] = {StageRandom,
                                         StageCollapsedShrine,
                                         StageForestOfMagic,
                                         StageGenbuRavine,
                                         StageYoukaiMountain,
                                         StageSeaOfClouds,
                                         StageBhavaAgra,
                                         StageHakureiShrine,
                                         StageKirisameMagicShop,
                                         StageScarletClockTower,
                                         StageForestOfDolls,
                                         StageScarletLibrary,
                                         StageNetherworld,
                                         StageScarletLobby,
                                         StageHakugyokurouGarden,
                                         StageBambooForest};
extern const int select_default_bgm_ids[16] = {
    BgmRandom, BgmCollapsedShrine, BgmForestOfMagic, BgmGenbuRavine, BgmYoukaiMountain,
    BgmIku,    BgmTenshi,          BgmReimu,         BgmMarisa,      BgmSakuya,
    BgmAlice,  BgmPatchouli,       BgmYoumu,         BgmRemilia,     BgmYuyuko,
    BgmUdonge};
extern const int select_alternate_bgm_ids[16] = {
    BgmNone, BgmSuika, BgmYukari, BgmKomachi, BgmAya,  BgmNone, BgmNone, BgmNone,
    BgmNone, BgmNone,  BgmNone,   BgmNone,    BgmNone, BgmNone, BgmNone, BgmNone};
extern const int select_character_grid_ids[16] = {
    CharacterReimu,   CharacterSakuya,  CharacterYoumu,  CharacterMarisa,
    CharacterAlice,   CharacterRemilia, CharacterYuyuko, CharacterPatchouli,
    CharacterYukari,  CharacterUdonge,  CharacterAya,    CharacterSuika,
    CharacterKomachi, CharacterIku,     CharacterTenshi, CharacterRandom};

} // extern "C"
