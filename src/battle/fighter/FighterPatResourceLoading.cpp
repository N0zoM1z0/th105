#include "battle/collision/Collision.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "assets/FileReaderOperations.hpp"
#include "assets/PatFileReaderOwner.hpp"
#include "assets/PaletteData.hpp"
#include "ui/scene/Title.hpp"
#include <deque>
#include <list>
#include <map>
#include <vector>
#include "battle/animation/PatGroup.cpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);

namespace th105 {

const char *__cdecl character_key_to_name(int character_key);

template<class T> static T &pat_member(void *object, unsigned offset)
{
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(object) + offset);
}

// PatGroup occupies a full deque block; these are the checked iterator's
// reads from the 0x65c deque after an append.
struct PatGroupDequeReadView {
    unsigned unknown_00;
    PatGroup **blocks;
    unsigned map_size;
    unsigned offset_0c;
    unsigned count_10;
};

typedef char PatGroupDequeReadView_layout[
    sizeof(PatGroupDequeReadView) == sizeof(std::deque<PatGroup>) &&
    sizeof(PatGroup) == 0x20 &&
    offsetof(PatGroupDequeReadView, blocks) == 4 &&
    offsetof(PatGroupDequeReadView, map_size) == 8 &&
    offsetof(PatGroupDequeReadView, offset_0c) == 0x0c &&
    offsetof(PatGroupDequeReadView, count_10) == 0x10 ? 1 : -1];

static __forceinline PatGroup &checked_last_pat_group(const PatGroupDequeReadView &q)
{
    unsigned offset = q.offset_0c;
    const unsigned end = offset + q.count_10;
    if (offset > end)
        _invalid_parameter_noinfo();
    unsigned position = end - 1;
    // Use the same freshly read head for both bounds of the decrement.
    offset = q.offset_0c;
    if (position > offset + q.count_10 || position < offset)
        _invalid_parameter_noinfo();
    if (position >= q.offset_0c + q.count_10)
        _invalid_parameter_noinfo();
    if (q.map_size <= position)
        position -= q.map_size;
    return *q.blocks[position];
}

void Character::load_pat_data_and_palette_resources()
{
    const char *const character = character_key_to_name(character_key_330);
    PatFileReaderOwner file;
    char pat_path[260];
    char filename[128];
    wsprintfA(pat_path, "data/character/%s/%s.pat", character, character);
    if (!file.open(pat_path))
        return;

    unsigned char version;
    short texture_count;
    read_file_buffer(file.reader, &version, 1);
    read_file_buffer(file.reader, &texture_count, 2);
    pat_member<std::vector<unsigned> *>(this, 0x130)->assign(texture_count, 0u);
    wsprintfA(filename, "data/character/%s/palette%03d.bmp", character,
              static_cast<int>(pat_member<signed char>(this, 0x335)));
    g_bootstrap_mode.load_palette(filename, &g_texture_palette, 16);
    for (int index = 0; index < texture_count; ++index) {
        char resource_path[260];
        read_file_buffer(file.reader, filename, 128);
        wsprintfA(resource_path, "data/character/%s/%s", character, filename);
        unsigned handle;
        pat_member<std::vector<unsigned> *>(this, 0x130)->at(index) = *g_title_resource_manager.load_texture(
            &handle, resource_path, 0, 0);
    }

    std::list<int> alias_keys;
    std::list<int> alias_targets;
    int entry_count;
    read_file_buffer(file.reader, &entry_count, 4);
    PatGroup *chain_root;
    PatGroup *current;
    for (int entry = 0; entry < entry_count; ++entry) {
        int key;
        read_file_buffer(file.reader, &key, 4);
        switch (key) {
        case -2: {
            PatGroup *previous = &pat_member<std::deque<PatGroup> >(this, 0x65C).back();
            pat_member<std::deque<PatGroup> >(this, 0x65C).push_back(PatGroup());
            current = &checked_last_pat_group(pat_member<PatGroupDequeReadView>(this, 0x65C));
            previous->next = current;
            current->next = chain_root;
            current->previous_18 = previous;
            break;
        }
        case -1: {
            int alias_key;
            int target_key;
            read_file_buffer(file.reader, &alias_key, 4);
            read_file_buffer(file.reader, &target_key, 4);
            alias_keys.push_back(alias_key);
            alias_targets.push_back(target_key);
            continue;
        }
        default: {
            std::map<int, PatGroup *>::iterator found = pat_member<std::map<int, PatGroup *> *>(this, 0x160)->find(key);
            if (found != pat_member<std::map<int, PatGroup *> *>(this, 0x160)->end())
                pat_member<std::map<int, PatGroup *> *>(this, 0x160)->erase(found);
            pat_member<std::deque<PatGroup> >(this, 0x65C).push_back(PatGroup());
            current = &checked_last_pat_group(pat_member<PatGroupDequeReadView>(this, 0x65C));
            current->previous_18 = 0;
            current->next = current;
            chain_root = current;
            pat_member<std::map<int, PatGroup *> *>(this, 0x160)->insert(std::pair<int, PatGroup *>(key, current));
            break;
        }
        }

        read_file_buffer(file.reader, &current->field_10, 2);
        read_file_buffer(file.reader, &current->field_12, 2);
        read_file_buffer(file.reader, &current->suppress_wrap_signal, 1);
        int frame_count;
        read_file_buffer(file.reader, &frame_count, 4);
        current->records.assign(frame_count, PatRecord88());
        for (int frame_index = 0; frame_index < frame_count; ++frame_index) {
            PatRecord88 &frame = current->records[frame_index];
            int texture_index;
            read_file_buffer(file.reader, &texture_index, 4);
            frame.texture_index_bits = static_cast<short>(texture_index);
            read_file_buffer(file.reader, &frame.texture_x_bits, 2);
            read_file_buffer(file.reader, &frame.texture_y_bits, 2);
            read_file_buffer(file.reader, &frame.texture_width_bits, 2);
            read_file_buffer(file.reader, &frame.texture_height_bits, 2);
            read_file_buffer(file.reader, &frame.pivot_x_bits, 2);
            read_file_buffer(file.reader, &frame.pivot_y_bits, 2);
            read_file_buffer(file.reader, &frame.duration_bits, 2);
            read_file_buffer(file.reader, &frame.tag, 1);
            short value;
            if (frame.tag == 2) {
                frame.optional_mode_payload = new PatOptionalModePayload20;
                short mode;
                read_file_buffer(file.reader, &mode, 2);
                switch (mode) {
                case 0: frame.optional_mode_payload->blend_mode = 1; break;
                case 1: frame.optional_mode_payload->blend_mode = 2; break;
                case 2: frame.optional_mode_payload->blend_mode = 3; break;
                }
                read_file_buffer(file.reader, &frame.optional_mode_payload->bytes_04[3], 1);
                read_file_buffer(file.reader, &frame.optional_mode_payload->bytes_04[2], 1);
                read_file_buffer(file.reader, &frame.optional_mode_payload->bytes_04[1], 1);
                read_file_buffer(file.reader, &frame.optional_mode_payload->bytes_04[0], 1);
                read_file_buffer(file.reader, &value, 2);
                const float shared_scale = static_cast<float>(static_cast<double>(value) / 100.0);
                frame.optional_mode_payload->shared_scale_08 = shared_scale;
                frame.optional_mode_payload->shared_scale_0c = frame.optional_mode_payload->shared_scale_08;
                frame.optional_mode_payload->shared_scale_10 = frame.optional_mode_payload->shared_scale_0c;
                read_file_buffer(file.reader, &value, 2);
                frame.optional_mode_payload->scale_14 = static_cast<float>(value);
                read_file_buffer(file.reader, &value, 2);
                frame.optional_mode_payload->scale_18 = static_cast<float>(value);
                read_file_buffer(file.reader, &value, 2);
                frame.optional_mode_payload->scale_1c = static_cast<float>(value);
            }
            read_file_buffer(file.reader, &frame.quantity_1c, 2);
            read_file_buffer(file.reader, &frame.owner_multiplier_per, 2);
            read_file_buffer(file.reader, &frame.quantity_20, 2);
            read_file_buffer(file.reader, &frame.amount_22, 2);
            read_file_buffer(file.reader, &frame.boosted_response_quantity, 2);
            read_file_buffer(file.reader, &frame.threshold_increment, 2);
            read_file_buffer(file.reader, &frame.result_accumulator_increment, 2);
            read_file_buffer(file.reader, &frame.source_hitstop, 2);
            read_file_buffer(file.reader, &frame.target_hitstop, 2);
            read_file_buffer(file.reader, &frame.result_2e, 2);
            read_file_buffer(file.reader, &frame.result_30, 2);
            read_file_buffer(file.reader, &frame.owner_capped_counter_quantity, 2);
            read_file_buffer(file.reader, &frame.amount_34, 2);
            read_file_buffer(file.reader, &frame.action_code, 2);
            read_file_buffer(file.reader, &frame.alternate_action_code, 2);
            read_file_buffer(file.reader, &value, 2);
            frame.response_3c = static_cast<float>(static_cast<double>(value) / 100.0);
            read_file_buffer(file.reader, &value, 2);
            frame.response_40 = static_cast<float>(static_cast<double>(value) / 100.0);
            read_file_buffer(file.reader, &frame.indexed_event, 2);
            read_file_buffer(file.reader, &frame.effect, 2);
            read_file_buffer(file.reader, &pat_member<unsigned short>(&frame, 0x48), 2);
            read_file_buffer(file.reader, &frame.owner_flag_bits, 1);
            read_file_buffer(file.reader, &frame.flags_4c, 4);
            read_file_buffer(file.reader, &frame.flags_50, 4);
            signed char count;
            read_file_buffer(file.reader, &count, 1);
            if (count != 0) {
                frame.primary_collision_box = new LocalAabb;
                read_file_buffer(file.reader, frame.primary_collision_box, 16);
            }
            read_file_buffer(file.reader, &count, 1);
            frame.group_b_collision_boxes.assign(count, LocalAabb());
            for (int index = 0; index < count; ++index) {
                read_file_buffer(file.reader, &frame.group_b_collision_boxes[index], 16);
                // Preserve the observed second checked access after the reader callback.
                frame.group_b_collision_boxes[index];
            }
            read_file_buffer(file.reader, &count, 1);
            frame.group_a_collision_boxes.assign(count, LocalAabb());
            frame.group_a_descriptors.assign(count, static_cast<ShapeWords *>(0));
            for (int index = 0; index < count; ++index) {
                read_file_buffer(file.reader, &frame.group_a_collision_boxes[index], 16);
                signed char has_pointer;
                read_file_buffer(file.reader, &has_pointer, 1);
                if (has_pointer != 0) {
                    frame.group_a_descriptors[index] = new ShapeWords;
                    read_file_buffer(file.reader, frame.group_a_descriptors[index], 16);
                }
            }
            if ((frame.flags_4c & 0x01000000u) != 0)
                frame.group_b_collision_boxes = frame.group_a_collision_boxes;
        }
    }
    while (!alias_targets.empty()) {
        std::map<int, PatGroup *>::iterator found = pat_member<std::map<int, PatGroup *> *>(this, 0x160)->find(alias_targets.back());
        if (found != pat_member<std::map<int, PatGroup *> *>(this, 0x160)->end())
            pat_member<std::map<int, PatGroup *> *>(this, 0x160)->insert(std::pair<int, PatGroup *>(alias_keys.back(), found->second));
        alias_keys.pop_back();
        alias_targets.pop_back();
    }
}

} // namespace th105

// The generated record-vector insertion needs the temporary destructor's
// definition in this TU for its normal and exceptional cleanup paths.
#ifndef TH105_PAT_RECORD_LIFETIME_ELSEWHERE
#include "battle/animation/PatRecordLifetime.cpp"
#endif
