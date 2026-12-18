#include "battle/animation/AnimationSpriteState.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/BattleRenderHelpers.hpp"
#include "FighterPhaseRenderState.hpp"
#include "battle/animation/PatResourceContracts.hpp"

namespace th105 {
struct FighterRenderView {
 void *vptr;
 AnimationSpriteState sprite_state;
 unsigned char pad_130[0x28];
 const FrameData *collision_frame;
 unsigned char pad_15c[0x14];
 FighterRenderView *opponent;
 unsigned char pad_174[0x12];
 short hit_stop;
 unsigned char pad_188[0x304];
 short time_stop;
 unsigned char pad_48e[0x1e2];
 int countdown_670;
 FighterPhaseRenderState history_674;
 void render();
};
typedef char FrameOffset[offsetof(FighterRenderView,collision_frame)==0x158?1:-1];
typedef char HistoryOffset[offsetof(FighterRenderView,history_674)==0x674?1:-1];
typedef char HistorySize[sizeof(FighterPhaseRenderState)==0x14?1:-1];
void FighterRenderView::render()
{
    const float &frame_x = static_cast<short>(collision_frame->pivot_x_bits);
    const float &frame_y = static_cast<short>(collision_frame->pivot_y_bits);
    sprite_state.sprite.reset_transform();
    sprite_state.sprite.scale_x(static_cast<float>(sprite_state.facing));
    sprite_state.sprite.scale_x(sprite_state.scale_x,
        static_cast<float>((frame_x+sprite_state.center_x)*sprite_state.facing));
    sprite_state.sprite.scale_y(sprite_state.scale_y,
        static_cast<float>(frame_y-sprite_state.center_y));
    sprite_state.sprite.rotate_xyz(sprite_state.rotation_x,sprite_state.rotation_y,
        static_cast<float>(sprite_state.rotation_z*sprite_state.facing),
        static_cast<float>((frame_x+sprite_state.center_x)*sprite_state.facing),
        static_cast<float>(frame_y-sprite_state.center_y),0.0f);
    sprite_state.sprite.translate(static_cast<float>(-sprite_state.facing*frame_x),-frame_y,0.0f);
    if(hit_stop>0 && is_state_13c_in_32_95(reinterpret_cast<Character *>(this)))
        sprite_state.sprite.translate(static_cast<float>(sprite_state.position_x+(2-4*(hit_stop%2))),
            -sprite_state.position_y,0.0f);
    else
        sprite_state.sprite.translate(sprite_state.position_x,-sprite_state.position_y,0.0f);
    if(hit_stop==0 && opponent->time_stop==0) {
        history_674.enqueue(&sprite_state.sprite,2);
        if(countdown_670<=0) {
            history_674.pop_front_if_any();
            history_674.pop_front_if_any();
        }
    }
    g_battle_background_layout.transform_sprite(&sprite_state.sprite);
}
}
