#pragma once
#include "engine/SceneBase.hpp"
#include "ui/scene/Title.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "input/InputCluster.hpp"
#include "ui/select/SelectSetupState.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/design/Tile.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "battle/effects/EffectManager.hpp"
#include <string>
#include <deque>
#include <vector>
#include <stddef.h>
namespace th105 {
// Pointer-only call views, never embedded or instantiated.

struct SelectEffectCall {
 virtual void slot00();virtual void load_04(const char *,unsigned);
 virtual void slot08();virtual void *spawn_0c(int,float,float,unsigned char,unsigned char,int);
};
extern "C" const int select_ids_6208[],select_ids_6248[],select_ids_6288[];
extern "C" const char select_ctor_bg[],select_ctor_names[],select_ctor_rnd_names[],select_ctor_character_design[];
extern "C" const char select_ctor_cursor_format[],select_ctor_back1[],select_ctor_back2[],select_ctor_bg_design[];
extern "C" const char select_ctor_bg_picture_format[],select_ctor_bg_name_format[],select_ctor_music[];
extern "C" const char select_ctor_palette_format[],select_ctor_stand_format[];
struct CNetworkBase;
CNetworkBase *get_network_session();
class CSelect : public CSceneBase {
public:
 CSelect(); virtual ~CSelect();
 void bind_character(int side,int character);
 virtual int update();virtual bool render();
 virtual void on_scene_enter(int);virtual void on_scene_exit(int);
 virtual int update_selection();
 int update_characters();
 int update_stage();
 // Full2ED8 allocation is separately observed in the accepted scene factory.
 // Unknown uninitialized byte ranges are layout evidence, not shaping locals.
 int state_008;
 MatchSetup *setup;
 CInputManager *inputs[2];
 CInputManagerCluster input_018;
 bool fields_090[3];bool locked;
 int choice_count;
 std::vector<int> choices,variants,extras;
 std::string strings[2];
 // Four actual trivial cursor records, two axes per player.
 MenuCursorState character_cursors[2][2];
 CDesignBase character_design;
 DesignTextureHandle cursor_textures[2];::CSprite cursor_images[2];
 DesignTextureHandle background_2b4;::CSprite background_2b8;
 DesignTextureHandle names_34c;::CTile names_350;
 DesignTextureHandle random_names_3f4;::CSprite random_names_3f8;
 DesignTextureHandle extra_textures[2];::CSprite extra_images[2];
 ::CDesignObjectBase *slots_5bc[16];
 ::CDesignObjectBase *slots_5fc[2];::CDesignObjectBase *slots_604[2];
 int field_60c;CSprite *player_names[2];::CDesignObjectBase *anchor;
 DesignTextureHandle back_textures[2];CSpriteEx back_images[2];
 int field_7f4;unsigned char fields_7f8[4];
 CEffectManager<CSelectObject> effects[15][2];
 // The effects of each side's chosen character; null for random.
 CEffectManager<CSelectObject> *selected_effects[2];
 MenuCursorState stage_cursor,variant_cursor;
 CDesignBase background_design;
 DesignTextureHandle pictures[16],names_19f8[16];
 ::CSprite picture_images[16],name_images[16];
 ::CDesignObjectBase *slots_2cb8[3];::CDesignObjectBase *background_anchor_2cc4,*background_anchor_2cc8;
 DesignTextureHandle music_2ccc;::CTile music_2cd0;
 ::CDesignObjectBase *music_anchor;unsigned char guide_mix;
 int field_2d7c;float field_2d80,field_2d84;
 GuideOverlay guides[2];
};
#define CHECK_FIELD(n,o) typedef char SelectLayout_##n[(offsetof(CSelect,n)==o)?1:-1]
CHECK_FIELD(input_018,0x18);CHECK_FIELD(choices,0x98);
CHECK_FIELD(character_cursors,0x100);CHECK_FIELD(selected_effects,0x1954);
CHECK_FIELD(stage_cursor,0x195c);CHECK_FIELD(variant_cursor,0x1970);
CHECK_FIELD(guide_mix,0x2d78);
CHECK_FIELD(strings,0xc8);CHECK_FIELD(character_design,0x150);
CHECK_FIELD(cursor_images,0x18c);CHECK_FIELD(background_2b8,0x2b8);
CHECK_FIELD(names_350,0x350);CHECK_FIELD(random_names_3f8,0x3f8);
CHECK_FIELD(extra_images,0x494);CHECK_FIELD(slots_5bc,0x5bc);
CHECK_FIELD(back_images,0x624);CHECK_FIELD(effects,0x7fc);
CHECK_FIELD(background_design,0x1984);CHECK_FIELD(pictures,0x19b8);
CHECK_FIELD(names_19f8,0x19f8);CHECK_FIELD(picture_images,0x1a38);
CHECK_FIELD(name_images,0x2378);CHECK_FIELD(music_2cd0,0x2cd0);
CHECK_FIELD(guides,0x2d88);
typedef char SelectCompleteStorage[(sizeof(CSelect)==0x2ed8)?1:-1];
#undef CHECK_FIELD
}

typedef char CSelect_state_offset[offsetof(th105::CSelect,state_008)==8?1:-1];
typedef char CSelect_setup_offset[offsetof(th105::CSelect,setup)==0xc?1:-1];
typedef char CSelect_inputs_offset[offsetof(th105::CSelect,inputs)==0x10?1:-1];
