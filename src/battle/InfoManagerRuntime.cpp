#include "InfoManager.hpp"
#include "../engine/RenderModeManager.hpp"

namespace th105 {

float __cdecl lookup_orientation_cosine(int angle);
extern short g_info_mode_value_6fa88c;
extern int g_fighter_state_4b8_default;

struct InfoRuntimeUiGate {
    unsigned char reserved_000[0x14];
    unsigned char enabled_14;
};

struct InfoEffectRuntimeView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void slot_14();
    virtual void set_phase(int phase);
};

struct Renderable2DView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void slot_14();
    virtual void slot_18();
    virtual void render(float x, float y);
};

static __forceinline unsigned char *bytes(void *manager)
{
    return reinterpret_cast<unsigned char *>(manager);
}


void CInfoManagerNormal::update_info()
{
    InfoLongRecord154Runtime *long_record = long_records_1d4;
    InfoShortRecord34Runtime *short_record = short_records_16c;
    BattleInfoRecordF8 *battle_record = records_498;
    for (int count = 2; count != 0; --count) {
        battle_record->update_runtime_46ff30();
        short_record->update_46ac30();
        long_record->update_4327c0();
        ++short_record;
        ++battle_record;
        ++long_record;
    }

    *reinterpret_cast<float *>(bytes(this) + 0x488) =
        static_cast<float>(g_info_mode_value_6fa88c) / 10.0f;
    reinterpret_cast<InfoRuntimeUiGate *>(
        *reinterpret_cast<void **>(bytes(this) + 0x48c))->enabled_14 =
        g_fighter_state_4b8_default == 16;
    reinterpret_cast<InfoRuntimeUiGate *>(
        *reinterpret_cast<void **>(bytes(this) + 0x490))->enabled_14 =
        g_fighter_state_4b8_default != 16;
    reinterpret_cast<InfoEffectRuntimeView *>(bytes(this) + 0x04)->slot_14();
    ++*reinterpret_cast<int *>(bytes(this) + 0x484);
}

void CInfoManagerStory::update_info()
{
    record_498.update_runtime_46ff30();
    record_590.update_story_471930();

    InfoLongRecord154Runtime *long_record = long_records_1d4;
    InfoShortRecord34Runtime *short_record = short_records_16c;
    for (int count = 2; count != 0; --count) {
        short_record->update_46ac30();
        long_record->update_4327c0();
        ++short_record;
        ++long_record;
    }

    reinterpret_cast<InfoEffectRuntimeView *>(bytes(this) + 0x04)->slot_14();
    ++*reinterpret_cast<int *>(bytes(this) + 0x484);
}

void CInfoManagerStory::bind_story_values_471d00()
{
    record_590.bind_story_values_471a80();
}

void CInfoManagerStory::render_info()
{
    g_render_mode_manager.set_state_22(1);
    g_render_mode_manager.set_blend_mode(1);

    const float shift = static_cast<float>(
        (1.0f - lookup_orientation_cosine(
            *reinterpret_cast<int *>(bytes(this) + 0x494) * 3)) * 200.0);
    const float negative_shift = -shift;

    (*reinterpret_cast<Renderable2DView **>(bytes(this) + 0x47c))
        ->render(0.0f, negative_shift);
    (*reinterpret_cast<Renderable2DView **>(bytes(this) + 0x480))
        ->render(640.0f, negative_shift);
    reinterpret_cast<Renderable2DView *>(bytes(this) + 0x98)
        ->render(0.0f, negative_shift);
    reinterpret_cast<Renderable2DView *>(bytes(this) + 0xcc)
        ->render(0.0f, shift);

    InfoEffectRuntimeView *effect =
        reinterpret_cast<InfoEffectRuntimeView *>(bytes(this) + 0x04);
    effect->set_phase(2);
    short_records_16c[0].render_46a800();
    short_records_16c[1].render_46a800();
    record_498.render_470710(shift);
    record_590.render(shift);
    long_records_1d4[0].render_4325c0();
    long_records_1d4[1].render_4325c0();
    effect->set_phase(1);
    effect->set_phase(0);
}

} // namespace th105
