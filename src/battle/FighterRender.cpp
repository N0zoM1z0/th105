#include "AnimationSpriteState.hpp"
#include "BattleRenderHelpers.hpp"
#include "FighterPhaseRenderState.hpp"
#include "PatResourceContracts.hpp"

namespace th105 {
struct FighterRenderView {
 void *vptr;
 AnimationSpriteState sprite_004;
 unsigned char pad_130[0x28];
 const FrameData *frame_158;
 unsigned char pad_15c[0x14];
 FighterRenderView *peer_170;
 unsigned char pad_174[0x12];
 short hitstop_186;
 unsigned char pad_188[0x304];
 short peer_gate_48c;
 unsigned char pad_48e[0x1e2];
 int countdown_670;
 FighterPhaseRenderState history_674;
 void render();
};
typedef char FrameOffset[offsetof(FighterRenderView,frame_158)==0x158?1:-1];
typedef char HistoryOffset[offsetof(FighterRenderView,history_674)==0x674?1:-1];
typedef char HistorySize[sizeof(FighterPhaseRenderState)==0x14?1:-1];
void FighterRenderView::render()
{
    const float &frame_x = static_cast<short>(frame_158->pivot_x_bits_04);
    const float &frame_y = static_cast<short>(frame_158->pivot_y_bits_06);
    sprite_004.sprite.reset_transform();
    sprite_004.sprite.scale_x(static_cast<float>(sprite_004.facing));
    sprite_004.sprite.scale_x(sprite_004.scale_x,
        static_cast<float>((frame_x+sprite_004.center_x)*sprite_004.facing));
    sprite_004.sprite.scale_y(sprite_004.scale_y,
        static_cast<float>(frame_y-sprite_004.center_y));
    sprite_004.sprite.rotate_xyz(sprite_004.rotation_x,sprite_004.rotation_y,
        static_cast<float>(sprite_004.rotation_z*sprite_004.facing),
        static_cast<float>((frame_x+sprite_004.center_x)*sprite_004.facing),
        static_cast<float>(frame_y-sprite_004.center_y),0.0f);
    sprite_004.sprite.translate(static_cast<float>(-sprite_004.facing*frame_x),-frame_y,0.0f);
    if(hitstop_186>0 && is_state_13c_in_32_95(reinterpret_cast<Fighter *>(this)))
        sprite_004.sprite.translate(static_cast<float>(sprite_004.position_x+(2-4*(hitstop_186%2))),
            -sprite_004.position_y,0.0f);
    else
        sprite_004.sprite.translate(sprite_004.position_x,-sprite_004.position_y,0.0f);
    if(hitstop_186==0 && peer_170->peer_gate_48c==0) {
        history_674.enqueue_45ad40(&sprite_004.sprite,2);
        if(countdown_670<=0) {
            history_674.pop_front_if_any();
            history_674.pop_front_if_any();
        }
    }
    g_battle_background_layout.transform_sprite(&sprite_004.sprite);
}
}
