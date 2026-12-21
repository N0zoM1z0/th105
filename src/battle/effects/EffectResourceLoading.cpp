#include "battle/effects/EffectManager.hpp"
#include "assets/PatFileReaderOwner.hpp"
#ifndef TH105_PAT_RECORD_LIFETIME_ELSEWHERE
#include "battle/animation/PatRecordLifetime.cpp"
#endif
#include "assets/FileReaderOperations.hpp"
#include "ui/scene/Title.hpp"
#include "engine/RenderModeManager.hpp"
#include "platform/SystemUtilities.hpp"
#include <deque>
#include <list>
#include <map>
#include <cstring>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);
namespace th105 {
typedef char effect_frame_size[sizeof(FrameData) == 0x1c ? 1 : -1];
} // namespace th105

using namespace th105;

template <typename ObjectType>
void CEffectManager<ObjectType>::load_effect_resource(const char *path)
{
    PatFileReaderOwner file;
    if (!file.open(path))
        return;
    char directory[260];
    g_module_path_text.split_path_components(const_cast<char *>(path), directory, 0);
    unsigned char version;
    short texture_count;
    read_file_buffer(file.reader, &version, 1);
    read_file_buffer(file.reader, &texture_count, 2);
    resources_64.assign(texture_count, DesignTextureHandle());
    for (int index = 0; index < texture_count; ++index) {
        char filename[128];
        char resource_path[260];
        read_file_buffer(file.reader, filename, 128);
        wsprintfA(resource_path, "%s%s", directory, filename);
        resources_64.at(index) =
            g_title_resource_manager.load_texture(resource_path, 0, 0);
    }
    std::list<int> alias_keys;
    std::list<int> alias_targets;
    int entry_count;
    read_file_buffer(file.reader, &entry_count, 4);
    EffectResourceGroup *chain_root;
    EffectResourceGroup *current;
    for (int entry = 0; entry < entry_count; ++entry) {
        int key;
        read_file_buffer(file.reader, &key, 4);
        switch (key) {
        case PAT_APPEND_SEQUENCE_BLOCK: {
            EffectResourceGroup *previous = &owned.back();
            owned.push_back(EffectResourceGroup());
            current = &owned.back();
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
            std::map<int, EffectResourceGroup *>::iterator found = lookup.find(key);
            if (found != lookup.end())
                lookup.erase(found);
            owned.push_back(EffectResourceGroup());
            current = &owned.back();
            current->previous_block = 0;
            current->next_block = current;
            chain_root = current;
            lookup.insert(std::pair<int, EffectResourceGroup *>(key, current));
            break;
        }
        }
        read_file_buffer(file.reader, &current->suppress_wrap_signal, 1);
        int frame_count;
        read_file_buffer(file.reader, &frame_count, 4);
        current->frames.assign(frame_count, FrameData());
        for (int frame_index = 0; frame_index < frame_count; ++frame_index) {
            FrameData &frame = current->frames[frame_index];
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
                short value;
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
        }
    }
    while (!alias_targets.empty()) {
        std::map<int, EffectResourceGroup *>::iterator found = lookup.find(alias_targets.back());
        if (found != lookup.end())
            lookup.insert(std::pair<int, EffectResourceGroup *>(alias_keys.back(), found->second));
        alias_keys.pop_back();
        alias_targets.pop_back();
    }
}

template void CEffectManager<CSelectObject>::load_effect_resource(const char *);
template void CEffectManager<WeatherEffectObject>::load_effect_resource(const char *);
template void CEffectManager<EffectObject>::load_effect_resource(const char *);
template void CEffectManager<InfoEffectObject>::load_effect_resource(const char *);
