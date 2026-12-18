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
    unsigned short word_764;
    unsigned short word_766;
    unsigned short word_768;
    unsigned short word_76a;
    unsigned short word_76c;
    unsigned short word_76e;
    unsigned short word_770;
    unsigned short word_772;
    unsigned short word_774;
    unsigned short word_776;
    float float_778;
    float float_77c;
    float float_780;
    float float_784;
    float float_788;
    unsigned dword_78c;
    unsigned dword_790;
    unsigned dword_794;
    unsigned dword_798;
    unsigned short word_79c;
    unsigned char reserved_79e[2];
    unsigned short word_7a0;
    unsigned short word_7a2;

    void reset_base_460200();
    int reset_sparse_4776d0();
};

typedef char FighterSparseResetView_size[sizeof(FighterSparseResetView)==0x7a4?1:-1];
typedef char FighterSparseResetView_f73c[offsetof(FighterSparseResetView,work_float_0)==0x73c?1:-1];
typedef char FighterSparseResetView_w7a0[offsetof(FighterSparseResetView,word_7a0)==0x7a0?1:-1];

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
    float_778 = 0.0f;
    work_short_4 = 0;
    float_77c = 0.0f;
    work_flag_0 = 0;
    float_780 = 0.0f;
    word_766 = 0;
    float_784 = 0.0f;
    word_768 = 0;
    float_788 = 0.0f;
    word_764 = 0;
    word_76a = 0;
    word_76c = 0;
    word_76e = 0;
    word_770 = 0;
    word_772 = 0;
    word_774 = 0;
    word_7a0 = 0;
    word_7a2 = 0;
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
    dword_78c = 0;
    dword_790 = 0;
    dword_794 = 0;
    dword_798 = 0;
    word_79c = 0;
    return 0;
}

} // namespace th105
