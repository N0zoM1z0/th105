#include "FighterPhaseContext.hpp"
#include "FighterPhaseRenderState.hpp"
#include "FighterEmbeddedStateRuntime.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

extern signed char g_fighter_phase_order_flag;

struct FighterPhaseSubobjectView {
    virtual void slot_00() = 0;
    virtual void slot_01() = 0;
    virtual void slot_02() = 0;
    virtual void slot_03() = 0;
    virtual void slot_04() = 0;
    virtual void phase_05(int value) = 0;
    virtual void phase_06() = 0;
};

struct FighterPhaseObjectView {
    virtual void slot_00() = 0;
    virtual void slot_01() = 0;
    virtual void slot_02() = 0;
    virtual void slot_03() = 0;
    virtual void slot_04() = 0;
    virtual void slot_05() = 0;
    virtual void slot_06() = 0;
    virtual void slot_07() = 0;
    virtual void slot_08() = 0;
    virtual void slot_09() = 0;
    virtual void slot_0a() = 0;
    virtual void phase_vslot_0b() = 0;
    virtual void phase_vslot_0c() = 0;

    short current_action() const
    {
        return *reinterpret_cast<const short *>(
            reinterpret_cast<const unsigned char *>(this) + 0x13c);
    }

    FighterPhaseSubobjectView *subobject_658()
    {
        return *reinterpret_cast<FighterPhaseSubobjectView **>(
            reinterpret_cast<unsigned char *>(this) + 0x658);
    }

    FighterPhaseRenderState *render_state()
    {
        return reinterpret_cast<FighterPhaseRenderState *>(
            reinterpret_cast<unsigned char *>(this) + 0x674);
    }

    FighterEmbeddedState3d0Runtime *finalize_state_3d0()
    {
        return reinterpret_cast<FighterEmbeddedState3d0Runtime *>(
            reinterpret_cast<unsigned char *>(this) + 0x3d0);
    }
};

void FighterPhaseContext::phase_463820()
{
    if (fighters[1]->current_action() >= 300) {
        if (fighters[0]->current_action() < 300)
            g_fighter_phase_order_flag = 1;
    } else {
        if (fighters[0]->current_action() >= 300)
            g_fighter_phase_order_flag = 0;
    }

    g_render_mode_manager.set_gate_states(1, 1);
    g_render_mode_manager.set_state_23(8);

    fighters[1 - g_fighter_phase_order_flag]->phase_vslot_0b();
    fighters[g_fighter_phase_order_flag]->phase_vslot_0b();

    g_render_mode_manager.set_gate_states(0, 0);
    for (unsigned i = 2; i < fighters.size(); ++i)
        fighters[i]->phase_vslot_0b();
}

void FighterPhaseContext::phase_463970()
{
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->subobject_658()->phase_06();
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->phase_vslot_0c();
}

void FighterPhaseContext::phase_463a00(int value)
{
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->subobject_658()->phase_05(value);
}

void FighterPhaseContext::phase_463a60()
{
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->render_state()->render_45aa00();
}

void FighterPhaseContext::phase_463ab0()
{
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->finalize_state_3d0()->phase_4653f0();
}

} // namespace th105
