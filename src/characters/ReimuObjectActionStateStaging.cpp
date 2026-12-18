#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "ReimuObjectOwnerView.hpp"
// ReimuObject update root at 0x00496540 in the original Japanese v1.06a.
// The 17-slot receiver view preserves observed float lifetimes; its original
// nominal and lifecycle identities remain open.
#include "ReimuObjectActionStateStaging.hpp"
#include "CharacterObjectEffects.hpp"
#include "CharacterObjectRuntime.hpp"
#include <math.h>

namespace th105 {

// Match-mode switches retain target-observed 3,2,1,0 physical block order.

//902 publishes two interleaved float rectangles at owner+7A8..7C4.
// A member view preserves VC8's float rounding and owner-pointer reloads;
// raw float-pointer stores erase those target-observed operations.
// The preceding bytes are unmodeled owner state, not an asserted base layout.
struct ReimuOwnerBoundaryView {
    unsigned char unknown_000[0x7a8];
    float x_lower_0;
    float x_lower_1;
    float x_upper_0;
    float x_upper_1;
    float y_upper_0;
    float y_upper_1;
    float y_lower_0;
    float y_lower_1;
};

typedef char ReimuOwnerBoundary_x_lower_0_offset[
    offsetof(ReimuOwnerBoundaryView, x_lower_0) == 0x7a8 ? 1 : -1];
typedef char ReimuOwnerBoundary_x_lower_1_offset[
    offsetof(ReimuOwnerBoundaryView, x_lower_1) == 0x7ac ? 1 : -1];
typedef char ReimuOwnerBoundary_x_upper_0_offset[
    offsetof(ReimuOwnerBoundaryView, x_upper_0) == 0x7b0 ? 1 : -1];
typedef char ReimuOwnerBoundary_x_upper_1_offset[
    offsetof(ReimuOwnerBoundaryView, x_upper_1) == 0x7b4 ? 1 : -1];
typedef char ReimuOwnerBoundary_y_upper_0_offset[
    offsetof(ReimuOwnerBoundaryView, y_upper_0) == 0x7b8 ? 1 : -1];
typedef char ReimuOwnerBoundary_y_upper_1_offset[
    offsetof(ReimuOwnerBoundaryView, y_upper_1) == 0x7bc ? 1 : -1];
typedef char ReimuOwnerBoundary_y_lower_0_offset[
    offsetof(ReimuOwnerBoundaryView, y_lower_0) == 0x7c0 ? 1 : -1];
typedef char ReimuOwnerBoundary_y_lower_1_offset[
    offsetof(ReimuOwnerBoundaryView, y_lower_1) == 0x7c4 ? 1 : -1];

// This caller-side float view follows869/901 consumers; the original lookup
// C++ return types remain unproved.
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32();
float __fastcall stage_surface_height_at_x(Fighter *fighter);
float __cdecl atan2_degrees(float y, float x);
extern int g_battle_difficulty;

// The already-matched465190 wrapper forwards seven32-bit argument words.
// Its sixth word carries the copied-parameter pointer to the owned manager.
class ReimuObjectOwnerSpawnView {
public:
    void dispatch_character_wave_handle(unsigned int index);
    void dispatch_indexed_event_member(unsigned int index);
    int spawn_owned_object_via_manager(
        int action, float x, float y, int facing, int variant,
        int copied_words, int copied_word_count);
};


static __forceinline void retire_sequence_effect(ReimuObjectActionStateStagingView &object)
{
    // TRANSITIONAL: keep the 801/811 retire pair distinct from action 800's tail.
    _ReadWriteBarrier();
    --object.active;
}

// Ordinary local exits preserve observed state330 write-before-x87-pop paths.

} // namespace th105
using namespace th105;
void th105::reimu_object_model::ReimuObject::dispatch_action_state()
{
    th105::ReimuObjectActionStateStagingView &_root_state =
        *reinterpret_cast<th105::ReimuObjectActionStateStagingView *>(this);
    switch (_root_state.current_action) {
    case 800:
        if (_root_state.collision_result == 5) {
            --_root_state.active;
            return;
        }
        if (_root_state.sequence_index == 0 &&
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    emit_repeated_effects_for_owner_state(0, 0, 3)) {
            --_root_state.active;
            return;
        }
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 0) {
            _root_state.replace_secondary_animation(993, 10.0f, 10, 1, 2);
            _root_state.remaining_hits = 1;
            _root_state.work_short_0 = 0;
        }
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 1) {
            sprite_state.scale_x = 2.0f;
            sprite_state.scale_y = sprite_state.scale_x;
        }
        if (_root_state.sequence_index == 0) {
            ++_root_state.work_short_0;
            sprite_state.rotation_z = reinterpret_cast<float *>(spawn_params)[0];
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], static_cast<float>(
                    reinterpret_cast<float *>(spawn_params)[1] + _root_state.work_short_0 * static_cast<double>(0.1f)));
        }
        if (_root_state.sequence_index < 2) {
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        }
        if (_root_state.sequence_index == 1) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * static_cast<double>(0.65f));
            if (_root_state.color_alpha >= 5) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 5);
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
                return;
            }
        }
        if (_root_state.sequence_index == 2) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.4f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.4f));
            if (_root_state.color_alpha >= 25) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 25);
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
                return;
            }
        }
        if (_root_state.collision_result != 0 && _root_state.sequence_index == 0) {
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->release_secondary_animation_renderer();
            next_sequence_block();
            float copied[3] = {-sprite_state.rotation_z, 0.0f, 2.0f};
            reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->
                spawn_owned_object_via_manager(800, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<int>(copied), 3);
            return;
        }
        if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y > 1000.0 || sprite_state.position_y < -120.0) {
            --_root_state.active;
            return;
        }
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
            --_root_state.active;
        return;


    case 801:
        if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y > 1000.0 || sprite_state.position_y < -240.0 ||
                _root_state.collision_result == 5 || (_root_state.sequence_index < 2 &&
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                        emit_repeated_effects_for_owner_state(0, 3, 8)))
            {
            --_root_state.active;
            return;
        }
        sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 18.0);
        switch (_root_state.sequence_index) {
        case 0:
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            if (sprite_state.scale_x < 1.0) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            } else {
                sprite_state.scale_x = 1.0f;
                sprite_state.scale_y = sprite_state.scale_x;
                next_sequence_block();
            }
            break;
        case 1:
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] + static_cast<double>(0.35f));
            if (reinterpret_cast<float *>(spawn_params)[3] == 0.0f)
                _root_state.work_short_4 = 1;
            if (_root_state.work_short_4 == 0) {
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    turn_heading_toward_related(0.0f, 2.5f, 100.0f);
                if (_root_state.sequence_time % 5 == 0) {
                    float copied[3] = {sprite_state.rotation_z, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                        spawn_unparented_related_object(801, sprite_state.position_x, sprite_state.position_y,
                            static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                }
            } else {
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    turn_heading_toward_related(0.0f, 0.5f, 100.0f);
            }
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            if (_root_state.collision_result != 0) {
                reinterpret_cast<float *>(spawn_params)[1] = 2.0f;
                ++_root_state.work_short_2;
                if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(10)) {
                    select_sequence(2);
                    return;
                }
                if (_root_state.collision_result == 0)
                    _root_state.work_short_2 = 0;
                if (_root_state.remaining_hits == 0) {
                    select_sequence(2);
                    return;
                }
                if (_root_state.work_short_2 > 5) {
                    _root_state.work_short_2 = 0;
                    _root_state.collision_result = 0;
                }
            }
            if (_root_state.sequence_time > 60)
                next_sequence_block();
            break;
        case 2:
            sprite_state.motion_0f0.velocity_x = 0.0f;
            sprite_state.motion_0f0.velocity_y = sprite_state.motion_0f0.velocity_x;
            if (_root_state.color_alpha >= 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.15f));
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.15f));
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
            }
            break;
        case 3:
            sprite_state.motion_0f0.velocity_x = 0.0f;
            sprite_state.motion_0f0.velocity_y = sprite_state.motion_0f0.velocity_x;
            if (_root_state.color_alpha >= 15) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
            }
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2) {
            retire_sequence_effect(_root_state);
            return;
        }
        return;


    case 804:
        if (_root_state.collision_result == 5 || (_root_state.sequence_index < 2 &&
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    emit_repeated_effects_for_owner_state(0, 0, 5)))
            {
            --_root_state.active;
            return;
        }
        if (_root_state.sequence_index == 0) {
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0) {
                _root_state.replace_secondary_animation(993, 4.0f, 30, 1, 2);
                _root_state.work_short_0 = 0;
            }
            sprite_state.rotation_z = reinterpret_cast<float *>(spawn_params)[0];
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], 35.0f);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(10);
            if (_root_state.collision_result == 1 || _root_state.collision_result == 9) {
                reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                    set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], 2.0f);
                ++_root_state.work_short_0;
                if (_root_state.work_short_0 > 3) {
                    _root_state.work_short_0 = 0;
                    _root_state.collision_result = 0;
                }
            }
            if (_root_state.collision_result == 2 || _root_state.collision_result == 4) {
                select_sequence(2);
                _root_state.remaining_hits = 0;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->release_secondary_animation_renderer();
                sprite_state.motion_0f0.velocity_x = static_cast<float>(8.0 -
                    static_cast<float>(mt19937_next_u32() % 20u) * static_cast<double>(0.1f));
                sprite_state.motion_0f0.velocity_y = static_cast<float>(
                    static_cast<float>(mt19937_next_u32() % 25u) * static_cast<double>(0.1f) + 5.0);
            }
        }
        if (_root_state.sequence_index == 1) {
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0) {
                _root_state.replace_secondary_animation(993, 4.0f, 30, 1, 2);
                _root_state.work_short_0 = 0;
            }
            sprite_state.rotation_z = reinterpret_cast<float *>(spawn_params)[0];
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], 35.0f);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(10);
            if (_root_state.collision_result == 2 || _root_state.collision_result == 1 || _root_state.collision_result == 9) {
                reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                    set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], 2.0f);
                ++_root_state.work_short_0;
                if (_root_state.work_short_0 > 3) {
                    _root_state.work_short_0 = 0;
                    _root_state.collision_result = 0;
                }
            }
            if ((_root_state.collision_result == 2 || _root_state.collision_result == 4) &&
                    static_cast<signed char>(_root_state.remaining_hits) <= 0) {
                select_sequence(2);
                _root_state.remaining_hits = 0;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->release_secondary_animation_renderer();
                sprite_state.motion_0f0.velocity_x = static_cast<float>(8.0 -
                    static_cast<float>(mt19937_next_u32() % 20u) * static_cast<double>(0.1f));
                sprite_state.motion_0f0.velocity_y = static_cast<float>(
                    static_cast<float>(mt19937_next_u32() % 25u) * static_cast<double>(0.1f) + 5.0);
            }
        }
        if (_root_state.sequence_index == 2) {
            sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y - 0.25);
            if (sprite_state.position_y + sprite_state.motion_0f0.velocity_y < 0.0)
                sprite_state.motion_0f0.velocity_y = -sprite_state.motion_0f0.velocity_y;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 40.0);
            if (_root_state.color_alpha >= 5) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 5);
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
                return;
            }
        }
        if (_root_state.sequence_index < 2) {
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        }
        if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y > 1000.0 || sprite_state.position_y < -120.0)
            {
            --_root_state.active;
            return;
        }
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
            --_root_state.active;
        return;

    case 807:
        if ((_root_state.sequence_index == 0 && reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    emit_repeated_effects_for_owner_state(0, 3, 10)) ||
                (_root_state.sequence_index == 1 && reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    emit_repeated_effects_for_owner_state(0, 0, 0)))
            {
            --_root_state.active;
            return;
        }
        if (_root_state.sequence_index == 0 || _root_state.sequence_index == 1) {
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(20))
                _root_state.remaining_hits = 0;
            if (_root_state.sequence_time < 10 || static_cast<signed char>(_root_state.remaining_hits) > 0) {
                sprite_state.motion_0f0.velocity_x = 20.0f;
            } else {
                sprite_state.motion_0f0.velocity_x = static_cast<float>(sprite_state.motion_0f0.velocity_x - 1.5);
                if (sprite_state.motion_0f0.velocity_x < 1.5f) {
                    sprite_state.motion_0f0.velocity_x = 1.5f;
                    if (_root_state.color_alpha <= 15)
                        {
            --_root_state.active;
            return;
        }
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
                    _root_state.remaining_hits = 0;
                }
            }
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;

advance_and_retire_on_completion:
        if (!reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            return;
        {
            --_root_state.active;
            return;
        }

    case 808:
        if (_root_state.sequence_index == 0) {
            if (reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    emit_repeated_effects_for_owner_state(1, 2, 5))
                {
            --_root_state.active;
            return;
        }
            sprite_state.motion_0f0.velocity_y = 5.0f;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 5.0);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            if (_root_state.sequence_time == 5 && sprite_state.position_y < 960.0) {
                float copied[3] = {0.0f, 0.0f, 0.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    spawn_unparented_related_object(808, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 80.0),
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                copied[2] = 1.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    spawn_unparented_related_object(808, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 80.0),
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
            }
            if (_root_state.sequence_time > 10) {
                if (_root_state.color_alpha > 15) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
                    _root_state.remaining_hits = 0;
                } else {
                    --_root_state.active;
                    return;
                }
            }
        }
        if (_root_state.sequence_index == 1) {
            sprite_state.motion_0f0.velocity_y = 3.0f;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 5.0);
            if (_root_state.sequence_time > 10) {
                if (_root_state.color_alpha > 15) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
                    _root_state.remaining_hits = 0;
                } else {
                    --_root_state.active;
                    return;
                }
            }
        }
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 810:
        if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y > 1000.0 || sprite_state.position_y < -240.0 ||
                _root_state.collision_result == 5 || (_root_state.sequence_index < 3 &&
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                        emit_repeated_effects_for_owner_state(0, 2, 8)))
            {
            --_root_state.active;
            return;
        }
        sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 18.0);
        if (_root_state.sequence_index == 0) {
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            if (sprite_state.scale_x < 1.0) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            } else {
                sprite_state.scale_x = 1.0f;
                sprite_state.scale_y = sprite_state.scale_x;
                next_sequence_block();
            }
        }
        if (_root_state.sequence_index == 1) {
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] - 1.5);
            if (reinterpret_cast<float *>(spawn_params)[1] <= 0.0) {
                reinterpret_cast<float *>(spawn_params)[1] = 0.0f;
                ++_root_state.work_short_0;
                if (_root_state.work_short_0 > 15) {
                    next_sequence_block();
                    return;
                }
            }
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            if (_root_state.collision_result != 0) {
                reinterpret_cast<float *>(spawn_params)[1] = 2.0f;
                ++_root_state.work_short_2;
                if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(20))
                    _root_state.remaining_hits = 0;
                if (_root_state.remaining_hits == 0 || _root_state.collision_result == 4)
                    {
            select_sequence(3);
            return;
        }
                if (_root_state.work_short_2 > 5) {
                    _root_state.work_short_2 = 0;
                    _root_state.collision_result = 0;
                }
            }
        }
        if (_root_state.sequence_index == 2) {
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] + 0.75);
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                turn_heading_toward_related(0.0f, 2.0f, 100.0f);
            if (_root_state.sequence_time % 5 == 0) {
                float copied[3] = {sprite_state.rotation_z, 0.0f, 4.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    spawn_unparented_related_object(810, sprite_state.position_x, sprite_state.position_y,
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
            }
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            if (_root_state.collision_result != 0) {
                reinterpret_cast<float *>(spawn_params)[1] = 2.0f;
                ++_root_state.work_short_2;
                if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(20))
                    _root_state.remaining_hits = 0;
                if (_root_state.remaining_hits == 0 || _root_state.collision_result == 4)
                    {
            select_sequence(3);
            return;
        }
                if (_root_state.work_short_2 > 5) {
                    _root_state.work_short_2 = 0;
                    _root_state.collision_result = 0;
                }
            }
            if (_root_state.sequence_time > 60 || static_cast<signed char>(_root_state.remaining_hits) <= 0)
                next_sequence_block();
        }
        if (_root_state.sequence_index == 3) {
            sprite_state.motion_0f0.velocity_x = 0.0f;
            sprite_state.motion_0f0.velocity_y = sprite_state.motion_0f0.velocity_x;
            if (_root_state.color_alpha >= 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.15f));
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.15f));
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
            }
        }
        if (_root_state.sequence_index == 4) {
            sprite_state.motion_0f0.velocity_x = 0.0f;
            sprite_state.motion_0f0.velocity_y = sprite_state.motion_0f0.velocity_x;
            if (_root_state.color_alpha >= 15) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
            }
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
            --_root_state.active;
        return;

    case 811:
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        if (_root_state.sequence_index == 0) {
            if (reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    emit_repeated_effects_for_owner_state(0, 1, 4))
                {
            --_root_state.active;
            return;
        }
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 0) {
                _root_state.replace_secondary_animation(990, 20.0f, 10, 1, 2);
                _root_state.remaining_hits = 1;
                _root_state.work_short_0 = 0;
            }
            sprite_state.rotation_z = reinterpret_cast<float *>(spawn_params)[0];
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(15))
                _root_state.remaining_hits = 0;
            if (_root_state.sequence_time % 4 == 0) {
                float copied[3] = {sprite_state.rotation_z, 5.0f, 5.0f};
                // Prepare facing and outgoing fields before the coordinate RNG calls.
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    spawn_unparented_related_object(811,
                        static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(32))) + sprite_state.position_x - 16.0),
                        static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(32))) + sprite_state.position_y - 16.0),
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
            }
            if (_root_state.remaining_hits == 0) {
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->release_secondary_animation_renderer();
                select_sequence(2);
                sprite_state.scale_y = 2.0f;
                float copied[3] = {0.0f, 0.0f, 3.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    spawn_unparented_related_object(811, sprite_state.position_x, sprite_state.position_y,
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                copied[2] = 4.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    spawn_unparented_related_object(811, sprite_state.position_x, sprite_state.position_y,
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                copied[2] = 4.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    spawn_unparented_related_object(811, sprite_state.position_x, sprite_state.position_y,
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                return;
            }
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        }
        if (_root_state.sequence_index == 1) {
            if (!_root_state.parent_object)
                {
            --_root_state.active;
            return;
        }
            sprite_state.rotation_z = _root_state.parent_object->spawn_params[0];
            sprite_state.position_x = _root_state.parent_object->position_x;
            sprite_state.position_y = _root_state.parent_object->position_y;
            if (_root_state.parent_object->sequence_index == 2) {
                retire_sequence_effect(_root_state);
                return;
            }
        }
        if (_root_state.sequence_index == 2) {
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] - 1.5);
            if (reinterpret_cast<float *>(spawn_params)[1] < 2.0f)
                reinterpret_cast<float *>(spawn_params)[1] = 2.0f;
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.01f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * static_cast<double>(0.85f));
            if (sprite_state.scale_y < 0.02f)
                {
            --_root_state.active;
            return;
        }
        }
        if (_root_state.sequence_index == 3) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.02f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.channel_111 >= 40) {
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 40);
            } else {
                _root_state.channel_111 = 0;
                if (_root_state.color_alpha >= 40) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 40);
                } else {
                    --_root_state.active;
                    return;
                }
            }
        }
        if (_root_state.sequence_index == 4) {
            if (_root_state.channel_111 >= 40) {
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 40);
            } else {
                _root_state.channel_111 = 0;
                if (_root_state.color_alpha >= 40) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 40);
                } else {
                    --_root_state.active;
                    return;
                }
            }
        }
        if (_root_state.sequence_index == 5) {
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.02f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * static_cast<double>(0.95f));
            if (_root_state.color_alpha > 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            } else {
                --_root_state.active;
                return;
            }
        }
        if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y > 1000.0 || sprite_state.position_y < -120.0)
            {
            --_root_state.active;
            return;
        }
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
            --_root_state.active;
        return;

    case 812: {
        if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y > 1000.0 || sprite_state.position_y < -240.0 ||
                _root_state.collision_result == 5 || (_root_state.sequence_index <= 1 &&
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                        emit_repeated_effects_for_owner_state(0, 2, 8)) ||
                (_root_state.sequence_index == 2 && reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    emit_repeated_effects_for_owner_state(0, 0, 4)))
            {
            --_root_state.active;
            return;
        }
        sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 18.0);
        switch (_root_state.sequence_index) {
        case 0:
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            if (sprite_state.scale_x < 1.0) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            } else {
                sprite_state.scale_x = 1.0f;
                sprite_state.scale_y = sprite_state.scale_x;
                next_sequence_block();
            }
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            break;
        case 1:
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] - 1.5);
            if (reinterpret_cast<float *>(spawn_params)[1] <= 0.0) {
                reinterpret_cast<float *>(spawn_params)[1] = 0.0f;
                _root_state.work_short_0 = static_cast<short>(_root_state.work_short_0 + 1);
                if (_root_state.sequence_time % 3 == 0) {
                    float copied[3] = {sprite_state.rotation_z, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                        spawn_unparented_related_object(812, sprite_state.position_x, sprite_state.position_y,
                            static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                }
                if (_root_state.work_short_0 > 3) {
                    float copied[4];
                    copied[0] = reinterpret_cast<float *>(spawn_params)[0];
                    copied[1] = 0.0f;
                    copied[2] = 3.0f;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                        spawn_unparented_related_object(812, sprite_state.position_x, sprite_state.position_y,
                            static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                    for (float sector = 0.0f; sector < 8.0f; sector = static_cast<float>(sector + 1.0)) {
                        copied[0] = reinterpret_cast<float *>(spawn_params)[0];
                        copied[1] = 0.0f;
                        copied[2] = 2.0f;
                        copied[3] = static_cast<float>(sector * 45.0 + copied[0]);
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                            spawn_unparented_related_object(812, sprite_state.position_x, sprite_state.position_y,
                                static_cast<unsigned char>(sprite_state.facing), 1,
                                reinterpret_cast<const unsigned *>(copied), 4);
                    }
                    --_root_state.active;
                    return;
                }
            }
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(30);
            if (_root_state.collision_result != 0)
                {
            select_sequence(3);
            return;
        }
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            break;
        case 2:
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] + 0.5);
            if (_root_state.sequence_time % 5 == 0) {
                float copied[3] = {sprite_state.rotation_z, 0.0f, 4.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
                    spawn_unparented_related_object(812, sprite_state.position_x, sprite_state.position_y,
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
            }
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            sprite_state.motion_0f0.velocity_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(reinterpret_cast<float *>(spawn_params)[3]) *
                this->work_float_0 + sprite_state.motion_0f0.velocity_x);
            sprite_state.motion_0f0.velocity_y = static_cast<float>(lookup_orientation_sine_quantized_abs(reinterpret_cast<float *>(spawn_params)[3]) *
                this->work_float_0 + sprite_state.motion_0f0.velocity_y);
            this->work_float_0 = static_cast<float>(this->work_float_0 - 0.25);
            if (this->work_float_0 < 0.0f)
                this->work_float_0 = 0.0f;
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(3);
            if (_root_state.collision_result != 0) {
                select_sequence(3);
                return;
            }
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            break;
        case 3: case 4:
            if (_root_state.color_alpha >= 15) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
            }
            break;
        }
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
            --_root_state.active;
        return;
    }

    case 815:
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        if (_root_state.sequence_index == 0 && _root_state.sequence_time == 15) {
            float copied[3] = {0.0f, 0.0f, 4.0f};
            reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->
                spawn_owned_object_via_manager(815, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<int>(copied), 3);
            reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(5);
            {
            --_root_state.active;
            return;
        }
        }
        if (_root_state.sequence_index == 1) {
            sprite_state.scale_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.1f) + sprite_state.scale_x);
            sprite_state.scale_y = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.1f) + sprite_state.scale_y);
            if (_root_state.color_alpha < 15)
                {
            _root_state.color_alpha = 0;
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
        }
        if (_root_state.sequence_index == 2 && _root_state.sequence_time == 15) {
            select_sequence(1);
            return;
        }
        if (_root_state.sequence_index == 0 || _root_state.sequence_index == 2) {
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y -= sprite_state.motion_0f0.velocity_y;
        }
        if ((_root_state.sequence_index == 3 && (_root_state.sequence_time > 120 || _root_state.remaining_hits == 0)) || _root_state.sequence_index == 4) {
            _root_state.remaining_hits = 0;
            if (_root_state.color_alpha >= 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
                return;
            }
            _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
            _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 10);
        }
        if (_root_state.sequence_index == 3) {
            if (reinterpret_cast<CharacterObjectEffectEmitter *>(this)->emit_repeated_effects_for_owner_state(1, 5, 10))
                {
            --_root_state.active;
            return;
        }
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            if (static_cast<signed char>(_root_state.remaining_hits) > 0) {
                if (_root_state.collision_result == 4 || _root_state.collision_result == 8)
                    _root_state.collision_result = 0;
                if (_root_state.collision_result != 0) {
                    ++_root_state.work_short_0;
                    if (_root_state.work_short_0 >= 6) {
                        _root_state.work_short_0 = 0;
                        _root_state.collision_result = 0;
                    }
                }
            }
        }
        if (_root_state.sequence_index == 4 && _root_state.sequence_time == 5) {
            float copied[3] = {0.0f, 0.0f, 3.0f};
            reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->
                spawn_owned_object_via_manager(815, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<int>(copied), 3);
        }
        if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y > 1000.0 || sprite_state.position_y < -120.0)
            {
            --_root_state.active;
            return;
        }
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
            --_root_state.active;
        return;

    case 816:
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        switch (_root_state.sequence_index) {
        case 0:
            if (reinterpret_cast<CharacterObjectEffectEmitter *>(this)->emit_repeated_effects_for_owner_state(0, 1, 5))
                {
            --_root_state.active;
            return;
        }
            if (_root_state.work_short_0 == 0) {
                sprite_state.motion_0f0.velocity_x = static_cast<float>(sprite_state.motion_0f0.velocity_x + 2.5);
                if (_root_state.sequence_time % 3 == 0) {
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        816, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                if (sprite_state.motion_0f0.velocity_x > -1.0f)
                    sprite_state.motion_0f0.velocity_x = -1.0f;
                if (_root_state.color_alpha <= 235) _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha + 20); else _root_state.color_alpha = 255;
                if (_root_state.color_alpha == 255) {
                    _root_state.remaining_hits = 1;
                    _root_state.work_short_0 = 1;
                }
            }
            if (_root_state.work_short_0 == 1) {
                sprite_state.motion_0f0.velocity_x = static_cast<float>(sprite_state.motion_0f0.velocity_x + 2.5);
                if (sprite_state.motion_0f0.velocity_x > -0.5f)
                    sprite_state.motion_0f0.velocity_x = -0.5f;
                reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
                if (_root_state.collision_result == 1 ||
                        (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 525 &&
                         *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 526) ||
                        ((*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 525 ||
                          *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 526) &&
                         *reinterpret_cast<short *>(_root_state.owner_character + 0x13e) >= 3))
                    _root_state.remaining_hits = 0;
                reinterpret_cast<CharacterObjectRuntime *>(this)->advance_phase_counter_conditional(0);
            }
            if (_root_state.remaining_hits == 0 && _root_state.work_short_0 > 0) {
                if (_root_state.work_short_0 == 1) {
                    sprite_state.motion_0f0.velocity_x = 0.0f;
                    ++_root_state.work_short_0;
                    float copied[3] = {0.0f, 0.0f, 2.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        816, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                if (_root_state.color_alpha < 40)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 40);
            }
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            break;
        case 4:
            if (reinterpret_cast<CharacterObjectEffectEmitter *>(this)->emit_repeated_effects_for_owner_state(0, 1, 5))
                {
            --_root_state.active;
            return;
        }
            if (_root_state.work_short_0 == 0) {
                if (sprite_state.motion_0f0.velocity_y < 0.0f) {
                    sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y + 2.5);
                    if (sprite_state.motion_0f0.velocity_y > -0.5f)
                        sprite_state.motion_0f0.velocity_y = -0.5f;
                }
                if (sprite_state.motion_0f0.velocity_y > 0.0f) {
                    sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y - 2.5);
                    if (sprite_state.motion_0f0.velocity_y < 0.5f)
                        sprite_state.motion_0f0.velocity_y = 0.5f;
                }
                if (_root_state.sequence_time % 3 == 0) {
                    float copied[3] = {-sprite_state.rotation_z, 0.0f, 7.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        816, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                if (_root_state.color_alpha <= 235) _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha + 20); else _root_state.color_alpha = 255;
                if (_root_state.color_alpha == 255) {
                    _root_state.remaining_hits = 1;
                    _root_state.work_short_0 = 1;
                }
            }
            if (_root_state.work_short_0 == 1) {
                if (sprite_state.motion_0f0.velocity_y < 0.0f) {
                    sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y + 2.5);
                    if (sprite_state.motion_0f0.velocity_y > -1.0f)
                        sprite_state.motion_0f0.velocity_y = -1.0f;
                }
                if (sprite_state.motion_0f0.velocity_y > 0.0f) {
                    sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y - 2.5);
                    if (sprite_state.motion_0f0.velocity_y < 1.0f)
                        sprite_state.motion_0f0.velocity_y = 1.0f;
                }
                reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
                if (_root_state.collision_result == 1 ||
                        (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 525 &&
                         *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 526) ||
                        ((*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 525 ||
                          *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 526) &&
                         *reinterpret_cast<short *>(_root_state.owner_character + 0x13e) >= 3))
                    _root_state.remaining_hits = 0;
                reinterpret_cast<CharacterObjectRuntime *>(this)->advance_phase_counter_conditional(0);
            }
            if (_root_state.remaining_hits == 0 && _root_state.work_short_0 > 0) {
                if (_root_state.work_short_0 == 1) {
                    sprite_state.motion_0f0.velocity_x = 0.0f;
                    ++_root_state.work_short_0;
                    float copied[3] = {-sprite_state.rotation_z, 0.0f, 6.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        816, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                if (_root_state.color_alpha < 40)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 40);
            }
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            break;
        case 2: case 6:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.02f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.02f));
            if (_root_state.color_alpha >= 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
                return;
            }
            break;
        case 3: case 7:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.01f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.01f));
            if (_root_state.color_alpha >= 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
                return;
            }
            _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
            _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 10);
            break;
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 4)
                --_root_state.active;
            return;
        }

    case 817: {
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        bool color_fade = false;
        switch (_root_state.sequence_index) {
        case 0: {
            if (_root_state.sequence_time >= 30) {
                const CharacterObjectEffectEmitter *target = reinterpret_cast<CharacterObjectEffectEmitter *>(this)->opponent;
                const float dx = target->position_x - sprite_state.position_x;
                if (fabs(dx) <= 120.0 && fabs(static_cast<float>(target->position_y - sprite_state.position_y)) <= 10.0) {
                    select_sequence(6);
                    float copied[3] = {0.0f, 0.0f, 4.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_parented_related_object(
                        817, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    int remaining = 14;
                    do {
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(25))) + 15.0);
                        copied[2] = 8.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_parented_related_object(
                            817, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                    } while (--remaining != 0);
                    return;
                }
                const int remainder = _root_state.sequence_time % 30;
                if (remainder == 0 || remainder == 2 || remainder == 4) {
                    float copied[3];
                    copied[0] = static_cast<float>(45.0 - static_cast<float>(static_cast<unsigned int>(selector_random_roll(270))));
                    copied[1] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(40)));
                    copied[2] = 3.0f;
                    const double origin_y = sprite_state.position_y + 50.0;
                    const double origin_x = sprite_state.position_x + 100.0;
                    reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->spawn_owned_object_via_manager(
                        817,
                        static_cast<float>(origin_x - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))),
                        static_cast<float>(origin_y - static_cast<float>(static_cast<unsigned int>(selector_random_roll(100)))),
                        static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<int>(copied), 3);
                }
            }

            if (_root_state.sequence_time >= (static_cast<int>(*reinterpret_cast<signed char *>(_root_state.owner_character + 0x60d)) + 3) * 60)
                goto reimu_817_case0_retire; // TRANSITIONAL (docs/REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md): shared retire block gives case 0 the target tail-merge host
            {
            const short owner_action = *reinterpret_cast<short *>(_root_state.owner_character + 0x13c); // TRANSITIONAL (docs/REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md): keeps optimizer-local numbering for 869/901/908
            if ((owner_action == 530 ||
                    owner_action == 531) &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13e) == 0)
                {
            reimu_817_case0_retire:
            --_root_state.active;
            return;
        }
            }
            break;
        }
        case 1:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.5);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + 0.5);
            if (_root_state.channel_112 < 20) {
                if (_root_state.color_alpha < 20) {
                    --_root_state.active;
                    return;
                }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 20);
                _root_state.channel_111 = _root_state.channel_112 = static_cast<unsigned char>(0);
                break;
            } else {
                color_fade = true;
            }
            break;
        case 2: {
            const float jitter = static_cast<float>(
                static_cast<float>(static_cast<unsigned int>(selector_random_roll(100))) * static_cast<double>(0.01f));
            sprite_state.scale_x = static_cast<float>(jitter + 1.0);
            sprite_state.scale_y = sprite_state.scale_x;
            if (!_root_state.parent_object)
                {
            --_root_state.active;
            return;
        }
            sprite_state.position_x = _root_state.parent_object->position_x;
            sprite_state.position_y = _root_state.parent_object->position_y;
            if (_root_state.parent_object->sequence_index != 0 && _root_state.parent_object->sequence_index != 9)
                {
            --_root_state.active;
            return;
        }
            break;
        }
        case 3: {
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 3)
                _root_state.replace_secondary_animation(992, 4.0f, 60, 1, 2);
            reinterpret_cast<float *>(spawn_params)[0] += static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(360)) - 180u);
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(60)) + 40u);
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->set_secondary_animation_alpha(static_cast<unsigned char>(this->work_float_0));
            if (!(this->work_float_0 >= 5.0f))
                {
            --_root_state.active;
            return;
        }
            this->work_float_0 = static_cast<float>(this->work_float_0 - 5.0);
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            break;
        }
        case 4:
            if (!_root_state.parent_object)
                {
            --_root_state.active;
            return;
        }
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            if (_root_state.collision_result != 0) {
                ++_root_state.work_short_0;
                if (_root_state.work_short_0 >= 6) {
                    _root_state.work_short_0 = static_cast<short>(0);
                    _root_state.collision_result = 0;
                }
            }
            if (static_cast<signed char>(_root_state.remaining_hits) > 0 && _root_state.parent_object->work_short_0 != 1) {
                const float jitter = static_cast<float>(
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(10))) * static_cast<double>(0.01f));
                sprite_state.scale_x = static_cast<float>(jitter + 1.0);
                sprite_state.scale_y = sprite_state.scale_x;
            } else {
                _root_state.remaining_hits = static_cast<unsigned char>(0);
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * static_cast<double>(0.9f));
                sprite_state.scale_y += this->work_float_0;
                this->work_float_0 = static_cast<float>(this->work_float_0 - static_cast<double>(0.1f));
                if (this->work_float_0 < 0.0f)
                    this->work_float_0 = 0.0f;
                if (_root_state.color_alpha >= 10) _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10); else _root_state.color_alpha = 0;
            }
            break;
        case 6: case 7: {
            const float jitter = static_cast<float>(
                static_cast<float>(static_cast<unsigned int>(selector_random_roll(10))) * static_cast<double>(0.01f));
            sprite_state.scale_x = static_cast<float>(jitter + 1.0);
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.sequence_time >= 40) {
                _root_state.work_short_0 = 1;
                if (_root_state.sequence_time >= 55) {
                    if (_root_state.color_alpha < 20) {
                        --_root_state.active;
                        return;
                    }
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 20);
                    color_fade = true;
                }
            } else {
                if (_root_state.sequence_time % 10 == 0) {
                    reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(16);
                    float copied[3] = {0.0f, 0.0f, 1.0f};
                    reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->spawn_owned_object_via_manager(
                        817, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), -1, reinterpret_cast<int>(copied), 3);
                }
            }
            break;
        }
        case 8: {
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.9f));
            sprite_state.rotation_z = this->work_float_1 + sprite_state.rotation_z;
            this->work_float_1 = static_cast<float>(this->work_float_1 * static_cast<double>(0.98f));
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            const signed char decrement = static_cast<signed char>(this->work_float_0);
            if (_root_state.channel_112 >= decrement) {
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - decrement);
                _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - static_cast<unsigned char>(this->work_float_0));
            } else {
                if (_root_state.color_alpha < decrement)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - decrement);
                _root_state.channel_111 = _root_state.channel_112 = static_cast<unsigned char>(0);
            }
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            break;
        }
        case 9: {
            if (sprite_state.motion_0f0.velocity_x > 0.0f) {
                sprite_state.motion_0f0.velocity_x = static_cast<float>(sprite_state.motion_0f0.velocity_x - 0.5);
                if (sprite_state.motion_0f0.velocity_x < 0.0f)
                    sprite_state.motion_0f0.velocity_x = 0.0f;
            } else {
                const CharacterObjectEffectEmitter *target = reinterpret_cast<CharacterObjectEffectEmitter *>(this)->opponent;
                const float dx = target->position_x - sprite_state.position_x;
                if (fabs(dx) <= 120.0 && fabs(static_cast<float>(target->position_y - sprite_state.position_y)) <= 10.0) {
                    select_sequence(6);
                    float copied[3] = {0.0f, 0.0f, 4.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_parented_related_object(
                        817, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    int remaining = 14;
                    do {
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(25))) + 15.0);
                        copied[2] = 8.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_parented_related_object(
                            817, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                    } while (--remaining != 0);
                    return;
                }
                const int remainder = _root_state.sequence_time % 30;
                if (remainder == 0 || remainder == 2 || remainder == 4) {
                    float copied[3];
                    copied[0] = static_cast<float>(45.0 - static_cast<float>(static_cast<unsigned int>(selector_random_roll(270))));
                    copied[1] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(40)));
                    copied[2] = 3.0f;
                    const double origin_y = sprite_state.position_y + 50.0;
                    const double origin_x = sprite_state.position_x + 100.0;
                    reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->spawn_owned_object_via_manager(
                        817,
                        static_cast<float>(origin_x - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))),
                        static_cast<float>(origin_y - static_cast<float>(static_cast<unsigned int>(selector_random_roll(100)))),
                        static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<int>(copied), 3);
                }
            }

            if (_root_state.sequence_time >= (static_cast<int>(*reinterpret_cast<signed char *>(_root_state.owner_character + 0x60d)) + 3) * 60)
                {
            --_root_state.active;
            return;
        }
            if ((*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 530 ||
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 531) &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13e) == 0)
                {
            --_root_state.active;
            return;
        }
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            break;
        }
        default:
            color_fade = false;
            break;
        }
        if (color_fade) {
            _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 20);
            _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 20);
        }
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 1)
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
            --_root_state.active;
        return;

    }

    case 821:
        if (_root_state.collision_result == 5 || (_root_state.sequence_index == 0 &&
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->emit_repeated_effects_for_owner_state(0, 0, 3)))
            {
            --_root_state.active;
            return;
        }
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 0) {
            _root_state.replace_secondary_animation(993, 4.0f, 5, 1, 2);
            _root_state.remaining_hits = 1;
            _root_state.work_short_0 = 0;
        }
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 1) {
            sprite_state.scale_x = 2.0f;
            sprite_state.scale_y = sprite_state.scale_x;
        }
        if (_root_state.sequence_index == 0) {
            sprite_state.rotation_z = reinterpret_cast<float *>(spawn_params)[0];
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(3);
            if (static_cast<signed char>(_root_state.remaining_hits) <= 0 && _root_state.collision_result != 1) {
                float copied[3] = {-sprite_state.rotation_z, 0.0f, 2.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    821, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->release_secondary_animation_renderer();
                next_sequence_block();
                sprite_state.motion_0f0.velocity_x = static_cast<float>(-sprite_state.motion_0f0.velocity_x * 0.5);
                const float launch = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(60))) * static_cast<double>(0.1f));
                sprite_state.motion_0f0.velocity_y = static_cast<float>(launch + 7.0);
                return;
            }
            if (sprite_state.position_y <= 0.0f) {
                float copied[3] = {-sprite_state.rotation_z, 0.0f, 2.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    821, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->release_secondary_animation_renderer();
                next_sequence_block();
                sprite_state.motion_0f0.velocity_x = static_cast<float>(sprite_state.motion_0f0.velocity_x * 0.25);
                const float launch = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(60))) * static_cast<double>(0.1f));
                sprite_state.motion_0f0.velocity_y = static_cast<float>(launch + 7.0);
                return;
            }
        }
        if (_root_state.sequence_index <= 1) {
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        }
        if (_root_state.sequence_index == 1) {
            sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y - 0.25);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 35.0);
            if (_root_state.color_alpha >= 5) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 5);
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
                return;
            }
        }
        if (_root_state.sequence_index == 2) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.02f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.02f));
            if (_root_state.color_alpha >= 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            } else {
                _root_state.color_alpha = 0;
                --_root_state.active;
                return;
            }
        }
        if (_root_state.sequence_index == 3) {
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z - 35.0);
            sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0xec);
            sprite_state.position_y = static_cast<float>(*reinterpret_cast<float *>(_root_state.owner_character + 0xf0) + 100.0);
            // Target821 keeps these owner exits separate. The first two
            // retire through the shared812/821/822 tail; the last is private.
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 530 &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 531) {
                --_root_state.active;
                return;
            }
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13e) == 3 &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x140) >= 4) {
                --_root_state.active;
                return;
            }
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13e) >= 4) {
                --_root_state.active;
                return;
            }
        }
        if (_root_state.sequence_index == 4) {
            sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0xec);
            sprite_state.position_y = static_cast<float>(*reinterpret_cast<float *>(_root_state.owner_character + 0xf0) + 100.0);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
        }
        if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y > 1000.0 || sprite_state.position_y < -120.0)
            {
            --_root_state.active;
            return;
        }
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
            --_root_state.active;
        return;

    case 822: {
        float packet_822_health[4];
        float packet_822_phase[4];
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        switch (_root_state.sequence_index) {
        case 0:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0) {
                packet_822_health[0] = 0.0f;
                packet_822_health[1] = 0.0f;
                packet_822_health[2] = 2.0f;
                packet_822_health[3] = 0.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    822, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(packet_822_health), 4);
                packet_822_health[2] = 3.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    822, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(packet_822_health), 4);
                --_root_state.active;
                return;
            }
            if (_root_state.frame_index == 0) {
                reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.85f));
                if (reinterpret_cast<float *>(spawn_params)[1] < 0.5f)
                    reinterpret_cast<float *>(spawn_params)[1] = 0.5f;
                if (_root_state.sequence_time >= 15)
                    _root_state.remaining_hits = 0;
                if (_root_state.sequence_time >= reinterpret_cast<float *>(spawn_params)[3]) {
                    reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    next_sequence_frame();
                    _root_state.remaining_hits = 1;
                    _root_state.collision_result = 0;
                    reinterpret_cast<float *>(spawn_params)[1] = 5.0f;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->turn_heading_toward_related(0.0f, 360.0f, 100.0f);
                    const float heading = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) - 15.0 + reinterpret_cast<float *>(spawn_params)[0]);
                    reinterpret_cast<float *>(spawn_params)[0] = heading;
                    sprite_state.rotation_z = heading;
                    float copied[4] = {heading, 0.0f, 1.0f, 0.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_parented_related_object(
                        822, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), -1,
                        reinterpret_cast<const unsigned *>(copied), 4);
                    return;
                }
                reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                    set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            }
            if (_root_state.frame_index == 1) {
                if (_root_state.frame_timer == 0)
                    _root_state.replace_secondary_animation(992, 10.0f, 10, 1, 2);
                if (_root_state.collision_result != 0) {
                    packet_822_phase[0] = 0.0f;
                    packet_822_phase[1] = 0.0f;
                    packet_822_phase[2] = 2.0f;
                    packet_822_phase[3] = 0.0f;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        822, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(packet_822_phase), 4);
                    packet_822_phase[2] = 3.0f;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        822, sprite_state.position_x, sprite_state.position_y,
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(packet_822_phase), 4);
                    --_root_state.active;
                    return;
                }
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->turn_heading_toward_related(0.0f, 0.1f, 100.0f);
                sprite_state.rotation_z = reinterpret_cast<float *>(spawn_params)[0];
                reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] + 1.5);
                reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                    set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
                if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y < -400.0 || sprite_state.position_y > 1080.0)
                    {
            --_root_state.active;
            return;
        }
            }
            break;
        case 1:
            if (!_root_state.parent_object)
                {
            --_root_state.active;
            return;
        }
            sprite_state.position_x = _root_state.parent_object->position_x;
            sprite_state.position_y = _root_state.parent_object->position_y;
            sprite_state.rotation_z = _root_state.parent_object->rotation_z;
            sprite_state.scale_x = static_cast<float>(lookup_orientation_sine_quantized_abs(
                static_cast<float>(_root_state.sequence_time * 10.0)) * static_cast<double>(0.1f) + 1.0);
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha <= 205)
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha + 50);
            else
                _root_state.color_alpha = 255;
            break;
        case 2:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x - static_cast<double>(0.05f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha >= 20) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 20);
                _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 20);
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 20);
            } else {
                --_root_state.active;
                return;
            }
            break;
        case 3:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.2f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha >= 20) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 20);
                _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 20);
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 20);
            } else {
                --_root_state.active;
                return;
            }
            break;
        case 4:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = sprite_state.scale_x;
            sprite_state.rotation_z += this->work_float_0;
            if (_root_state.frame_timer == 0) {
                // Target publishes the last packet word after the first RNG call.
                float copied[4];
                copied[0] = 0.0f;
                copied[1] = 0.0f;
                copied[2] = static_cast<unsigned int>(selector_random_roll(100)) < 50u ? 5.0f : 6.0f;
                copied[3] = 0.0f;
                const double origin_y = sprite_state.position_y + 100.0;
                const double origin_x = sprite_state.position_x + 100.0;
                // Actual arguments retain VC8's metadata/direction/Y/X preparation order.
                _root_state.spawn_unparented_related_object(
                    822,
                    static_cast<float>(origin_x - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))),
                    static_cast<float>(origin_y - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))),
                    static_cast<char>(1 - 2 * (static_cast<unsigned int>(selector_random_roll(100)) > 50u)),
                    1, copied, 4);
            }
            if (this->work_float_0 > 0.0f) {
                this->work_float_0 = static_cast<float>(this->work_float_0 - static_cast<double>(0.1f));
                if (this->work_float_0 < static_cast<double>(0.1f))
                    this->work_float_0 = 0.1f;
            }
            if (this->work_float_0 < 0.0f) {
                this->work_float_0 = static_cast<float>(this->work_float_0 + static_cast<double>(0.1f));
                if (this->work_float_0 > static_cast<double>(-0.1f))
                    this->work_float_0 = -0.1f;
            }
            if (_root_state.channel_112 < 15) {
                --_root_state.active;
                return;
            }
            _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 15);
            _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 15);
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
            sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y + static_cast<double>(0.1f));
            break;
        case 5: case 6:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * static_cast<double>(0.99f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.005f));
            if (_root_state.color_alpha < 4)
                {
            --_root_state.active;
            return;
        }
            _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 4);
            _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 4);
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 4);
            sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y - static_cast<double>(0.1f));
            if (sprite_state.motion_0f0.velocity_x < 1.0f)
                sprite_state.motion_0f0.velocity_y = 1.0f;
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
            --_root_state.active;
        return;
    }

    case 825: {
        if (_root_state.sequence_index == 0) {
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 560 &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 561 &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 565 &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 566 &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 614) {
                --_root_state.active;
                return;
            }
            sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0xec);
            sprite_state.position_y = *reinterpret_cast<float *>(_root_state.owner_character + 0xf0);
        }
        if (_root_state.sequence_index == 1 &&
                *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 614 &&
                *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 565 &&
                *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 566) {
            --_root_state.active;
            return;
        }
        if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 560 &&
                *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 561 &&
                *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 565 &&
                *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 566 &&
                *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 614)
            return;
        if (*reinterpret_cast<short *>(_root_state.owner_character + 0x186) != 0)
            return;
        if (_root_state.sequence_index == 1) {
            sprite_state.rotation_z = reinterpret_cast<float *>(spawn_params)[0];
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], 35.0f);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * static_cast<double>(0.85f));
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 1)
                --_root_state.active;
            return;
        }
    }

    case 848:
        switch (_root_state.sequence_index) {
        case 1:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.025f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 302) // TRANSITIONAL (docs/REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md): separate test gives 848 the target tail-merge host
                {
            --_root_state.active;
            return;
        }
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x140) == 0)
                {
            --_root_state.active;
            return;
        }
            break;
        case 3:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 6.0);
            if (_root_state.work_short_0 == 0) {
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->position_relative_to_owner_offsets(150, 65);
                if (_root_state.sequence_time % 3 == 0) {
                    float copied[3] = {sprite_state.rotation_z, 0.0f, 4.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        848, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 306) {
                    _root_state.work_short_0 = 1;
                    return;
                }
                if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13e) == 0 &&
                        *reinterpret_cast<short *>(_root_state.owner_character + 0x140) == 0) {
                    _root_state.work_short_0 = 1;
                    return;
                }
                if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13e) == 2) {
                    _root_state.work_short_0 = 1;
                    return;
                }
            } else {
                if (_root_state.color_alpha >= 20) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 20);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            break;
        case 4:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z - 5.0);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.05f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha >= 20) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 20);
            } else {
                --_root_state.active;
                return;
            }
            break;
        case 5:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 308)
                {
            --_root_state.active;
            return;
        }
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->position_relative_to_owner_offsets(0, 0);
            break;
        }
        if (*reinterpret_cast<short *>(_root_state.owner_character + 0x186) != 0)
            return;
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            {
            --_root_state.active;
            return;
        }
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2) {
            --_root_state.active;
            return;
        }
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 6) {
            --_root_state.active;
            return;
        }
        return;

    case 850:
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        if (_root_state.collision_result == 6) {
            _root_state.collision_result = 0;
            _root_state.remaining_hits = 1;
        }
        if (_root_state.collision_result != 0 && _root_state.frame_index < 2) {
            publish_battle_layout_scalar(2.0f);
            _root_state.frame_timer = 0;
            _root_state.frame_index = 2;
            sprite_state.rotation_x = 0.0f;
            sprite_state.rotation_y = 0.0f;
            sprite_state.rotation_z = 0.0f;
            sprite_state.scale_x = 4.0f;
            sprite_state.scale_y = 4.0f;
            float copied[3] = {0.0f, 0.0f, static_cast<float>(_root_state.sequence_index)};
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                860, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                reinterpret_cast<const unsigned *>(copied), 3);
            for (int remaining = 4; remaining != 0; --remaining) {
                copied[0] = static_cast<float>(mt19937_next_u32() % 360u);
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    861, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
            }
            return;
        }
        if (_root_state.frame_index == 0) {
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->turn_heading_toward_related(
                0.0f, static_cast<float>(this->work_float_0 + 1.0), 100.0f);
            this->work_float_0 = static_cast<float>(this->work_float_0 + static_cast<double>(0.05f));
            if (this->work_float_0 >= 2.5f)
                this->work_float_0 = 2.5f;
            _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 + 15);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            if (sprite_state.scale_x > 1.0f) {
                sprite_state.scale_x = 1.0f;
                sprite_state.scale_y = 1.0f;
                _root_state.replace_secondary_animation(
                    993 - _root_state.sequence_index, 40.0f, 15, 1, 2);
            }
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], static_cast<float>(_root_state.work_short_1 * static_cast<double>(0.01f)));
        }
        if (_root_state.frame_index == 1) {
            _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 + 75);
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->turn_heading_toward_related(0.0f, 2.0f, 100.0f);
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], static_cast<float>(_root_state.work_short_1 * static_cast<double>(0.01f)));
        }
        if (_root_state.frame_index == 2) {
            sprite_state.motion_0f0.velocity_x = 0.0f;
            sprite_state.motion_0f0.velocity_y = 0.0f;
            _root_state.work_short_1 = 0;
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x - static_cast<double>(0.2f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y - static_cast<double>(0.2f));
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            if (sprite_state.scale_x < 0.0f) {
                --_root_state.active;
                return;
            }
        }
        reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
            set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], static_cast<float>(_root_state.work_short_1 * static_cast<double>(0.01f)));
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
        if (sprite_state.position_x > 1480.0 || sprite_state.position_x < -200.0 || sprite_state.position_y > 1580.0 || sprite_state.position_y < -640.0)
            {
            --_root_state.active;
            return;
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 851:
        if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 604) {
            sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0xec);
            sprite_state.position_y = *reinterpret_cast<float *>(_root_state.owner_character + 0xf0);
        }
        if (_root_state.collision_result != 0) {
            _root_state.work_short_0 = static_cast<short>(_root_state.work_short_0 + 1);
            if (_root_state.work_short_0 > 2) {
                _root_state.work_short_0 = 0;
                _root_state.collision_result = 0;
            }
        }
        if (_root_state.sequence_index == 1) {
            if (_root_state.sequence_time == 60) {
                float copied = 2.0f;
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->spawn_owned_object_via_manager(
                    851, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<int>(&copied), 1);
            }
            if (_root_state.sequence_time > 60) {
                _root_state.remaining_hits = 0;
                _root_state.work_short_2 = static_cast<short>(_root_state.work_short_2 + 4);
                if (_root_state.work_short_2 > 90)
                    {
            --_root_state.active;
            return;
        }
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * 0.75);
            }
        }
        if (_root_state.sequence_index == 2) {
            sprite_state.scale_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.05f) + sprite_state.scale_x);
            sprite_state.scale_y = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.05f) + sprite_state.scale_y);
            if (_root_state.color_alpha > 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            } else {
                --_root_state.active;
                return;
            }
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 852:
        if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 609) {
            sprite_state.position_x = static_cast<float>(sprite_state.facing * 228 + *reinterpret_cast<float *>(_root_state.owner_character + 0xec));
            sprite_state.position_y = static_cast<float>(*reinterpret_cast<float *>(_root_state.owner_character + 0xf0) + 93.0);
        }
        if (_root_state.sequence_index < 2) {
            if ((*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 609 &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13e) > 1) ||
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 609 ||
                    _root_state.remaining_hits == 0) {
                *reinterpret_cast<short *>(_root_state.owner_character + 0x738) = 1;
                sprite_state.scale_x = 3.0f;
                sprite_state.scale_y = 3.0f;
                select_sequence(2);
                return;
            }
            if (_root_state.sequence_time % 10 == 0) {
                float copied[3] = {0.0f, 0.0f, 3.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    852, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
            }
        }
        sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z - 2.0);
        if (_root_state.collision_result == 6) {
            _root_state.remaining_hits = static_cast<unsigned char>(_root_state.remaining_hits + 1);
            _root_state.collision_result = 0;
        }
        if (_root_state.collision_result != 0) {
            _root_state.work_short_0 = static_cast<short>(_root_state.work_short_0 + 1);
            if (_root_state.work_short_0 > 5) {
                _root_state.work_short_0 = 0;
                _root_state.collision_result = 0;
            }
        }
        if (_root_state.sequence_index == 2) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * static_cast<double>(0.8f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * static_cast<double>(0.8f));
            if (_root_state.color_alpha < 15)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
        }
        if (_root_state.sequence_index == 3) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            if (_root_state.color_alpha >= 20) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 20);
            } else {
                --_root_state.active;
                return;
            }
        }
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 3)
            {
            --_root_state.active;
            return;
        }
        return;

    case 853:
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
        if (_root_state.frame_timer == 0 && _root_state.frame_index == 1) {
            _root_state.collision_result = 0;
            _root_state.replace_secondary_animation(
                993 - _root_state.sequence_index, 40.0f, 15, 1, 2);
        }
        if (_root_state.collision_result != 0 && _root_state.frame_index < 2) {
            publish_battle_layout_scalar(2.0f);
            _root_state.frame_timer = 0;
            _root_state.frame_index = 2;
            sprite_state.rotation_x = 0.0f;
            sprite_state.rotation_y = 0.0f;
            sprite_state.rotation_z = 0.0f;
            sprite_state.scale_x = 4.0f;
            sprite_state.scale_y = 4.0f;
            float copied[3] = {0.0f, 0.0f, static_cast<float>(_root_state.sequence_index)};
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                860, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                reinterpret_cast<const unsigned *>(copied), 3);
            for (int remaining = 4; remaining != 0; --remaining) {
                copied[0] = static_cast<float>(mt19937_next_u32() % 360u);
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    861, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
            }
            return;
        }
        if (_root_state.frame_index == 0) {
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->turn_heading_toward_related(0.0f, 2.0f, 100.0f);
            _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 - 50);
            if (_root_state.work_short_1 < 0) {
                _root_state.work_short_1 = 0;
                _root_state.frame_index = 1;
                _root_state.frame_timer = 0;
                sprite_state.scale_x = 1.5f;
                sprite_state.scale_y = 1.5f;
                return;
            }
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            if (sprite_state.scale_x > 1.5f) {
                sprite_state.scale_x = 1.5f;
                sprite_state.scale_y = 1.5f;
            }
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], static_cast<float>(_root_state.work_short_1 * static_cast<double>(0.01f)));
        }
        if (_root_state.frame_index == 1) {
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->turn_heading_toward_related(0.0f, 4.5f, 100.0f);
            _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 + 75);
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], static_cast<float>(_root_state.work_short_1 * static_cast<double>(0.01f)));
        }
        if (_root_state.frame_index == 2) {
            sprite_state.motion_0f0.velocity_x = 0.0f;
            sprite_state.motion_0f0.velocity_y = 0.0f;
            _root_state.work_short_1 = 0;
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x - static_cast<double>(0.2f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y - static_cast<double>(0.2f));
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            if (sprite_state.scale_x < 0.0f) {
                --_root_state.active;
                return;
            }
        }
        reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
            set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], static_cast<float>(_root_state.work_short_1 * static_cast<double>(0.01f)));
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
        if (sprite_state.position_x > 1680.0 || sprite_state.position_x < -400.0 || sprite_state.position_y > 1480.0 || sprite_state.position_y < -520.0)
            {
            --_root_state.active;
            return;
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 854:
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        if (_root_state.collision_result == 6) {
            _root_state.collision_result = 0;
            _root_state.remaining_hits = 1;
        }
        if (_root_state.collision_result != 0 && _root_state.frame_index < 2) {
            publish_battle_layout_scalar(2.0f);
            _root_state.frame_timer = 0;
            _root_state.frame_index = 2;
            sprite_state.rotation_x = 0.0f;
            sprite_state.rotation_y = 0.0f;
            sprite_state.rotation_z = 0.0f;
            sprite_state.scale_x = 4.0f;
            sprite_state.scale_y = 4.0f;
            return;
        }
        if (_root_state.frame_index == 0) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.1f));
            if (sprite_state.scale_x > 1.0f) {
                sprite_state.scale_x = 1.0f;
                sprite_state.scale_y = 1.0f;
                _root_state.frame_timer = 0;
                _root_state.frame_index = 1;
                _root_state.replace_secondary_animation(
                    993 - _root_state.sequence_index, 40.0f, 15, 1, 2);
            }
        }
        if (_root_state.frame_index < 2) {
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->turn_heading_toward_related(0.0f, 0.25f, 50.0f);
            _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 + 50);
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], static_cast<float>(_root_state.work_short_1 * static_cast<double>(0.01f) + 10.0));
        }
        if (_root_state.frame_index == 2) {
            sprite_state.motion_0f0.velocity_x = 0.0f;
            sprite_state.motion_0f0.velocity_y = 0.0f;
            _root_state.work_short_1 = 0;
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x - static_cast<double>(0.2f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y - static_cast<double>(0.2f));
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            if (sprite_state.scale_x < 0.0f) {
                --_root_state.active;
                return;
            }
        }
        reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
            set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], static_cast<float>(_root_state.work_short_1 * static_cast<double>(0.01f)));
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
        if (sprite_state.position_x > 1480.0 || sprite_state.position_x < -200.0 || sprite_state.position_y > 1280.0 || sprite_state.position_y < -320.0)
            {
            --_root_state.active;
            return;
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 855:
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        if (_root_state.collision_result == 6)
            _root_state.collision_result = 0;
        _root_state.work_short_3 = static_cast<short>(_root_state.work_short_3 + 5);
        if (_root_state.work_short_3 > 90)
            _root_state.work_short_3 = 90;
        sprite_state.scale_y = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(_root_state.work_short_3)));
        sprite_state.scale_x = static_cast<float>(4.0 - lookup_orientation_sine_quantized_abs(static_cast<float>(_root_state.work_short_3)) * 3.0);
        if (_root_state.work_short_0 == 0) {
            sprite_state.motion_0f0.velocity_x = 1.5f;
            sprite_state.motion_0f0.velocity_y = 0.0f;
            if (_root_state.sequence_time > 10) {
                sprite_state.scale_x = 1.0f;
                sprite_state.scale_y = sprite_state.scale_x;
                _root_state.work_short_2 = 0;
                _root_state.work_short_1 = 0;
                _root_state.work_short_0 = 1;
            }
        }
        if (_root_state.work_short_0 == 1) {
            _root_state.remaining_hits = 1;
            if (_root_state.collision_result == 6)
                _root_state.collision_result = 0;
            if (_root_state.collision_result != 0) {
                _root_state.work_short_2 = static_cast<short>(_root_state.work_short_2 + 1);
                if (_root_state.work_short_2 > 10) {
                    _root_state.work_short_2 = 0;
                    _root_state.collision_result = 0;
                }
            }
            _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 + 1);
            if (_root_state.work_short_1 > 300)
                _root_state.work_short_0 = 2;
        }
        if (_root_state.work_short_0 == 2) {
            _root_state.remaining_hits = 0;
            if (_root_state.color_alpha < 8)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 8);
            _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 8);
            _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 8);
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (sprite_state.position_x > 1480.0 || sprite_state.position_x < -200.0 || sprite_state.position_y > 1280.0 || sprite_state.position_y < -320.0) {
            --_root_state.active;
            return;
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 856:
        if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 606) {
            sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0xec);
            sprite_state.position_y = *reinterpret_cast<float *>(_root_state.owner_character + 0xf0);
        }
        if (_root_state.collision_result != 0) {
            _root_state.work_short_0 = static_cast<short>(_root_state.work_short_0 + 1);
            if (_root_state.work_short_0 > 2) {
                _root_state.work_short_0 = 0;
                _root_state.collision_result = 0;
            }
        }
        if (_root_state.sequence_index == 1) {
            if (_root_state.sequence_time == 120 || (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 606 && _root_state.sequence_time <= 119)) {
                _root_state.sequence_time = 121;
                float copied = 2.0f;
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->spawn_owned_object_via_manager(
                    856, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<int>(&copied), 1);
            }
            if (_root_state.sequence_time > 120) {
                _root_state.remaining_hits = 0;
                _root_state.work_short_2 = static_cast<short>(_root_state.work_short_2 + 4);
                if (_root_state.work_short_2 > 90)
                    {
            --_root_state.active;
            return;
        }
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * 0.75);
            }
        }
        if (_root_state.sequence_index == 2) {
            sprite_state.scale_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.05f) + sprite_state.scale_x);
            sprite_state.scale_y = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.05f) + sprite_state.scale_y);
            if (_root_state.color_alpha > 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            } else {
                --_root_state.active;
                return;
            }
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 858:
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        if (_root_state.collision_result == 6) {
            _root_state.collision_result = 0;
            _root_state.remaining_hits = static_cast<unsigned char>(_root_state.remaining_hits + 1);
        }
        if (_root_state.collision_result == 4 && static_cast<signed char>(_root_state.remaining_hits) > 0)
            _root_state.collision_result = 0;
        if (_root_state.sequence_index == 0) {
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0)
                reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                    set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], 15.0f);
            sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y - 0.5);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                _root_state.work_short_0 = static_cast<short>(_root_state.work_short_0 + 1);
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->release_secondary_animation_renderer();
                sprite_state.motion_0f0.velocity_y = -sprite_state.motion_0f0.velocity_y;
                if (sprite_state.motion_0f0.velocity_y > 17.5f)
                    sprite_state.motion_0f0.velocity_y = 17.5f;
                _root_state.collision_result = 0;
                if (_root_state.work_short_0 >= 2 && _root_state.frame_index == 0) {
                    set_sequence_frame(1);
                    _root_state.remaining_hits = 0;
                    _root_state.sequence_time = 0;
                    return;
                }
                _root_state.replace_secondary_animation(992, 60.0f, 20, 1, 2);
            }
            if ((sprite_state.position_x > 1260.0f && sprite_state.facing == 1) || (sprite_state.position_x < 20.0f && sprite_state.facing == -1)) {
                sprite_state.facing = static_cast<signed char>(-sprite_state.facing);
                _root_state.collision_result = 0;
            }
            if (_root_state.frame_index == 0 && _root_state.remaining_hits == 0) {
                next_sequence_frame();
                _root_state.sequence_time = 0;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->release_secondary_animation_renderer();
            }
            if (_root_state.frame_index == 1 && _root_state.sequence_time >= 30) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x - static_cast<double>(0.1f));
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y - static_cast<double>(0.1f));
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                if (sprite_state.scale_x < 0.0f)
                    {
            --_root_state.active;
            return;
        }
            }
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
        }
        if (_root_state.sequence_index == 1) {
            if (_root_state.color_alpha < 12)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 12);
            _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 12);
            _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 12);
        }
        if (_root_state.sequence_index == 2) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.25);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + 0.25);
            if (_root_state.color_alpha >= 20) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 20);
            } else {
                --_root_state.active;
                return;
            }
            _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 20);
            _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 20);
        }
        if (sprite_state.position_x > 1480.0 || sprite_state.position_x < -200.0 || sprite_state.position_y > 1280.0 || sprite_state.position_y < -320.0)
            {
            --_root_state.active;
            return;
        }
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_index == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 1)
            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->release_secondary_animation_renderer();
        return;

    case 859:
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 &&
                _root_state.sequence_index == 0) {
            _root_state.remaining_hits = 99;
            _root_state.work_short_0 = 0;
        }
        if (_root_state.sequence_index == 0) {
            sprite_state.motion_0f0.velocity_x = 0.0f;
            sprite_state.motion_0f0.velocity_y = 0.0f;
        }
        if (_root_state.sequence_index == 1)
            sprite_state.motion_0f0.velocity_x = static_cast<float>(sprite_state.motion_0f0.velocity_x + static_cast<double>(0.05f));
        if (_root_state.collision_result == 6) {
            ++_root_state.remaining_hits;
            _root_state.collision_result = 0;
        }
        if (_root_state.collision_result != 0) {
            ++_root_state.work_short_0;
            if (_root_state.work_short_0 > 5) {
                _root_state.work_short_0 = 0;
                _root_state.collision_result = 0;
            }
        }
        sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z - 1.0);
        sprite_state.position_x = static_cast<float>(static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x + sprite_state.position_x);
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (sprite_state.position_x > 1680.0 || sprite_state.position_x < -400.0)
            {
            --_root_state.active;
            return;
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 860: {
        const double pulse = lookup_orientation_sine_quantized_abs(
            static_cast<float>(_root_state.sequence_time * 6));
        sprite_state.scale_x = static_cast<float>(pulse * 2.0 + 1.0);
        sprite_state.scale_y = sprite_state.scale_x;
        if (_root_state.color_alpha < 25)
            {
            --_root_state.active;
            return;
        }
        _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 25);
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 1)
                --_root_state.active;
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
                --_root_state.active;
            return;
        }
    }
    case 861: {
        const float *const parameters = reinterpret_cast<float *>(spawn_params);
        sprite_state.rotation_z = parameters[0];
        reinterpret_cast<CharacterObjectRuntime *>(
            reinterpret_cast<unsigned char *>(this) + 4)->set_oriented_components_f0_f4(
                parameters[0], parameters[1]);
        sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
        sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * static_cast<double>(0.8f));
        if (_root_state.color_alpha < 10)
            {
            --_root_state.active;
            return;
        }
        _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
        sprite_state.position_x = static_cast<float>(static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x + sprite_state.position_x);
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 1)
                --_root_state.active;
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 2)
                --_root_state.active;
            return;
        }
    }
    case 866:
        if (_root_state.collision_result != 0) {
            _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 + 1);
            if (_root_state.work_short_1 > 15) {
                _root_state.work_short_1 = 0;
                _root_state.collision_result = 0;
            }
        }
        if (_root_state.sequence_index <= 1) {
            switch (_root_state.work_short_0) {
            case 0: {
                const unsigned char *const owner = _root_state.owner_character;
                if (*reinterpret_cast<const short *>(owner + 0x13c) == 616) {
                    if (*reinterpret_cast<const short *>(owner + 0x13e) <= 2) {
                        sprite_state.position_x = *reinterpret_cast<const float *>(owner + 0xec);
                    } else if (*reinterpret_cast<const short *>(owner + 0x13e) >= 3 && *reinterpret_cast<const short *>(owner + 0x13e) <= 5) {
                        if (*reinterpret_cast<const short *>(owner + 0x13e) == 3 && *reinterpret_cast<const short *>(owner + 0x140) == 1 &&
                                *reinterpret_cast<const short *>(owner + 0x142) == 0) {
                            sprite_state.scale_x = 1.05f;
                            sprite_state.scale_y = 0.95f;
                        }
                        if (sprite_state.scale_x > 1.0f)
                            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x - static_cast<double>(0.005f));
                        if (sprite_state.scale_y < 1.0f)
                            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + static_cast<double>(0.005f));
                        if (*reinterpret_cast<const short *>(owner + 0x13e) == 5) {
                            if (_root_state.work_short_2 % 30 == 0) {
                                float copied[3];
                                copied[2] = 2.0f;
                                for (float beam = 0.0f; beam < 8.0f; beam += 1.0f) {
                                    copied[0] = static_cast<float>(beam * 45.0);
                                    copied[1] = 30.0f;
                                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                                        866, sprite_state.position_x, stage_surface_height_at_x(reinterpret_cast<Fighter *>(this)),
                                        static_cast<unsigned char>(sprite_state.facing), 1,
                                        reinterpret_cast<const unsigned *>(copied), 3);
                                }
                            }
                            _root_state.remaining_hits = 99;
                            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 2.0);
                        }
                        sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0xec);
                        sprite_state.position_y = static_cast<float>(*reinterpret_cast<float *>(_root_state.owner_character + 0xf0) - 150.0);
                        _root_state.work_short_2 = static_cast<short>(_root_state.work_short_2 + 1);
                    } else {
                        _root_state.work_short_0 = 1;
                        _root_state.remaining_hits = 0;
                    }
                } else {
                    _root_state.work_short_0 = 1;
                    _root_state.remaining_hits = 0;
                }
                break;
            }
            case 1:
                if (_root_state.color_alpha < 10)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 10);
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                break;
            }
        }
        if (_root_state.sequence_index == 2) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.01f));
            sprite_state.scale_y = sprite_state.scale_x;
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] - 1.5);
            if (reinterpret_cast<float *>(spawn_params)[1] < 0.5f)
                reinterpret_cast<float *>(spawn_params)[1] = 0.5f;
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y = static_cast<float>(sprite_state.motion_0f0.velocity_y * static_cast<double>(0.2f) + sprite_state.position_y);
            if (_root_state.color_alpha < 5)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 5);
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 869: {
        float packet_869_sequence[3];
        float packet_869_owner[3];
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        switch (_root_state.sequence_index) {
        case 0:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 669) {
                this->work_float_3 = static_cast<float>(this->work_float_3 - 0.5);
                if (this->work_float_3 <= -15.0)
                    this->work_float_3 = -15.0f;
                reinterpret_cast<float *>(spawn_params)[0] =
                    reinterpret_cast<float *>(spawn_params)[0] + this->work_float_3;
                this->work_float_0 = static_cast<float>(this->work_float_0 + static_cast<double>(0.05f));
                if (this->work_float_0 >= 1.0f)
                    this->work_float_0 = 1.0f;
                sprite_state.rotation_z = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(_root_state.sequence_time * 4.0)) * this->work_float_1);
                sprite_state.position_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(-reinterpret_cast<float *>(spawn_params)[0]) * reinterpret_cast<float *>(spawn_params)[1] +
                    *reinterpret_cast<float *>(_root_state.owner_character + 0xec));
                sprite_state.position_y = static_cast<float>(lookup_orientation_sine_quantized_abs(-reinterpret_cast<float *>(spawn_params)[0]) * reinterpret_cast<float *>(spawn_params)[1] * this->work_float_0 +
                    (*reinterpret_cast<float *>(_root_state.owner_character + 0xf0) + 100.0));
                if (*reinterpret_cast<short *>(_root_state.owner_character + 0x13e) >= 2) {
                    packet_869_sequence[0] = 0.0f;
                    packet_869_sequence[1] = 0.0f;
                    packet_869_sequence[2] = 2.0f;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        869, sprite_state.position_x, sprite_state.position_y,
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(packet_869_sequence), 3);
                    --_root_state.active;
                    return;
                }
            } else {
                this->work_float_3 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(_root_state.sequence_time)) * 10.0);
                reinterpret_cast<float *>(spawn_params)[0] =
                    reinterpret_cast<float *>(spawn_params)[0] + this->work_float_3;
                sprite_state.rotation_z = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(_root_state.sequence_time * 4.0)) * this->work_float_1);
                sprite_state.position_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(-reinterpret_cast<float *>(spawn_params)[0]) * reinterpret_cast<float *>(spawn_params)[1] +
                    *reinterpret_cast<float *>(_root_state.owner_character + 0xec));
                sprite_state.position_y = static_cast<float>(lookup_orientation_sine_quantized_abs(-reinterpret_cast<float *>(spawn_params)[0]) * reinterpret_cast<float *>(spawn_params)[1] * this->work_float_0 +
                    (*reinterpret_cast<float *>(_root_state.owner_character + 0xf0) + 100.0));
                if (lookup_orientation_sine_quantized_abs(reinterpret_cast<float *>(spawn_params)[0]) < 0.0)
                    _root_state.draw_layer = -1;
                else
                    _root_state.draw_layer = 1;
                reinterpret_cast<float *>(spawn_params)[1] += this->work_float_2;
                this->work_float_2 = static_cast<float>(this->work_float_2 - static_cast<double>(0.4f));
                if (this->work_float_2 < 0.0f)
                    this->work_float_2 = 0.0f;
            }
            if (_root_state.work_short_0 == 0 && *reinterpret_cast<short *>(_root_state.owner_character + 0x7ca) > reinterpret_cast<float *>(spawn_params)[3]) {
                _root_state.work_short_0 = 1;
                float copied[3] = {0.0f, 0.0f, 1.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_parented_related_object(
                    869, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                copied[2] = 2.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    869, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(23);
            }
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x7c8) <= 0 &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) != 669) {
                packet_869_owner[0] = 0.0f;
                packet_869_owner[1] = 0.0f;
                packet_869_owner[2] = 2.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    869, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(packet_869_owner), 3);
                --_root_state.active;
                return;
            }
            break;
        case 1:
            if (!_root_state.parent_object)
                {
            --_root_state.active;
            return;
        }
            sprite_state.position_x = _root_state.parent_object->position_x;
            sprite_state.position_y = _root_state.parent_object->position_y;
            _root_state.color_alpha = static_cast<unsigned char>(lookup_orientation_sine_quantized_abs(
                static_cast<float>(_root_state.parent_object->sequence_time * 3.0)) * 127.0 + 127.0);
            _root_state.channel_112 = static_cast<unsigned char>(lookup_orientation_sine_quantized_abs(
                static_cast<float>(_root_state.parent_object->sequence_time * 3.0)) * 127.0 + 127.0);
            _root_state.channel_111 = static_cast<unsigned char>(lookup_orientation_sine_quantized_abs(
                static_cast<float>(_root_state.parent_object->sequence_time * 3.0)) * 127.0 + 127.0);
            break;
        case 2:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.15f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha < 15)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
            _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 15);
            _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 15);
            break;
        case 3:
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
            sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
            if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y > 1000.0 || sprite_state.position_y < -200.0) {
                --_root_state.active;
                return;
            }
            break;
        case 4:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.5);
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha >= 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            } else {
                --_root_state.active;
                return;
            }
            break;
        case 5:
            sprite_state.rotation_z += this->work_float_0;
            this->work_float_0 = static_cast<float>(this->work_float_0 * static_cast<double>(0.95f));
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.15f));
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * static_cast<double>(0.97f));
            if (_root_state.sequence_time < 15 || _root_state.color_alpha < 15)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 15);
            break;
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    }

    case 900: {
        float dead_sequence_zero[3];
        float completed_sequence_zero[4];
        float dead_sequence_one[3];
        switch (_root_state.sequence_index) {
        case 0:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0) {
                dead_sequence_zero[0] = 0.0f;
                dead_sequence_zero[1] = 0.0f;
                dead_sequence_zero[2] = 2.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    900, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(dead_sequence_zero), 3);
                --_root_state.active;
                return;
            }
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_phase_counter_conditional(0);
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            if (_root_state.sequence_time >= 40) {
                completed_sequence_zero[0] = reinterpret_cast<float *>(spawn_params)[0];
                completed_sequence_zero[1] = 0.0f;
                completed_sequence_zero[2] = 3.0f;
                const int match_identifier = g_battle_difficulty;
                if (match_identifier == 3)
                    completed_sequence_zero[3] = 50.0f;
                else if (match_identifier == 2)
                    completed_sequence_zero[3] = 25.0f;
                else if (match_identifier == 1)
                    completed_sequence_zero[3] = 15.0f;
                else if (match_identifier == 0)
                    completed_sequence_zero[3] = 8.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    900, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(completed_sequence_zero), 4);
                --_root_state.active;
                return;
            }
            break;
        case 1:
            if (_root_state.collision_result != 0 || *reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0) {
                dead_sequence_one[0] = 0.0f;
                dead_sequence_one[1] = 0.0f;
                dead_sequence_one[2] = 2.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    900, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(dead_sequence_one), 3);
                --_root_state.active;
                return;
            }
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] + static_cast<double>(0.4f));
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y < -200.0 || sprite_state.position_y > 900.0)
                {
            --_root_state.active;
            return;
        }
            break;
        case 2:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * static_cast<double>(0.9f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.sequence_time >= 5) {
                if (_root_state.color_alpha < 10)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                _root_state.channel_110 = static_cast<unsigned char>(_root_state.channel_110 - 10);
            }
            break;
        case 3:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0)
                {
            --_root_state.active;
            return;
        }
            if (_root_state.sequence_time % 6 == 0) {
                float copied[3] = {reinterpret_cast<float *>(spawn_params)[0], 0.0f, 1.0f};
                const float radius = static_cast<float>(this->work_float_0 * 40.0);
                if (this->work_float_0 == 0.0f) {
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        900, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                } else {
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        900, static_cast<float>(lookup_orientation_cosine_quantized_abs(
                            static_cast<float>(90.0 - copied[0])) * radius * static_cast<float>(sprite_state.facing) + sprite_state.position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(
                            static_cast<float>(90.0 - copied[0])) * radius + sprite_state.position_y),
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        900, static_cast<float>(lookup_orientation_cosine_quantized_abs(
                            static_cast<float>(-copied[0] - 90.0)) * radius * static_cast<float>(sprite_state.facing) + sprite_state.position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(
                            static_cast<float>(-copied[0] - 90.0)) * radius + sprite_state.position_y),
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                this->work_float_0 = static_cast<float>(this->work_float_0 + 1.0);
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(0);
            }
            if (this->work_float_0 >= reinterpret_cast<float *>(spawn_params)[3])
                {
            --_root_state.active;
            return;
        }
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    }

    case 901: {
        switch (_root_state.sequence_index) {
        case 0: {
            float *params = reinterpret_cast<float *>(spawn_params);
            params[0] = static_cast<float>(params[0] + 3.0);
            params[1] += this->work_float_0;
            this->work_float_0 = static_cast<float>(this->work_float_0 * static_cast<double>(0.9f));
            if (lookup_orientation_sine_quantized_abs(-params[0]) > 0.0)
                _root_state.draw_layer = -1;
            else
                _root_state.draw_layer = 1;
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0 || _root_state.health <= -1500) {
                float copied[3] = {0.0f, 0.0f, 4.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                copied[1] = 0.75f;
                copied[2] = 3.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                for (int particle = 0; particle < 8; ++particle) {
                    copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(20))) + 5.0);
                    copied[2] = 5.0f;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                --_root_state.active;
                return;
            }
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 2.0);
            sprite_state.position_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(-reinterpret_cast<float *>(spawn_params)[0]) *
                reinterpret_cast<float *>(spawn_params)[1] * static_cast<float>(sprite_state.facing) + *reinterpret_cast<float *>(_root_state.owner_character + 0xec));
            sprite_state.position_y = static_cast<float>(lookup_orientation_sine_quantized_abs(-reinterpret_cast<float *>(spawn_params)[0]) *
                reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.2f) + (*reinterpret_cast<float *>(_root_state.owner_character + 0xf0) + 100.0));
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x730) == 1) {
                float copied[4];
                copied[0] = 0.0f;
                copied[1] = 0.75f;
                copied[2] = 3.0f;
                copied[3] = 0.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                copied[0] = reinterpret_cast<float *>(spawn_params)[0];
                copied[1] = static_cast<float>(_root_state.health * 0.25);
                copied[2] = 1.0f;
                copied[3] = reinterpret_cast<float *>(spawn_params)[3];
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 4);
                --_root_state.active;
                return;
            }
            break;
        }
        case 1: {
            if (_root_state.collision_result == 6) {
                _root_state.remaining_hits = static_cast<unsigned char>(_root_state.remaining_hits + 1);
                _root_state.collision_result = 0;
                _root_state.health = static_cast<short>(_root_state.health - 20);
            }
            const float intensity = static_cast<float>((_root_state.health + 1000) / 1000.0);
            const unsigned char color = static_cast<unsigned char>(static_cast<int>(intensity * 255.0));
            _root_state.channel_111 = color;
            _root_state.channel_110 = color;
            if (_root_state.collision_result != 0 && _root_state.work_short_1 == 0) {
                _root_state.work_short_1 = 1;
                _root_state.health = static_cast<short>(_root_state.health - 500);
            }
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0 || _root_state.health <= -1000) {
                float health_packet[3];
                health_packet[0] = 0.0f;
                health_packet[1] = 0.0f;
                health_packet[2] = 4.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(health_packet), 3);
                for (int particle = 0; particle < 8; ++particle) {
                    health_packet[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    health_packet[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(20))) + 5.0);
                    health_packet[2] = 5.0f;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(health_packet), 3);
                }
                health_packet[1] = 0.75f;
                health_packet[2] = 3.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    901, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(health_packet), 3);
                --_root_state.active;
                return;
            }
            sprite_state.rotation_z += this->work_float_0;
            if ((static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x > 0.0 && sprite_state.position_x > 1240.0f) ||
                    (static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x < 0.0 && sprite_state.position_x < 40.0f))
                sprite_state.facing = static_cast<signed char>(-sprite_state.facing);
            sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y - 0.5);
            if (sprite_state.position_y <= 80.0f && sprite_state.motion_0f0.velocity_y < 0.0f) {
                if (_root_state.work_short_0 < reinterpret_cast<float *>(spawn_params)[3]) {
                    _root_state.work_short_0 = static_cast<short>(_root_state.work_short_0 + 1);
                    _root_state.work_short_1 = 0;
                    _root_state.health = static_cast<short>(_root_state.health - 250);
                    _root_state.remaining_hits = 1;
                    _root_state.collision_result = 0;
                    sprite_state.motion_0f0.velocity_y = static_cast<float>(-sprite_state.motion_0f0.velocity_y * static_cast<double>(0.95f));
                    float copied[3] = {0.0f, 0.0f, 6.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        901, sprite_state.position_x, stage_surface_height_at_x(reinterpret_cast<Fighter *>(this)),
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                } else {
                    float exhausted_packet[3];
                    exhausted_packet[0] = 0.0f;
                    exhausted_packet[1] = 0.0f;
                    exhausted_packet[2] = 4.0f;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(exhausted_packet), 3);
                    for (int particle = 0; particle < 8; ++particle) {
                        exhausted_packet[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        exhausted_packet[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(20))) + 5.0);
                        exhausted_packet[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(exhausted_packet), 3);
                    }
                    exhausted_packet[2] = 3.0f;
                    exhausted_packet[1] = 0.75f;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        901, sprite_state.position_x, sprite_state.position_y,
                        static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(exhausted_packet), 3);
                    --_root_state.active;
                    return;
                }
            }
            break;
        }
        case 3:
            sprite_state.scale_x += reinterpret_cast<float *>(spawn_params)[1];
            sprite_state.scale_y = sprite_state.scale_x;
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.95f));
            if (_root_state.sequence_time >= 5) {
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                    _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                    _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            break;
        case 4:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * static_cast<double>(0.9f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.sequence_time >= 5) {
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                    _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                    _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            break;
        case 5:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * static_cast<double>(0.99f));
            sprite_state.scale_y = sprite_state.scale_x;
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.95f));
            if (_root_state.sequence_time >= 5) {
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                    _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                    _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            break;
        case 6:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.05f));
            sprite_state.scale_y = sprite_state.scale_x;
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.95f));
            if (_root_state.sequence_time >= 0) {
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                    _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                    _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        return;
    }

    case 902: {
        float packet_902_retirement[3];
        switch (_root_state.sequence_index) {
        case 0:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0)
                _root_state.work_short_0 = 2;
            if (_root_state.work_short_0 == 0) {
                this->work_float_1 = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.2f) + 5.0);
                sprite_state.scale_x = static_cast<float>((1.0 - this->work_float_0) * this->work_float_1);
                sprite_state.scale_y = sprite_state.scale_x;
                this->work_float_0 = static_cast<float>(this->work_float_0 * static_cast<double>(0.95f));
                reinterpret_cast<ReimuOwnerBoundaryView *>(_root_state.owner_character)->x_lower_0 = static_cast<float>(sprite_state.position_x - sprite_state.scale_x * 45.0);
                reinterpret_cast<ReimuOwnerBoundaryView *>(_root_state.owner_character)->x_upper_0 = static_cast<float>(sprite_state.scale_x * 45.0 + sprite_state.position_x);
                reinterpret_cast<ReimuOwnerBoundaryView *>(_root_state.owner_character)->y_upper_0 = static_cast<float>(sprite_state.scale_x * 45.0 + sprite_state.position_y);
                reinterpret_cast<ReimuOwnerBoundaryView *>(_root_state.owner_character)->y_lower_0 = static_cast<float>(sprite_state.position_y - sprite_state.scale_x * 45.0);
            }
            if (_root_state.work_short_0 == 2) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = sprite_state.scale_x;
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                    _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                    _root_state.channel_110 = static_cast<unsigned char>(_root_state.channel_110 - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            break;
        case 1:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0)
                _root_state.work_short_0 = 2;
            if (_root_state.work_short_0 == 0) {
                this->work_float_1 = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(_root_state.sequence_time * 2.0)) * 0.5 + 10.0);
                sprite_state.scale_x = static_cast<float>((1.0 - this->work_float_0) * this->work_float_1);
                sprite_state.scale_y = sprite_state.scale_x;
                this->work_float_0 = static_cast<float>(this->work_float_0 * static_cast<double>(0.95f));
                reinterpret_cast<ReimuOwnerBoundaryView *>(_root_state.owner_character)->x_lower_1 = static_cast<float>(sprite_state.position_x - sprite_state.scale_x * 45.0);
                reinterpret_cast<ReimuOwnerBoundaryView *>(_root_state.owner_character)->x_upper_1 = static_cast<float>(sprite_state.scale_x * 45.0 + sprite_state.position_x);
                reinterpret_cast<ReimuOwnerBoundaryView *>(_root_state.owner_character)->y_upper_1 = static_cast<float>(sprite_state.scale_x * 45.0 + sprite_state.position_y);
                reinterpret_cast<ReimuOwnerBoundaryView *>(_root_state.owner_character)->y_lower_1 = static_cast<float>(sprite_state.position_y - sprite_state.scale_x * 45.0);
            }
            if (_root_state.work_short_0 == 2) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = sprite_state.scale_x;
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                    _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                    _root_state.channel_110 = static_cast<unsigned char>(_root_state.channel_110 - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            break;
        case 2: {
            if (_root_state.collision_result != 0 || *reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0) {
                packet_902_retirement[0] = 0.0f;
                packet_902_retirement[1] = 0.0f;
                packet_902_retirement[2] = 3.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    902, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(packet_902_retirement), 3);
                --_root_state.active;
                return;
            }
            double directed_x_heading = sprite_state.facing;
            directed_x_heading *= sprite_state.motion_0f0.velocity_x;
            sprite_state.rotation_z = atan2_degrees(sprite_state.motion_0f0.velocity_y, static_cast<float>(directed_x_heading));
            if (_root_state.work_short_0 == 0) {
                if (sprite_state.motion_0f0.velocity_y > 0.0 && sprite_state.position_y > *reinterpret_cast<float *>(_root_state.owner_character + 0x7b8)) {
                    sprite_state.motion_0f0.velocity_y = -sprite_state.motion_0f0.velocity_y;
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    sprite_state.position_y = *reinterpret_cast<float *>(_root_state.owner_character + 0x7c0);
                    _root_state.work_short_0 = 1;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                if (sprite_state.motion_0f0.velocity_y < 0.0 && sprite_state.position_y < *reinterpret_cast<float *>(_root_state.owner_character + 0x7c0)) {
                    sprite_state.motion_0f0.velocity_y = -sprite_state.motion_0f0.velocity_y;
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    sprite_state.position_y = *reinterpret_cast<float *>(_root_state.owner_character + 0x7b8);
                    _root_state.work_short_0 = 1;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                double directed_x_primary_right = sprite_state.facing;
                directed_x_primary_right *= sprite_state.motion_0f0.velocity_x;
                if (directed_x_primary_right > 0.0 && sprite_state.position_x > *reinterpret_cast<float *>(_root_state.owner_character + 0x7b0)) {
                    sprite_state.motion_0f0.velocity_x = -sprite_state.motion_0f0.velocity_x;
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0x7a8);
                    _root_state.work_short_0 = 1;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                double directed_x_primary_left = sprite_state.facing;
                directed_x_primary_left *= sprite_state.motion_0f0.velocity_x;
                if (directed_x_primary_left < 0.0 && sprite_state.position_x < *reinterpret_cast<float *>(_root_state.owner_character + 0x7a8)) {
                    sprite_state.motion_0f0.velocity_x = -sprite_state.motion_0f0.velocity_x;
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0x7b0);
                    _root_state.work_short_0 = 1;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
            }
            if ((g_battle_difficulty == 3 || g_battle_difficulty == 2) && _root_state.work_short_0 == 1) {
                if (sprite_state.motion_0f0.velocity_y > 0.0 && sprite_state.position_y > *reinterpret_cast<float *>(_root_state.owner_character + 0x7bc)) {
                    sprite_state.motion_0f0.velocity_y = -sprite_state.motion_0f0.velocity_y;
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    sprite_state.position_y = *reinterpret_cast<float *>(_root_state.owner_character + 0x7c4);
                    _root_state.work_short_0 = 2;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                if (sprite_state.motion_0f0.velocity_y < 0.0 && sprite_state.position_y < *reinterpret_cast<float *>(_root_state.owner_character + 0x7c4)) {
                    sprite_state.motion_0f0.velocity_y = -sprite_state.motion_0f0.velocity_y;
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    sprite_state.position_y = *reinterpret_cast<float *>(_root_state.owner_character + 0x7bc);
                    _root_state.work_short_0 = 2;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                double directed_x_secondary_right = sprite_state.facing;
                directed_x_secondary_right *= sprite_state.motion_0f0.velocity_x;
                if (directed_x_secondary_right > 0.0 && sprite_state.position_x > *reinterpret_cast<float *>(_root_state.owner_character + 0x7b4)) {
                    sprite_state.motion_0f0.velocity_x = -sprite_state.motion_0f0.velocity_x;
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0x7ac);
                    _root_state.work_short_0 = 2;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                double directed_x_secondary_left = sprite_state.facing;
                directed_x_secondary_left *= sprite_state.motion_0f0.velocity_x;
                if (directed_x_secondary_left < 0.0 && sprite_state.position_x < *reinterpret_cast<float *>(_root_state.owner_character + 0x7ac)) {
                    sprite_state.motion_0f0.velocity_x = -sprite_state.motion_0f0.velocity_x;
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                    sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0x7b4);
                    _root_state.work_short_0 = 2;
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        902, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
            }
            if (sprite_state.position_x > 1380.0 || sprite_state.position_x < -100.0 || sprite_state.position_y < -200.0 || sprite_state.position_y > 900.0)
                {
            --_root_state.active;
            return;
        }
            break;
        }
        case 3:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * static_cast<double>(0.9f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.sequence_time >= 5) {
                if (_root_state.color_alpha < 10)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            }
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }
    }

    case 903: {
        float packet_903_health[3];
        float packet_903_burst[3];
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        switch (_root_state.sequence_index) {
        case 0: case 1: case 2:
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0) {
                packet_903_health[0] = 0.0f;
                packet_903_health[1] = 0.0f;
                packet_903_health[2] = static_cast<float>(_root_state.sequence_index + 6.0);
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    903, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(packet_903_health), 3);
                --_root_state.active;
                return;
            }
            if (_root_state.work_short_0 == 0) {
                reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.95f));
                reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                    set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
                if (_root_state.sequence_time >= 40) {
                    _root_state.remaining_hits = 1;
                    _root_state.collision_result = 0;
                    sprite_state.motion_0f0.velocity_x = 0.0f;
                    sprite_state.motion_0f0.velocity_y = 0.0f;
                    _root_state.work_short_0 = 1;
                    _root_state.sequence_time = 0;
                }
                if (_root_state.sequence_time % 10 == 0) {
                    float copied[3];
                    copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) * static_cast<double>(0.1f) + 2.0);
                    copied[2] = static_cast<float>(_root_state.sequence_index + 3.0);
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        903, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
            }
            if (_root_state.work_short_0 == 1 && *reinterpret_cast<short *>(_root_state.owner_character + 0x13c) == 740 &&
                    *reinterpret_cast<short *>(_root_state.owner_character + 0x13e) == 6) {
                const int axis = selector_random_roll(2);
                const float width = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(120))) * static_cast<double>(0.1f));
                switch (g_battle_difficulty) {
                case 1:
                    for (float sector = 0.0f; sector < 2.0f; sector += 1.0f) {
                        if (axis == 0)
                            packet_903_burst[0] = static_cast<float>(sector * 180.0 + 90.0);
                        else
                            packet_903_burst[0] = static_cast<float>(sector * 180.0);
                        packet_903_burst[1] = width;
                        packet_903_burst[2] = static_cast<float>(_root_state.sequence_index);
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            904, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(packet_903_burst), 3);
                    }
                    break;
                case 2:
                    for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                        packet_903_burst[0] = static_cast<float>(sector * 90.0);
                        packet_903_burst[1] = width;
                        packet_903_burst[2] = static_cast<float>(_root_state.sequence_index);
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            904, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(packet_903_burst), 3);
                    }
                    break;
                case 3:
                    for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                        packet_903_burst[0] = static_cast<float>(sector * 90.0);
                        packet_903_burst[1] = width;
                        packet_903_burst[2] = static_cast<float>(_root_state.sequence_index);
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            904, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(packet_903_burst), 3);
                    }
                    break;
                }
                packet_903_burst[0] = 0.0f;
                packet_903_burst[1] = 0.5f;
                packet_903_burst[2] = static_cast<float>(_root_state.sequence_index + 6.0);
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    903, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(packet_903_burst), 3);
                --_root_state.active;
                return;
            }
            break;
        case 3: case 4: case 5:
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.99f));
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * static_cast<double>(0.9f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha < 10)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            break;
        case 6: case 7: case 8:
            sprite_state.scale_x += reinterpret_cast<float *>(spawn_params)[1];
            sprite_state.scale_y = sprite_state.scale_x;
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.92f));
            if (_root_state.color_alpha < 10)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (sprite_state.position_x > 1680.0 || sprite_state.position_x < -400.0 || sprite_state.position_y > 1480.0 || sprite_state.position_y < -520.0) {
            --_root_state.active;
            return;
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    }

    case 904:
        if (_root_state.collision_result == 5)
            {
            --_root_state.active;
            return;
        }
        switch (_root_state.sequence_index) {
        case 0: case 1: case 2:
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0 ||
                    static_cast<signed char>(_root_state.remaining_hits) <= 0) {
                float copied[3];
                for (int particle = 0; particle < 4; ++particle) {
                    copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(100))) * static_cast<double>(0.1f) + 5.0);
                    copied[2] = static_cast<float>(_root_state.sequence_index + 3.0);
                    reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                        904, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                        reinterpret_cast<const unsigned *>(copied), 3);
                }
                {
            --_root_state.active;
            return;
        }
            }
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] + static_cast<double>(0.15f));
            if (_root_state.sequence_time % 10 == 0) {
                float copied[3];
                copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) * static_cast<double>(0.1f) + 2.0);
                copied[2] = static_cast<float>(_root_state.sequence_index + 3.0);
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    903, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
            }
            break;
        case 3: case 4: case 5:
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.98f));
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * static_cast<double>(0.9f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha < 10)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (sprite_state.position_x > 1680.0 || sprite_state.position_x < -400.0 || sprite_state.position_y > 1480.0 || sprite_state.position_y < -520.0) {
            --_root_state.active;
            return;
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 905:
        switch (_root_state.sequence_index) {
        case 0:
            sprite_state.rotation_z += reinterpret_cast<float *>(spawn_params)[1];
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 7500 && _root_state.work_short_0 != 2) {
                _root_state.work_short_0 = 2;
                float copied[3] = {sprite_state.rotation_z, 0.0f, 2.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                copied[2] = 3.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_indexed_event_member(38);
            }
            if (_root_state.work_short_0 == 0) {
                this->work_float_1 = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.2f) + 1.0);
                sprite_state.scale_x = static_cast<float>((1.0 - this->work_float_0) * this->work_float_1);
                sprite_state.scale_y = sprite_state.scale_x;
                this->work_float_0 = static_cast<float>(this->work_float_0 * static_cast<double>(0.95f));
                if (*reinterpret_cast<short *>(_root_state.owner_character + 0x736) == 0) {
                    _root_state.sequence_time = 0;
                    _root_state.work_short_0 = 1;
                }
            }
            if (_root_state.work_short_0 == 1 && *reinterpret_cast<short *>(_root_state.owner_character + 0x738) == 0) {
                // Four packets remain alive through the shared second spawn/wave.
                float mode0_packet[3], mode1_packet[3];
                float mode2_packet[3], mode3_packet[3];
                switch (g_battle_difficulty) {
                case 3:
                    if (_root_state.sequence_time % 150 == 0) {
                        mode3_packet[0] = sprite_state.rotation_z;
                        mode3_packet[1] = 2.0f;
                        mode3_packet[2] = 4.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(mode3_packet), 3);
                        mode3_packet[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(mode3_packet), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                case 2:
                    if (_root_state.sequence_time % 210 == 0) {
                        mode2_packet[0] = sprite_state.rotation_z;
                        mode2_packet[1] = 2.0f;
                        mode2_packet[2] = 4.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(mode2_packet), 3);
                        mode2_packet[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(mode2_packet), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                case 1:
                    if (_root_state.sequence_time % 240 == 0) {
                        mode1_packet[0] = sprite_state.rotation_z;
                        mode1_packet[1] = 2.0f;
                        mode1_packet[2] = 4.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(mode1_packet), 3);
                        mode1_packet[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(mode1_packet), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                case 0:
                    if (_root_state.sequence_time % 270 == 0) {
                        mode0_packet[0] = sprite_state.rotation_z;
                        mode0_packet[1] = 2.0f;
                        mode0_packet[2] = 4.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(mode0_packet), 3);
                        mode0_packet[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            905, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(mode0_packet), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                }
            }
            if (_root_state.work_short_0 == 2) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = sprite_state.scale_x;
                if (_root_state.color_alpha < 10)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                _root_state.channel_110 = static_cast<unsigned char>(_root_state.channel_110 - 10);
            }
            break;
        case 2:
            if (_root_state.channel_111 >= 5) {
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 5);
                _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 5);
            } else {
                _root_state.channel_111 = 0;
                _root_state.channel_112 = 0;
            }
            break;
        case 3:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 8.0);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.2f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha < 10)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            break;
        case 4:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 7500)
                _root_state.work_short_0 = 1;
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] + static_cast<double>(0.1f));
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 2.0);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_phase_counter_conditional(0);
            if (_root_state.collision_result != 0) {
                if (_root_state.work_short_1 >= 10) {
                    _root_state.work_short_1 = 0;
                    _root_state.collision_result = 0;
                    _root_state.remaining_hits = 1;
                }
                _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 + 1);
            }
            if (_root_state.work_short_0 == 1) {
                _root_state.remaining_hits = 0;
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.05f));
                sprite_state.scale_y = sprite_state.scale_x;
                if (_root_state.color_alpha < 10)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            }
            if (sprite_state.position_x >= 1800.0 || sprite_state.position_x < -520.0f || sprite_state.position_y > 1400.0f || sprite_state.position_y < -800.0)
                {
            --_root_state.active;
            return;
        }
            break;
        case 5:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha < 10)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 3)
                --_root_state.active;
            return;
        }

    case 906:
        switch (_root_state.sequence_index) {
        case 0:
            sprite_state.rotation_z += reinterpret_cast<float *>(spawn_params)[1];
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 5000 && _root_state.work_short_0 != 2) {
                _root_state.work_short_0 = 2;
                float copied[3] = {sprite_state.rotation_z, 0.0f, 2.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                copied[2] = 3.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_indexed_event_member(38);
            }
            if (_root_state.work_short_0 == 0) {
                this->work_float_1 = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.2f) + 1.0);
                sprite_state.scale_x = static_cast<float>((1.0 - this->work_float_0) * this->work_float_1);
                sprite_state.scale_y = sprite_state.scale_x;
                this->work_float_0 = static_cast<float>(this->work_float_0 * static_cast<double>(0.95f));
                if (*reinterpret_cast<short *>(_root_state.owner_character + 0x736) == 0) {
                    _root_state.sequence_time = 0;
                    _root_state.work_short_0 = 1;
                }
            }
            if (_root_state.work_short_0 == 1 && *reinterpret_cast<short *>(_root_state.owner_character + 0x738) == 1) {
                switch (g_battle_difficulty) {
                case 3:
                    if (_root_state.sequence_time % 135 == 0) {
                        float copied[3];
                        for (float sector = 0.0f; sector < 8.0f; sector += 1.0f) {
                            copied[0] = static_cast<float>(sector * 45.0 + sprite_state.rotation_z);
                            copied[1] = 10.0f;
                            copied[2] = 4.0f;
                            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                                906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                                reinterpret_cast<const unsigned *>(copied), 3);
                        }
                        copied[0] = sprite_state.rotation_z;
                        copied[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                case 2:
                    if (_root_state.sequence_time % 165 == 0) {
                        float copied[3];
                        for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                            copied[0] = static_cast<float>(sector * 90.0 + sprite_state.rotation_z);
                            copied[1] = 10.0f;
                            copied[2] = 4.0f;
                            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                                906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                                reinterpret_cast<const unsigned *>(copied), 3);
                        }
                        copied[0] = sprite_state.rotation_z;
                        copied[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                case 1:
                    if (_root_state.sequence_time % 195 == 0) {
                        float copied[3];
                        for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                            copied[0] = static_cast<float>(sector * 90.0 + sprite_state.rotation_z);
                            copied[1] = 10.0f;
                            copied[2] = 4.0f;
                            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                                906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                                reinterpret_cast<const unsigned *>(copied), 3);
                        }
                        copied[0] = sprite_state.rotation_z;
                        copied[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                case 0:
                    if (_root_state.sequence_time % 225 == 0) {
                        float copied[3];
                        for (float sector = 0.0f; sector < 2.0f; sector += 1.0f) {
                            copied[0] = static_cast<float>(sector * 180.0 + sprite_state.rotation_z);
                            copied[1] = 10.0f;
                            copied[2] = 4.0f;
                            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                                906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                                reinterpret_cast<const unsigned *>(copied), 3);
                        }
                        copied[0] = sprite_state.rotation_z;
                        copied[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            906, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                }
            }
            if (_root_state.work_short_0 == 2) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = sprite_state.scale_x;
                if (_root_state.color_alpha < 10)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                _root_state.channel_110 = static_cast<unsigned char>(_root_state.channel_110 - 10);
            }
            break;
        case 2:
            if (_root_state.channel_111 >= 5) {
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 5);
                _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 5);
            } else {
                _root_state.channel_111 = 0;
                _root_state.channel_112 = 0;
            }
            break;
        case 3:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 8.0);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.2f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha < 10)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            break;
        case 4:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 5000)
                _root_state.work_short_0 = 2;
            if (_root_state.work_short_0 == 0) {
                if (_root_state.color_alpha < 250)
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha + 5);
                else {
                    _root_state.color_alpha = 255;
                    _root_state.remaining_hits = 1;
                    _root_state.work_short_0 = 1;
                }
            }
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.05f));
            if (sprite_state.scale_x > 1.0f)
                sprite_state.scale_x = 1.0f;
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.95f));
            if (reinterpret_cast<float *>(spawn_params)[1] <= 4.0f)
                reinterpret_cast<float *>(spawn_params)[1] = 4.0f;
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_phase_counter_conditional(0);
            if (_root_state.collision_result != 0) {
                if (_root_state.work_short_1 >= 10) {
                    _root_state.work_short_1 = 0;
                    _root_state.collision_result = 0;
                    _root_state.remaining_hits = 1;
                }
                _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 + 1);
            }
            if (_root_state.work_short_0 == 2) {
                _root_state.remaining_hits = 0;
                if (_root_state.color_alpha < 10)
                    {
            --_root_state.active;
            return;
        }
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 10);
            }
            if (sprite_state.position_x >= 1800.0 || sprite_state.position_x < -520.0f || sprite_state.position_y > 1400.0f || sprite_state.position_y < -800.0)
                _root_state.work_short_0 = 2;
            break;
        case 5:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha < 10)
                {
            --_root_state.active;
            return;
        }
            _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 3)
            {
            --_root_state.active;
            return;
        }
        return;

    case 907:
        switch (_root_state.sequence_index) {
        case 0:
            sprite_state.rotation_z += reinterpret_cast<float *>(spawn_params)[1];
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 2500 && _root_state.work_short_0 != 2) {
                _root_state.work_short_0 = 2;
                float copied[3] = {sprite_state.rotation_z, 0.0f, 2.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    907, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                copied[2] = 3.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    907, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_indexed_event_member(38);
            }
            if (_root_state.work_short_0 == 0) {
                this->work_float_1 = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.2f) + 1.0);
                sprite_state.scale_x = static_cast<float>((1.0 - this->work_float_0) * this->work_float_1);
                sprite_state.scale_y = sprite_state.scale_x;
                this->work_float_0 = static_cast<float>(this->work_float_0 * static_cast<double>(0.95f));
                if (*reinterpret_cast<short *>(_root_state.owner_character + 0x736) == 0) {
                    _root_state.sequence_time = 0;
                    _root_state.work_short_0 = 1;
                }
            }
            if (_root_state.work_short_0 == 1 && *reinterpret_cast<short *>(_root_state.owner_character + 0x738) == 2) {
                switch (g_battle_difficulty) {
                case 3:
                    if (_root_state.sequence_time % 170 == 0) {
                        const unsigned char *const followed = _root_state.opponent;
                        const float base_angle = -atan2_degrees(
                            static_cast<float>(*reinterpret_cast<const float *>(followed + 0xf0) + 100.0 - sprite_state.position_y),
                            static_cast<float>((*reinterpret_cast<const float *>(followed + 0xec) - static_cast<double>(sprite_state.position_x)) * sprite_state.facing));
                        float copied[3];
                        for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                            copied[0] = static_cast<float>(sector * 90.0 + base_angle);
                            copied[1] = 6.0f;
                            copied[2] = 4.0f;
                            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                                907, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                                reinterpret_cast<const unsigned *>(copied), 3);
                        }
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                case 2:
                    if (_root_state.sequence_time % 200 == 0) {
                        const unsigned char *const followed = _root_state.opponent;
                        const float base_angle = -atan2_degrees(
                            static_cast<float>(*reinterpret_cast<const float *>(followed + 0xf0) + 100.0 - sprite_state.position_y),
                            static_cast<float>((*reinterpret_cast<const float *>(followed + 0xec) - static_cast<double>(sprite_state.position_x)) * sprite_state.facing));
                        float copied[3];
                        for (float sector = 0.0f; sector < 4.0f; sector += 1.0f) {
                            copied[0] = static_cast<float>(sector * 90.0 + base_angle - 90.0);
                            copied[1] = 6.0f;
                            copied[2] = 4.0f;
                            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                                907, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                                reinterpret_cast<const unsigned *>(copied), 3);
                        }
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                case 1:
                    if (_root_state.sequence_time % 210 == 0) {
                        const unsigned char *const followed = _root_state.opponent;
                        atan2_degrees(
                            static_cast<float>(*reinterpret_cast<const float *>(followed + 0xf0) + 100.0 - sprite_state.position_y),
                            static_cast<float>((*reinterpret_cast<const float *>(followed + 0xec) - static_cast<double>(sprite_state.position_x)) * sprite_state.facing));
                        float copied[3];
                        for (float sector = 0.0f; sector < 2.0f; sector += 1.0f) {
                            copied[0] = static_cast<float>(sector * 180.0 + sprite_state.rotation_z);
                            copied[1] = 6.0f;
                            copied[2] = 4.0f;
                            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                                907, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                                reinterpret_cast<const unsigned *>(copied), 3);
                        }
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                case 0:
                    if (_root_state.sequence_time % 225 == 0) {
                        const unsigned char *const followed = _root_state.opponent;
                        const float base_angle = -atan2_degrees(
                            static_cast<float>(*reinterpret_cast<const float *>(followed + 0xf0) + 100.0 - sprite_state.position_y),
                            static_cast<float>((*reinterpret_cast<const float *>(followed + 0xec) - static_cast<double>(sprite_state.position_x)) * sprite_state.facing));
                        float copied[3];
                        for (float sector = 0.0f; sector < 1.0f; sector += 1.0f) {
                            copied[0] = base_angle;
                            copied[1] = 6.0f;
                            copied[2] = 4.0f;
                            reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                                907, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                                reinterpret_cast<const unsigned *>(copied), 3);
                        }
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                }
            }
            if (_root_state.work_short_0 == 2) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = sprite_state.scale_x;
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                _root_state.channel_110 = static_cast<unsigned char>(_root_state.channel_110 - 10);
            }
            break;
        case 2:
            if (_root_state.channel_111 >= 5) {
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 5);
                _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 5);
            } else {
                _root_state.channel_111 = 0;
                _root_state.channel_112 = 0;
            }
            break;
        case 3:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 8.0);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.2f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            break;
        case 4:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 8.0);
            if (_root_state.work_short_0 <= 1 && *reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 2500) {
                _root_state.work_short_0 = 2;
                _root_state.remaining_hits = 0;
            }
            if (_root_state.work_short_0 == 0) {
                if (_root_state.color_alpha <= 245)
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha + 10);
                else {
                    _root_state.color_alpha = 255;
                    _root_state.remaining_hits = 1;
                    _root_state.work_short_0 = 1;
                }
            }
            if (_root_state.work_short_0 == 1) {
                reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
                if (static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x < 0.0 && sprite_state.position_x < 0.0) {
                    sprite_state.motion_0f0.velocity_x = -sprite_state.motion_0f0.velocity_x;
                    _root_state.remaining_hits = 1;
                    _root_state.collision_result = 0;
                    next_sequence_block();
                    return;
                }
                if (static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x > 0.0 && sprite_state.position_x > 1280.0f) {
                    sprite_state.motion_0f0.velocity_x = -sprite_state.motion_0f0.velocity_x;
                    _root_state.remaining_hits = 1;
                    _root_state.collision_result = 0;
                    next_sequence_block();
                    return;
                }
                if (sprite_state.motion_0f0.velocity_y < 0.0 && sprite_state.position_y < 0.0) {
                    sprite_state.motion_0f0.velocity_y = -sprite_state.motion_0f0.velocity_y;
                    _root_state.remaining_hits = 1;
                    _root_state.collision_result = 0;
                    next_sequence_block();
                    return;
                }
                if (sprite_state.motion_0f0.velocity_y > 0.0 && sprite_state.position_y > 900.0) {
                    sprite_state.motion_0f0.velocity_y = -sprite_state.motion_0f0.velocity_y;
                    _root_state.remaining_hits = 1;
                    _root_state.collision_result = 0;
                    next_sequence_block();
                    return;
                }
            }
            if (_root_state.work_short_0 == 2) {
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            break;
        case 5:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z - 8.0);
            if (_root_state.work_short_0 <= 1 && *reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 2500) {
                _root_state.work_short_0 = 2;
                _root_state.remaining_hits = 0;
            }
            if (_root_state.work_short_0 == 0) {
                if (_root_state.color_alpha <= 245)
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha + 10);
                else {
                    _root_state.color_alpha = 255;
                    _root_state.remaining_hits = 1;
                    _root_state.work_short_0 = 1;
                }
            }
            if (_root_state.work_short_0 == 1)
                reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(0);
            if (_root_state.work_short_0 == 2) {
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            if (sprite_state.position_x > 1680.0 || sprite_state.position_x < -400.0 || sprite_state.position_y > 1300.0f || sprite_state.position_y < -300.0f)
                {
            --_root_state.active;
            return;
        }
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 3)
                --_root_state.active;
            return;
        }

    case 908: {
        float packet_908_sequence_6[3];
        float packet_908_sequence_7[3];
        switch (_root_state.sequence_index) {
        case 0:
            sprite_state.rotation_z += reinterpret_cast<float *>(spawn_params)[1];
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0 && _root_state.work_short_0 != 2) {
                _root_state.work_short_0 = 2;
                float copied[3] = {sprite_state.rotation_z, 0.0f, 2.0f};
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                copied[2] = 3.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(copied), 3);
                reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_indexed_event_member(38);
            }
            if (_root_state.work_short_0 == 0) {
                this->work_float_1 = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(_root_state.sequence_time * 3.0)) * static_cast<double>(0.2f) + 1.0);
                sprite_state.scale_x = static_cast<float>((1.0 - this->work_float_0) * this->work_float_1);
                sprite_state.scale_y = sprite_state.scale_x;
                this->work_float_0 = static_cast<float>(this->work_float_0 * static_cast<double>(0.95f));
                if (*reinterpret_cast<short *>(_root_state.owner_character + 0x736) == 0) {
                    _root_state.sequence_time = 0;
                    _root_state.work_short_0 = 1;
                }
            }
            if (_root_state.work_short_0 == 1 && *reinterpret_cast<short *>(_root_state.owner_character + 0x738) == 3) {
                if (_root_state.work_short_1 > 0) {
                    if (_root_state.work_short_1 % 2 == 0) {
                        float copied[3] = {this->work_float_1, 4.0f, 6.0f};
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(1);
                        this->work_float_1 += _root_state.work_short_1;
                    }
                    _root_state.work_short_1 = static_cast<short>(_root_state.work_short_1 - 1);
                }
                if (_root_state.work_short_2 > 0) {
                    if (_root_state.work_short_2 % 2 == 1) {
                        float copied[3] = {this->work_float_2, 4.0f, 7.0f};
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        this->work_float_2 -= _root_state.work_short_2;
                    }
                    _root_state.work_short_2 = static_cast<short>(_root_state.work_short_2 - 1);
                }
                switch (g_battle_difficulty) {
                case 3:
                    if (_root_state.sequence_time % 240 == 60 || _root_state.sequence_time % 240 == 80 || _root_state.sequence_time % 240 == 100 || _root_state.sequence_time % 240 == 120) {
                        float copied[3];
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(7))) + 3.0);
                        copied[2] = 4.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    if (_root_state.sequence_time % 240 == 70 || _root_state.sequence_time % 240 == 90 || _root_state.sequence_time % 240 == 110 || _root_state.sequence_time % 240 == 130) {
                        float copied[3];
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(3))) + 2.0);
                        copied[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    if (_root_state.sequence_time % 150 == 0) {
                        _root_state.work_short_1 = 60;
                        _root_state.work_short_2 = 60;
                        this->work_float_1 = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        this->work_float_2 = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    }
                    break;
                case 2:
                    if (_root_state.sequence_time % 240 == 60 || _root_state.sequence_time % 240 == 80 || _root_state.sequence_time % 240 == 100) {
                        float copied[3];
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(7))) + 3.0);
                        copied[2] = 4.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    if (_root_state.sequence_time % 240 == 70 || _root_state.sequence_time % 240 == 90 || _root_state.sequence_time % 240 == 110) {
                        float copied[3];
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(3))) + 2.0);
                        copied[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    if (_root_state.sequence_time % 150 == 0) {
                        _root_state.work_short_1 = 60;
                        this->work_float_1 = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    }
                    break;
                case 1:
                    if (_root_state.sequence_time % 240 == 60 || _root_state.sequence_time % 240 == 80 || _root_state.sequence_time % 240 == 100) {
                        float copied[3];
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(7))) + 3.0);
                        copied[2] = 4.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    if (_root_state.sequence_time % 240 == 70 || _root_state.sequence_time % 240 == 90) {
                        float copied[3];
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(3))) + 2.0);
                        copied[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    if (_root_state.sequence_time % 240 == 0) {
                        _root_state.work_short_1 = 60;
                        this->work_float_1 = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    }
                    break;
                case 0:
                    if (_root_state.sequence_time % 240 == 60 || _root_state.sequence_time % 240 == 80) {
                        float copied[3];
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(7))) + 3.0);
                        copied[2] = 4.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    if (_root_state.sequence_time % 240 == 70 || _root_state.sequence_time % 240 == 90) {
                        float copied[3];
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(3))) + 2.0);
                        copied[2] = 5.0f;
                        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                            908, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1,
                            reinterpret_cast<const unsigned *>(copied), 3);
                        reinterpret_cast<ReimuObjectOwnerSpawnView *>(_root_state.owner_character)->dispatch_character_wave_handle(19);
                    }
                    break;
                }
            }
            if (_root_state.work_short_0 == 2) {
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.1f));
                sprite_state.scale_y = sprite_state.scale_x;
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 10);
                _root_state.channel_110 = static_cast<unsigned char>(_root_state.channel_110 - 10);
            }
            break;
        case 2:
            if (_root_state.channel_111 >= 5) {
                _root_state.channel_111 = static_cast<unsigned char>(_root_state.channel_111 - 5);
                _root_state.channel_112 = static_cast<unsigned char>(_root_state.channel_112 - 5);
            } else {
                _root_state.channel_111 = 0;
                _root_state.channel_112 = 0;
            }
            break;
        case 3:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 8.0);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.2f));
            sprite_state.scale_y = sprite_state.scale_x;
            if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            break;
        case 4:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0 || _root_state.health <= -800)
                _root_state.work_short_0 = 1;
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 2.0);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(10);
            if (static_cast<signed char>(_root_state.remaining_hits) <= 0)
                _root_state.work_short_0 = 1;
            if (_root_state.work_short_0 == 1) {
                _root_state.remaining_hits = 0;
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.05f));
                sprite_state.scale_y = sprite_state.scale_x;
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            if (sprite_state.position_x >= 1500.0f || sprite_state.position_x < -220.0 || sprite_state.position_y > 1100.0f || sprite_state.position_y < -500.0) {
                --_root_state.active;
                return;
            }
            break;
        case 5:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0 || _root_state.health <= -1200)
                _root_state.work_short_0 = 1;
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z - 2.0);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(10);
            if (static_cast<signed char>(_root_state.remaining_hits) <= 0)
                _root_state.work_short_0 = 1;
            if (_root_state.work_short_0 == 1) {
                _root_state.remaining_hits = 0;
                sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + static_cast<double>(0.05f));
                sprite_state.scale_y = sprite_state.scale_x;
                if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            }
            if (sprite_state.position_x >= 1500.0f || sprite_state.position_x < -220.0 || sprite_state.position_y > 1100.0f || sprite_state.position_y < -500.0) {
                --_root_state.active;
                return;
            }
            break;
        case 6:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0)
                _root_state.work_short_0 = 1;
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] + 0.25);
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 2.0);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(3);
            if (static_cast<signed char>(_root_state.remaining_hits) <= 0)
                _root_state.work_short_0 = 1;
            if (_root_state.work_short_0 == 1) {
                packet_908_sequence_6[0] = sprite_state.rotation_z;
                packet_908_sequence_6[1] = 0.5f;
                packet_908_sequence_6[2] = 8.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    908, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(packet_908_sequence_6), 3);
                --_root_state.active;
                return;
            }
            if (sprite_state.position_x >= 1500.0f || sprite_state.position_x < -220.0 || sprite_state.position_y > 1100.0f || sprite_state.position_y < -500.0) {
                --_root_state.active;
                return;
            }
            break;
        case 7:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x174) <= 0)
                _root_state.work_short_0 = 1;
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] + 0.25);
            reinterpret_cast<CharacterObjectRuntime *>(reinterpret_cast<unsigned char *>(this) + 4)->
                set_oriented_components_f0_f4(reinterpret_cast<float *>(spawn_params)[0], reinterpret_cast<float *>(spawn_params)[1]);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z - 2.0);
            reinterpret_cast<CharacterObjectRuntime *>(this)->advance_state_six_counter_conditional(3);
            if (static_cast<signed char>(_root_state.remaining_hits) <= 0)
                _root_state.work_short_0 = 1;
            if (_root_state.work_short_0 == 1) {
                packet_908_sequence_7[0] = sprite_state.rotation_z;
                packet_908_sequence_7[1] = 0.5f;
                packet_908_sequence_7[2] = 9.0f;
                reinterpret_cast<CharacterObjectEffectEmitter *>(this)->spawn_unparented_related_object(
                    908, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(packet_908_sequence_7), 3);
                --_root_state.active;
                return;
            }
            if (sprite_state.position_x >= 1500.0f || sprite_state.position_x < -220.0 || sprite_state.position_y > 1100.0f || sprite_state.position_y < -500.0) {
                --_root_state.active;
                return;
            }
            break;
        case 8:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
            sprite_state.scale_x += reinterpret_cast<float *>(spawn_params)[1];
            sprite_state.scale_y = sprite_state.scale_x;
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.9f));
            if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            break;
        case 9:
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z - 10.0);
            sprite_state.scale_x += reinterpret_cast<float *>(spawn_params)[1];
            sprite_state.scale_y = sprite_state.scale_x;
            reinterpret_cast<float *>(spawn_params)[1] = static_cast<float>(reinterpret_cast<float *>(spawn_params)[1] * static_cast<double>(0.9f));
            if (_root_state.color_alpha >= 10) {
                    _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
                } else {
                    --_root_state.active;
                    return;
                }
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 && _root_state.sequence_index == 3)
            --_root_state.active;
        return;
    }

    case 951: {
        _root_state.color_alpha = _root_state.owner_character[0x113];
        if (_root_state.sequence_index == 0 || _root_state.sequence_index == 3)
            sprite_state.position_y = *reinterpret_cast<float *>(_root_state.owner_character + 0xf0);
        else
            sprite_state.position_y = stage_surface_height_at_x(reinterpret_cast<Fighter *>(_root_state.owner_character));
        sprite_state.position_x = *reinterpret_cast<float *>(_root_state.owner_character + 0xec);
        *reinterpret_cast<short *>(_root_state.owner_character + 0x7a4) = 1;
        const unsigned char *const owner = _root_state.owner_character;
        if (*reinterpret_cast<const short *>(owner + 0x13e) == 0 && *reinterpret_cast<const short *>(owner + 0x140) == 0 &&
                ((*reinterpret_cast<const short *>(owner + 0x13c) >= 70 && *reinterpret_cast<const short *>(owner + 0x13c) <= 88) ||
                *reinterpret_cast<const short *>(owner + 0x13c) == 181 || *reinterpret_cast<const short *>(owner + 0x13c) == 180 ||
                *reinterpret_cast<const short *>(owner + 0x13c) == 145)) {
            --_root_state.active;
            *reinterpret_cast<short *>(_root_state.owner_character + 0x7a4) = 0;
            return;
        }
        if (*reinterpret_cast<const short *>(owner + 0x13e) == 0 && *reinterpret_cast<const short *>(owner + 0x140) == 0 &&
                *reinterpret_cast<const short *>(owner + 0x13c) >= 100 && *reinterpret_cast<const short *>(owner + 0x13c) <= 111) {
            --_root_state.active;
            *reinterpret_cast<short *>(_root_state.owner_character + 0x7a4) = 0;
            return;
        }
        if (_root_state.sequence_index == 0 && (*reinterpret_cast<const short *>(owner + 0x13c) == 96 || *reinterpret_cast<const short *>(owner + 0x13c) == 97) && *reinterpret_cast<const short *>(owner + 0x13e) == 3) {
            next_sequence_block();
            sprite_state.rotation_z = 0.0f;
            return;
        }
        if (_root_state.sequence_index == 1 && (*reinterpret_cast<const short *>(owner + 0x13c) == 199 || *reinterpret_cast<const short *>(owner + 0x13c) == 198 || *reinterpret_cast<const short *>(owner + 0x13c) == 197 ||
                *reinterpret_cast<const short *>(owner + 0x13c) == 796 || *reinterpret_cast<const short *>(owner + 0x13c) == 771) && *reinterpret_cast<const short *>(owner + 0x13e) == 0 && *reinterpret_cast<const short *>(owner + 0x140) == 3) {
            next_sequence_block();
            return;
        }
        if (_root_state.sequence_index == 3 && (*reinterpret_cast<const short *>(owner + 0x13c) == 199 || *reinterpret_cast<const short *>(owner + 0x13c) == 198 || *reinterpret_cast<const short *>(owner + 0x13c) == 197 ||
                *reinterpret_cast<const short *>(owner + 0x13c) == 796) && *reinterpret_cast<const short *>(owner + 0x13e) == 2) {
            --_root_state.active;
            *reinterpret_cast<short *>(_root_state.owner_character + 0x7a4) = 0;
            return;
        }
        if (_root_state.sequence_index == 0 || _root_state.sequence_index == 3)
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z - 35.0);
        if (_root_state.sequence_index == 1 && _root_state.frame_index == 4)
            return;
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }
    }
    case 980:
        reinterpret_cast<CharacterObjectEffectEmitter *>(this)->
            update_ping_pong_motion_and_periodic_spawn();
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 998:
        sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 5.0);
        if (_root_state.sequence_index == 0) {
            // The owner is reread after the virtual sequence operation below.
            const unsigned char *const owner = _root_state.owner_character;
            if (*reinterpret_cast<const short *>(owner + 0x13c) > 153 &&
                    *reinterpret_cast<const short *>(owner + 0x13c) < 158) {
                sprite_state.position_x = static_cast<float>(sprite_state.facing * 57 +
                    *reinterpret_cast<const float *>(owner + 0xec));
                sprite_state.position_y = static_cast<float>(*reinterpret_cast<const float *>(owner + 0xf0) + 60.0);
            }
            if (*reinterpret_cast<const short *>(owner + 0x13c) > 149 &&
                    *reinterpret_cast<const short *>(owner + 0x13c) < 154) {
                sprite_state.position_x = static_cast<float>(sprite_state.facing * 57 +
                    *reinterpret_cast<const float *>(owner + 0xec));
                sprite_state.position_y = static_cast<float>(*reinterpret_cast<const float *>(owner + 0xf0) + 94.0);
            }
            if (*reinterpret_cast<const short *>(owner + 0x13c) == 158) {
                sprite_state.position_x = static_cast<float>(sprite_state.facing * 57 +
                    *reinterpret_cast<const float *>(owner + 0xec));
                sprite_state.position_y = static_cast<float>(*reinterpret_cast<const float *>(owner + 0xf0) + 100.0);
            }
            if (*reinterpret_cast<const short *>(owner + 0x13c) < 150 ||
                    *reinterpret_cast<const short *>(owner + 0x13c) > 158) {
                next_sequence_block();
                _root_state.owner_character[0x751] = 0;
            }
        }
        if (_root_state.sequence_index == 1) {
            if (_root_state.color_alpha >= 10) {
                _root_state.color_alpha = static_cast<unsigned char>(_root_state.color_alpha - 10);
            } else {
                --_root_state.active;
                return;
            }
        }
        {
            if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
                --_root_state.active;
            return;
        }

    case 999:
        switch (_root_state.sequence_index) {
        case 0: case 1: case 2: case 3:
            *reinterpret_cast<float *>(_root_state.owner_character + 0xec) = sprite_state.position_x;
            if (sprite_state.position_x > 1480.0f || sprite_state.position_x < -200.0)
                {
            --_root_state.active;
            return;
        }
            if (_root_state.sequence_index >= 1)
                sprite_state.motion_0f0.velocity_y -= sprite_state.motion_0f0.acceleration_y;
            break;
        case 4: {
            sprite_state.motion_0f0.velocity_y = static_cast<float>(sprite_state.motion_0f0.velocity_y - static_cast<double>(0.35f));
            const double projected_y = static_cast<double>(sprite_state.motion_0f0.velocity_y) + sprite_state.position_y;
            if (stage_surface_height_at_x(reinterpret_cast<Fighter *>(this)) >= projected_y) {
                *reinterpret_cast<short *>(_root_state.owner_character + 0x78c) = 1;
                sprite_state.position_y = stage_surface_height_at_x(reinterpret_cast<Fighter *>(this));
                sprite_state.motion_0f0.velocity_x = 0.0f;
                sprite_state.motion_0f0.velocity_y = 0.0f;
                sprite_state.motion_0f0.acceleration_y = 0.0f;
                select_sequence(5);
                return;
            }
            break;
        }
        case 6:
            if (*reinterpret_cast<short *>(_root_state.owner_character + 0x78e) == 1) {
                next_sequence_block();
                sprite_state.facing = 1;
                return;
            }
            break;
        case 7: case 8:
            if (_root_state.sequence_index >= 8)
                sprite_state.motion_0f0.velocity_y -= sprite_state.motion_0f0.acceleration_y;
            break;
        }
        sprite_state.position_x += static_cast<float>(sprite_state.facing) * sprite_state.motion_0f0.velocity_x;
        sprite_state.position_y += sprite_state.motion_0f0.velocity_y;
        if (reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch())
            --_root_state.active;
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 &&
                _root_state.sequence_index == 1) {
            sprite_state.motion_0f0.velocity_x = 15.0f;
            sprite_state.motion_0f0.velocity_y = 15.0f;
            sprite_state.motion_0f0.acceleration_y = 0.2f;
        }
        if (_root_state.sequence_time == 0 && _root_state.frame_timer == 0 && _root_state.frame_index == 0 &&
                _root_state.sequence_index == 8) {
            sprite_state.motion_0f0.velocity_x = 15.0f;
            sprite_state.motion_0f0.velocity_y = 15.0f;
            sprite_state.motion_0f0.acceleration_y = 0.2f;
        }
        return;

    default:
        reinterpret_cast<CharacterObjectRuntime *>(this)->advance_frame_and_dispatch();
        return;
    }

}
