#include "battle/collision/Collision.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "assets/FileReaderOperations.hpp"
#include "assets/PatFileReaderOwner.hpp"
#include "assets/CBitmapData.hpp"
#include "assets/PaletteData.hpp"
#include "ui/scene/Title.hpp"
#include "engine/CRenderer.hpp"
#include <deque>
#include <list>
#include <map>
#include <vector>
#include "battle/animation/PatGroup.cpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);

namespace th105 {

const char *__cdecl character_key_to_name(int character_key);

typedef char PatActionOffsetAndOwnerFlags[
    offsetof(CharacterFrameData, airborne_hit_action) == 0x36 &&
    offsetof(CharacterFrameData, ground_hit_action_override) == 0x38 &&
    offsetof(CharacterFrameData, reaction_action_offset) == 0x48 &&
    offsetof(CharacterFrameData, owner_combo_modifier_bits) == 0x49 ? 1 : -1];

// PatGroup occupies a full deque block; these are the checked iterator's
// reads from the 0x65c deque after an append.
struct PatGroupDequeReadView {
    unsigned allocator;
    PatGroup **block_map;
    unsigned map_capacity;
    unsigned first_element_offset;
    unsigned element_count;
};

typedef char PatGroupDequeReadView_layout[
    sizeof(PatGroupDequeReadView) == sizeof(std::deque<PatGroup>) &&
    sizeof(PatGroup) == 0x20 &&
    offsetof(PatGroupDequeReadView, block_map) == 4 &&
    offsetof(PatGroupDequeReadView, map_capacity) == 8 &&
    offsetof(PatGroupDequeReadView, first_element_offset) == 0x0c &&
    offsetof(PatGroupDequeReadView, element_count) == 0x10 ? 1 : -1];

static __forceinline PatGroup &checked_last_pat_group(const std::deque<PatGroup> &groups)
{
    const PatGroupDequeReadView &q =
        reinterpret_cast<const PatGroupDequeReadView &>(groups);
    unsigned offset = q.first_element_offset;
    const unsigned end = offset + q.element_count;
    if (offset > end)
        _invalid_parameter_noinfo();
    unsigned position = end - 1;
    // Use the same freshly read head for both bounds of the decrement.
    offset = q.first_element_offset;
    if (position > offset + q.element_count || position < offset)
        _invalid_parameter_noinfo();
    if (position >= q.first_element_offset + q.element_count)
        _invalid_parameter_noinfo();
    if (q.map_capacity <= position)
        position -= q.map_capacity;
    return *q.block_map[position];
}

void Character::load_pat_data_and_palette_resources()
{
    const char *const character = character_key_to_name(character_key);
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
    texture_handles->assign(texture_count, DesignTextureHandle());
    wsprintfA(filename, "data/character/%s/palette%03d.bmp", character,
              static_cast<int>(static_cast<signed char>(palette)));
    g_bootstrap_mode.load_palette(filename, &g_texture_palette, BitmapArgb1555);
    for (int index = 0; index < texture_count; ++index) {
        char resource_path[260];
        read_file_buffer(file.reader, filename, 128);
        wsprintfA(resource_path, "data/character/%s/%s", character, filename);
        texture_handles->at(index) =
            g_title_resource_manager.load_texture(resource_path, 0, 0);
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
        case PAT_APPEND_SEQUENCE_BLOCK: {
            PatGroup *previous = &pat_groups.back();
            pat_groups.push_back(PatGroup());
            current = &checked_last_pat_group(pat_groups);
            previous->next_block = current;
            current->next_block = chain_root;
            current->previous_block = previous;
            break;
        }
        case PAT_ACTION_ALIAS: {
            int alias_key;
            int target_key;
            read_file_buffer(file.reader, &alias_key, 4);
            read_file_buffer(file.reader, &target_key, 4);
            alias_keys.push_back(alias_key);
            alias_targets.push_back(target_key);
            continue;
        }
        default: {
            std::map<int, PatGroup *>::iterator found = attack_state.action_tree->find(key);
            if (found != attack_state.action_tree->end())
                attack_state.action_tree->erase(found);
            pat_groups.push_back(PatGroup());
            current = &checked_last_pat_group(pat_groups);
            current->previous_block = 0;
            current->next_block = current;
            chain_root = current;
            attack_state.action_tree->insert(std::pair<int, PatGroup *>(key, current));
            break;
        }
        }

        read_file_buffer(file.reader, &current->command_gate_or_clash_value, 2);
        read_file_buffer(file.reader, &current->input_window_or_clash_rank, 2);
        read_file_buffer(file.reader, &current->suppress_wrap_signal, 1);
        int frame_count;
        read_file_buffer(file.reader, &frame_count, 4);
        current->records.assign(frame_count, CharacterFrameData());
        for (int frame_index = 0; frame_index < frame_count; ++frame_index) {
            CharacterFrameData &frame = current->records[frame_index];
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
            read_file_buffer(file.reader, &frame.render_style, 1);
            short value;
            if (frame.render_style == PAT_FRAME_CUSTOM_RENDER) {
                frame.render_options = new PatFrameRenderOptions;
                short mode;
                read_file_buffer(file.reader, &mode, 2);
                switch (mode) {
                case PAT_BLEND_ALPHA: frame.render_options->blend_mode = RenderBlendAlpha; break;
                case PAT_BLEND_ADDITIVE: frame.render_options->blend_mode = RenderBlendAdditive; break;
                case PAT_BLEND_REVERSE_SUBTRACT: frame.render_options->blend_mode = RenderBlendReverseSubtract; break;
                }
                read_file_buffer(file.reader, &frame.render_options->tint_alpha, 1);
                read_file_buffer(file.reader, &frame.render_options->tint_red, 1);
                read_file_buffer(file.reader, &frame.render_options->tint_green, 1);
                read_file_buffer(file.reader, &frame.render_options->tint_blue, 1);
                read_file_buffer(file.reader, &value, 2);
                const float shared_scale = static_cast<float>(static_cast<double>(value) / 100.0);
                frame.render_options->scale_x = shared_scale;
                frame.render_options->scale_y = frame.render_options->scale_x;
                frame.render_options->scale_z = frame.render_options->scale_y;
                read_file_buffer(file.reader, &value, 2);
                frame.render_options->rotation_x = static_cast<float>(value);
                read_file_buffer(file.reader, &value, 2);
                frame.render_options->rotation_y = static_cast<float>(value);
                read_file_buffer(file.reader, &value, 2);
                frame.render_options->rotation_z = static_cast<float>(value);
            }
            read_file_buffer(file.reader, &frame.base_hit_damage, 2);
            read_file_buffer(file.reader, &frame.combo_rate_per_thousand, 2);
            read_file_buffer(file.reader, &frame.base_chip_damage, 2);
            read_file_buffer(file.reader, &frame.guard_spirit_damage, 2);
            read_file_buffer(file.reader, &frame.target_untech_frames, 2);
            read_file_buffer(file.reader, &frame.hit_reaction_gain, 2);
            read_file_buffer(file.reader, &frame.hit_limit_gain, 2);
            read_file_buffer(file.reader, &frame.source_hitstop, 2);
            read_file_buffer(file.reader, &frame.target_hitstop, 2);
            read_file_buffer(file.reader, &frame.source_guard_hitstop, 2);
            read_file_buffer(file.reader, &frame.target_guard_hitstop, 2);
            read_file_buffer(file.reader, &frame.hit_card_gain, 2);
            read_file_buffer(file.reader, &frame.guard_card_gain, 2);
            read_file_buffer(file.reader, &frame.airborne_hit_action, 2);
            read_file_buffer(file.reader, &frame.ground_hit_action_override, 2);
            read_file_buffer(file.reader, &value, 2);
            frame.target_hit_velocity_x = static_cast<float>(static_cast<double>(value) / 100.0);
            read_file_buffer(file.reader, &value, 2);
            frame.target_hit_velocity_y = static_cast<float>(static_cast<double>(value) / 100.0);
            read_file_buffer(file.reader, &frame.indexed_event, 2);
            read_file_buffer(file.reader, &frame.effect, 2);
            // The file stores a word here, then a separate combo-modifier byte.
            read_file_buffer(file.reader, reinterpret_cast<unsigned char *>(&frame) +
                             offsetof(CharacterFrameData, reaction_action_offset), 2);
            read_file_buffer(file.reader, &frame.owner_combo_modifier_bits, 1);
            read_file_buffer(file.reader, &frame.state_flags, 4);
            read_file_buffer(file.reader, &frame.attack_flags, 4);
            signed char count;
            read_file_buffer(file.reader, &count, 1);
            if (count != 0) {
                frame.primary_collision_box = new LocalAabb;
                read_file_buffer(file.reader, frame.primary_collision_box, 16);
            }
            read_file_buffer(file.reader, &count, 1);
            frame.local_hurt_boxes.assign(count, LocalAabb());
            for (int index = 0; index < count; ++index) {
                read_file_buffer(file.reader, &frame.local_hurt_boxes[index], 16);
                // Preserve the observed second checked access after the reader callback.
                frame.local_hurt_boxes[index];
            }
            read_file_buffer(file.reader, &count, 1);
            frame.local_attack_boxes.assign(count, LocalAabb());
            frame.attack_box_descriptors.assign(count, static_cast<ShapeWords *>(0));
            for (int index = 0; index < count; ++index) {
                read_file_buffer(file.reader, &frame.local_attack_boxes[index], 16);
                signed char has_pointer;
                read_file_buffer(file.reader, &has_pointer, 1);
                if (has_pointer != 0) {
                    frame.attack_box_descriptors[index] = new ShapeWords;
                    read_file_buffer(file.reader, frame.attack_box_descriptors[index], 16);
                }
            }
            if ((frame.state_flags & PatCopyAttackBoxesToHurtBoxes) != 0)
                frame.local_hurt_boxes = frame.local_attack_boxes;
        }
    }
    while (!alias_targets.empty()) {
        std::map<int, PatGroup *>::iterator found = attack_state.action_tree->find(alias_targets.back());
        if (found != attack_state.action_tree->end())
            attack_state.action_tree->insert(std::pair<int, PatGroup *>(alias_keys.back(), found->second));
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
