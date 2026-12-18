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
    YoumuObjectRecord record;
    std::deque<YoumuObjectRecord> records;

    void update_history();
};

typedef char YoumuHistoryRecordOffset[
    offsetof(YoumuHistoryView, record) == 0x7a4 ? 1 : -1];
typedef char YoumuHistoryDequeOffset[
    offsetof(YoumuHistoryView, records) == 0x7d0 ? 1 : -1];

void YoumuHistoryView::update_history()
{
    record.identifier_00 = collision_frame;
    record.x_04 = position_x;
    record.y_08 = position_y;
    record.field_0c = center_x;
    record.field_10 = center_y;
    record.field_14 = scale_x;
    record.field_18 = scale_y;
    record.field_1c = rotation_x;
    record.field_20 = rotation_y;
    record.field_24 = rotation_z;
    record.facing_28 = static_cast<unsigned char>(facing);
    records.push_front(record);
    if (records.size() > 60)
        records.pop_back();
    record.phase_29 = 0;
    update_common_history();
}

} // namespace th105
