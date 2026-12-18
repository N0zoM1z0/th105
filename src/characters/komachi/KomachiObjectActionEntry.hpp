#ifndef TH105_KOMACHI_OBJECT_ACTION_ENTRY_HPP
#define TH105_KOMACHI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

struct KomachiEntryMotionView {
    unsigned char base_000;
    void set_components(float angle, float magnitude);
};

// Pointer-only primary-vtable view. Never construct or embed this receiver.
class KomachiObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void initialize_action_entry();

    void continue_action_980();
    void replace_secondary(int key, float half_width, int subdivisions, int bands, int blend);
    float stage_height();
    void *spawn_parented(int action, float x, float y, unsigned char facing,
                         int layer, const unsigned *words, int count);
    void *spawn_unparented(int action, float x, float y, unsigned char facing,
                           int layer, const unsigned *words, int count);

    KomachiEntryMotionView sprite_state;
    unsigned char pad_005[0xe7];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x8];
    unsigned char facing;
    unsigned char pad_105[0xe];
    unsigned char color_alpha;
    unsigned char pad_114[0x8];
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    unsigned char pad_140[0x4];
    int sequence_time;
    unsigned char pad_148[0x34];
    unsigned char skill_index;
    unsigned char pad_17d[0x7];
    unsigned char remaining_hits;
    unsigned char pad_185[0x1bb];
    float *spawn_params;
    unsigned char pad_344[0x20];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char pad_36e[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    short graze_count;
    short work_short_5;
};

typedef char CheckKomachiEntry_x_ec[offsetof(KomachiObjectEntryView, position_x) == 0xec ? 1 : -1];
typedef char CheckKomachiEntry_facing_104[offsetof(KomachiObjectEntryView, facing) == 0x104 ? 1 : -1];
typedef char CheckKomachiEntry_alpha_113[offsetof(KomachiObjectEntryView, color_alpha) == 0x113 ? 1 : -1];
typedef char CheckKomachiEntry_rotation_12c[offsetof(KomachiObjectEntryView, rotation_z) == 0x12c ? 1 : -1];
typedef char CheckKomachiEntry_action_id_13c[offsetof(KomachiObjectEntryView, current_action) == 0x13c ? 1 : -1];
typedef char CheckKomachiEntry_time_counter_144[offsetof(KomachiObjectEntryView, sequence_time) == 0x144 ? 1 : -1];
typedef char CheckKomachiEntry_byte_184[offsetof(KomachiObjectEntryView, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckKomachiEntry_params_340[offsetof(KomachiObjectEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckKomachiEntry_word_364[offsetof(KomachiObjectEntryView, work_short_0) == 0x364 ? 1 : -1];
typedef char CheckKomachiEntry_field_370[offsetof(KomachiObjectEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char CheckKomachiEntry_word_386[offsetof(KomachiObjectEntryView, work_short_5) == 0x386 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
unsigned __cdecl mt19937_next_u32();
extern int g_battle_difficulty;

} // namespace th105

#endif
