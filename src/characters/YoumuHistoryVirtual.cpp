#include <deque>
#include "YoumuObjectRecords.hpp"

namespace th105 {

struct YoumuHistoryBaseView {
    unsigned char unknown_000[0xec];
    float position_x;
    float position_y;
    unsigned char unknown_0f4[0x10];
    signed char facing;
    unsigned char unknown_105[3];
    float center_x;
    float center_y;
    unsigned char unknown_110[0x0c];
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char unknown_130[0x28];
    unsigned collision_frame;
    unsigned char unknown_15c[0x648];

    void update_common_history();
};

typedef char YoumuHistoryBaseView_size[
    sizeof(YoumuHistoryBaseView) == 0x7a4 ? 1 : -1];

struct YoumuHistoryView : YoumuHistoryBaseView {
    YoumuObjectRecord record_7a4;
    std::deque<YoumuObjectRecord> records_7d0;

    void update_history();
};

typedef char YoumuHistoryRecordOffset[
    offsetof(YoumuHistoryView, record_7a4) == 0x7a4 ? 1 : -1];
typedef char YoumuHistoryDequeOffset[
    offsetof(YoumuHistoryView, records_7d0) == 0x7d0 ? 1 : -1];

void YoumuHistoryView::update_history()
{
    record_7a4.identifier_00 = collision_frame;
    record_7a4.x_04 = position_x;
    record_7a4.y_08 = position_y;
    record_7a4.field_0c = center_x;
    record_7a4.field_10 = center_y;
    record_7a4.field_14 = scale_x;
    record_7a4.field_18 = scale_y;
    record_7a4.field_1c = rotation_x;
    record_7a4.field_20 = rotation_y;
    record_7a4.field_24 = rotation_z;
    record_7a4.facing_28 = static_cast<unsigned char>(facing);
    records_7d0.push_front(record_7a4);
    if (records_7d0.size() > 60)
        records_7d0.pop_back();
    record_7a4.phase_29 = 0;
    update_common_history();
}

} // namespace th105
