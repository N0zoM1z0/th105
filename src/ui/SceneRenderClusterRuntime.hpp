#pragma once

#include "battle/ScriptCommandRegistry.hpp"
#include "ui/RenderTimeline.hpp"
#include "ui/SceneTimelineEntries.hpp"
#include <list>
#include <map>
#include <string>

namespace th105 {

// Opening and Ending own this same timeline. Each operation uses the actual
// collection types so the constructor, loader, renderer and teardown can link.
class SceneRenderCluster {
public:
    SceneRenderCluster();
    ~SceneRenderCluster();

    bool load_script(const char *path);
    bool update_451400();
    void render();
    void cleanup_452e60();
    void register_builtin_commands();

    float apply_easing(int mode, float value);
    void interpolate_scene_byte_4501b0(
        unsigned char *output, unsigned char *current,
        const SceneInterpolationEntry24 *entry, unsigned int elapsed);
    void interpolate_scene_float_450290(
        float *output, float *current,
        const SceneInterpolationEntry24 *entry, unsigned int elapsed);

    int bpm_00;
    unsigned start_tick_04, elapsed_08, end_time_0c;
    unsigned previous_tick_10, accumulated_time_14;
    CScript script_18;
    std::map<int, RenderTimelineEntry *> objects_4c;
    std::list<RenderTimelineEntry> records_58;
    SceneTimelineEntries values_64;
    std::string path_70;
    unsigned int field_8c;
    unsigned char flag_90;
    unsigned char flag_91;
    unsigned char flag_92;
    unsigned char ending_alpha_93;
};

typedef char SceneRenderCluster_size[sizeof(SceneRenderCluster) == 0x94 ? 1 : -1];
typedef char SceneRenderCluster_script[offsetof(SceneRenderCluster, script_18) == 0x18 ? 1 : -1];
typedef char SceneRenderCluster_objects[offsetof(SceneRenderCluster, objects_4c) == 0x4c ? 1 : -1];
typedef char SceneRenderCluster_records[offsetof(SceneRenderCluster, records_58) == 0x58 ? 1 : -1];
typedef char SceneRenderCluster_values[offsetof(SceneRenderCluster, values_64) == 0x64 ? 1 : -1];
typedef char SceneRenderCluster_path[offsetof(SceneRenderCluster, path_70) == 0x70 ? 1 : -1];
typedef char SceneRenderCluster_flag[offsetof(SceneRenderCluster, flag_92) == 0x92 ? 1 : -1];

} // namespace th105
