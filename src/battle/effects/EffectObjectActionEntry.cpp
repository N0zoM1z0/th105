#include "battle/effects/EffectObjectState.hpp"
namespace th105 {
unsigned __cdecl mt19937_next_u32();
int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
// Pointer-only receiver, never instantiated or embedded as a complete owner.
struct EffectObjectEntryView : EffectObjectState {
    void initialize_action_65bf90();
    void emit_fighter_effect_433cc0(int id, float x, float y, int facing, int layer);
    void dispatch_indexed_event_member(unsigned id);
};
#define R(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define MT(n) static_cast<float>(mt19937_next_u32() % (n##u))
void EffectObjectEntryView::initialize_action_65bf90()
{
    switch (current_action) {
    case 51:
        scale_x = 2.0f; scale_y = 2.0f; break;
    case 53: rotation_z = static_cast<float>(MT(360)); break;
    case 54: rotation_z = static_cast<float>(MT(360)); break;
    case 59: rotation_z = 90.0f; break;
    case 62: scale_x = 0.1f; scale_y = 0.1f; break;
    case 64: rotation_z = static_cast<float>(MT(360)); break;
    case 65: rotation_z = static_cast<float>(MT(360)); break;
    case 66: rotation_z = static_cast<float>(MT(360)); break;
    case 67: rotation_z = static_cast<float>(MT(360)); break;
    case 68: rotation_z = static_cast<float>(MT(360)); break;
    case 69: rotation_z = static_cast<float>(MT(360)); break;
    case 101:
        scale_x = static_cast<float>(MT(200) * 0.01f + 0.1f);
        scale_y = scale_x;
        velocity_x = static_cast<float>(MT(60) - 30.0);
        velocity_y = static_cast<float>(MT(60) - 30.0);
        break;
    case 102: case 103: {
        scale_x = static_cast<float>(MT(1400) * 0.01f + 2.0);
        scale_y = static_cast<float>(MT(300) * 0.01f + 1.0);
        float angle = static_cast<float>(MT(360));
        float speed = static_cast<float>(MT(20) + 5.0);
        velocity_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(angle) * speed);
        velocity_y = static_cast<float>(lookup_orientation_sine_quantized_abs(angle) * speed);
        rotation_z = -angle;
        break;
    }
    case 112:
        scale_x = 3.0f; scale_y = 3.0f;
        rotation_z = static_cast<float>(R(360)); break;
    case 125:
        if (spawn_context->current_action == 214) {
            if (spawn_context->sequence_index == 1 || spawn_context->sequence_index == 2)
                rotation_z = spawn_context->rotation_z;
            if (spawn_context->current_action == 214) {
                if (spawn_context->sequence_index == 3 || spawn_context->sequence_index == 4)
                    rotation_z = static_cast<float>(spawn_context->rotation_z + 180.0);
            }
        }
        break;
    case 135: rotation_x = 80.0f; break;
    case 136:
        scale_x = static_cast<float>(static_cast<float>(R(15) * 0.1f) + 0.5);
        scale_y = static_cast<float>(static_cast<float>(R(10) * 0.1f) + 1.0);
        color_alpha = 0;
        break;
    case 140:
        state_170 = 1.0f;
        rotation_z = static_cast<float>(R(360));
        rotation_x = static_cast<float>(R(140) - 70.0);
        rotation_y = static_cast<float>(R(140) - 70.0);
        break;
    case 142: state_170 = 1.0f; break;
    case 150: case 152: case 154: state_170 = 0.0f; break;
    case 151: case 153: case 155: state_170 = 0.0f; color_alpha = 0; break;
    case 160:
        rotation_z = static_cast<float>(R(360));
        velocity_y = static_cast<float>(R(30) * 0.1f + 6.0);
        velocity_x = static_cast<float>(R(50) * 0.1f + 10.0);
        emit_fighter_effect_433cc0(162,position_x,position_y,static_cast<unsigned char>(facing),1);
        emit_fighter_effect_433cc0(162,position_x,position_y,static_cast<unsigned char>(facing),1);
        emit_fighter_effect_433cc0(163,position_x,position_y,static_cast<unsigned char>(facing),1);
        emit_fighter_effect_433cc0(163,position_x,position_y,static_cast<unsigned char>(facing),1);
        emit_fighter_effect_433cc0(164,position_x,position_y,static_cast<unsigned char>(facing),1);
        emit_fighter_effect_433cc0(164,position_x,position_y,static_cast<unsigned char>(facing),1);
        emit_fighter_effect_433cc0(165,position_x,position_y,static_cast<unsigned char>(facing),1);
        dispatch_indexed_event_member(58);
        break;
    case 161: rotation_z = static_cast<float>(R(360)); velocity_y = 0.0f; break;
    case 162: case 163: case 164:
        rotation_z = static_cast<float>(R(360));
        scale_x = static_cast<float>(R(60) * 0.01f + 0.7f);
        state_170 = static_cast<float>(R(6) + 4.0);
        state_174 = static_cast<float>(7.0 - R(14));
        scale_y = scale_x;
        velocity_y = static_cast<float>(R(120) * 0.1f + 2.0);
        velocity_x = static_cast<float>(R(300) * 0.1f + 20.0);
        break;
    case 165: rotation_z = static_cast<float>(R(360)); break;
    case 200: rotation_z = static_cast<float>(R(360)); break;
    case 201: rotation_z = static_cast<float>(R(360)); break;
    case 202:
        scale_x = static_cast<float>(R(100) * 0.01f + 0.5);
        scale_y = scale_x;
        rotation_z = static_cast<float>(R(360));
        break;
    case 302:
        rotation_z = static_cast<float>(80.0 - R(25));
        velocity_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(rotation_z) * 60.0);
        velocity_y = static_cast<float>(lookup_orientation_sine_quantized_abs(rotation_z) * -60.0);
        break;
    case 303:
        rotation_z = static_cast<float>(80.0 - R(25));
        velocity_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(rotation_z) * 50.0);
        velocity_y = static_cast<float>(lookup_orientation_sine_quantized_abs(rotation_z) * -50.0);
        break;
    case 304:
        rotation_z = static_cast<float>(R(15) + 30.0);
        color_alpha = 0;
        break;
    case 300:
        rotation_z = 10.0f; color_alpha = 0; break;
    case 301: case 306: case 307: case 308: case 309:
        rotation_z = 10.0f; color_alpha = 0; break;
    }
}
#undef MT
#undef R
} // namespace th105
