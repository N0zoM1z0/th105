#include <stddef.h>
namespace th105 {

struct FighterSparseResetView {
    unsigned char reserved_000[0x4b0];
    unsigned short word_4b0;
    unsigned short weather_seal_time;
    unsigned char reserved_4b4[2];
    unsigned char byte_4b6;
    unsigned char reserved_4b7[0x16d];
    unsigned char bytes_624[4];
    unsigned char reserved_628[0x108];
    unsigned short work_short_0;
    unsigned short work_short_1;
    unsigned short work_short_2;
    unsigned short work_short_3;
    unsigned short work_short_4;
    unsigned char reserved_73a[2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    unsigned char work_flag_0;
    unsigned char work_flag_1;
    unsigned char work_flag_2;
    unsigned char limit_effect_shown;
    unsigned char skill_cancel_0;
    unsigned char skill_cancel_1;
    unsigned char skill_cancel_2;
    unsigned char skill_cancel_3;
    unsigned char skill_cancel_4;
    unsigned char seal_aura_active;
    unsigned char opponent_in_spell;
    unsigned char reserved_75b;
    unsigned seal_aura_period;
    unsigned seal_aura_duration;
    unsigned short control_word_0;
    unsigned short control_word_1;
    unsigned short control_delay;
    unsigned short control_phase;
    unsigned short control_step;
    unsigned short control_count;
    unsigned short control_word_2;
    unsigned short word_772;
    unsigned short word_774;
    unsigned short word_776;
    float motion_x;
    float motion_y;
    float policy_x;
    float policy_y;
    float policy_scale;
    unsigned expiry_flag;
    unsigned dword_790;
    unsigned dword_794;
    unsigned dword_798;
    unsigned short word_79c;
    unsigned char reserved_79e[2];
    unsigned short default_center_x;
    unsigned short default_center_y;

    void reset_base_460200();
    int reset_sparse_4776d0();
};

typedef char FighterSparseResetView_size[sizeof(FighterSparseResetView)==0x7a4?1:-1];
typedef char FighterSparseResetView_f73c[offsetof(FighterSparseResetView,work_float_0)==0x73c?1:-1];
typedef char FighterSparseResetView_w7a0[offsetof(FighterSparseResetView,default_center_x)==0x7a0?1:-1];

int FighterSparseResetView::reset_sparse_4776d0()
{
    reset_base_460200();
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_short_0 = 0;
    work_float_2 = 0.0f;
    work_short_1 = 0;
    work_float_3 = 0.0f;
    work_short_2 = 0;
    work_float_4 = 0.0f;
    work_short_3 = 0;
    motion_x = 0.0f;
    work_short_4 = 0;
    motion_y = 0.0f;
    work_flag_0 = 0;
    policy_x = 0.0f;
    control_word_1 = 0;
    policy_y = 0.0f;
    control_delay = 0;
    policy_scale = 0.0f;
    control_word_0 = 0;
    control_phase = 0;
    control_step = 0;
    control_count = 0;
    control_word_2 = 0;
    word_772 = 0;
    word_774 = 0;
    default_center_x = 0;
    default_center_y = 0;
    word_4b0 = 0;
    weather_seal_time = 0;
    work_flag_1 = 0;
    limit_effect_shown = 0;
    work_flag_2 = 0;
    skill_cancel_0 = 0;
    skill_cancel_1 = 0;
    skill_cancel_2 = 0;
    skill_cancel_3 = 0;
    skill_cancel_4 = 0;
    seal_aura_active = 0;
    opponent_in_spell = 0;
    word_776 = 0;
    byte_4b6 = 0;
    seal_aura_period = 0;
    seal_aura_duration = 0;
    bytes_624[0] = 0;
    bytes_624[1] = 0;
    bytes_624[2] = 0;
    bytes_624[3] = 0;
    expiry_flag = 0;
    dword_790 = 0;
    dword_794 = 0;
    dword_798 = 0;
    word_79c = 0;
    return 0;
}

} // namespace th105
