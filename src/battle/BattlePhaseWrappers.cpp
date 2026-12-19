#include "battle/collision/Collision.hpp"
#include "battle/BattleCamera.hpp"

namespace th105 {

struct FighterPhaseContext;
extern FighterPhaseContext *g_fighter_phase_context;
void __fastcall run_active_character_and_owned_object_callbacks(void *context);
void __fastcall commit_fighter_physics_status_timers(void *context);

void __cdecl run_global_fighter_action_owned_object_phase()
{
    run_active_character_and_owned_object_callbacks(g_fighter_phase_context);
}

void __cdecl run_global_fighter_position_status_timer_phase()
{
    commit_fighter_physics_status_timers(g_fighter_phase_context);
}

namespace {

struct PostUpdateContextView;
typedef void (__thiscall *PostUpdateCallback)(PostUpdateContextView *context);

struct PostUpdateContextView {
    PostUpdateCallback *vtable;
    unsigned unknown_04;
    unsigned clear;
};

struct InfoManagerVirtualView;
typedef void (__thiscall *InfoManagerCallback)(InfoManagerVirtualView *manager);

struct InfoManagerVirtualView {
    InfoManagerCallback *vtable;
};

} // namespace

void __fastcall run_post_update_callbacks_and_global_state(void *raw_context)
{
    PostUpdateContextView *context =
        static_cast<PostUpdateContextView *>(raw_context);
    context->vtable[15](context);
    context->clear = 0;

    InfoManagerVirtualView *manager =
        reinterpret_cast<InfoManagerVirtualView *>(g_info_manager);
    manager->vtable[4](manager);

    g_battle_camera.compute_target();
    g_battle_camera.follow_target();
}

} // namespace th105
