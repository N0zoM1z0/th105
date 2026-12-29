#pragma once

#include "battle/scenario/ScriptCommandRegistry.hpp"
#include "ui/scene/RenderTimeline.hpp"
#include "ui/scene/SceneTimelineEntries.hpp"
#include <list>
#include <map>
#include <string>

namespace th105 {

// Opening and Ending own this same timeline. Each operation uses the actual
// collection types so the constructor, loader, renderer and teardown can link.
// How a timeline value approaches its end.
enum EasingMode {
    EasingLinear = 0,
    EasingSineIn = 1,  // starts slowly
    EasingSineOut = 2, // ends slowly
};

class SceneTimelinePlayer {
public:
    SceneTimelinePlayer();
    ~SceneTimelinePlayer();

    bool load_script(const char *path);
    bool advance_timeline();
    void render();
    void clear_timeline_content();
    void register_builtin_commands();

    float apply_easing(int mode, float value);
    void interpolate_scene_byte(unsigned char *output, unsigned char *base,
                                const SceneInterpolationEntry *entry, unsigned int elapsed_ms);
    void interpolate_scene_float(float *output, float *base, const SceneInterpolationEntry *entry,
                                 unsigned int elapsed_ms);

    int bpm;
    unsigned playback_start_ms;
    unsigned smoothed_elapsed_ms;
    unsigned timeline_end_ms;
    unsigned tempo_anchor_beat;
    unsigned tempo_anchor_ms;
    CScript timeline_script;
    // The map borrows entries owned by the list.
    std::map<int, RenderTimelineEntry *> pictures_by_id;
    std::list<RenderTimelineEntry> pictures_in_draw_order;
    SceneTimelineEntries pending_timeline_events;
    std::string bgm_path;
    unsigned int notify_fired;
    unsigned char staff_roll_active;
    unsigned char ending_script_active;
    unsigned char ending_fade_out_requested;
    unsigned char ending_alpha;
};

typedef char SceneTimelinePlayer_size[sizeof(SceneTimelinePlayer) == 0x94 ? 1 : -1];
typedef char
    SceneTimelinePlayer_script[offsetof(SceneTimelinePlayer, timeline_script) == 0x18 ? 1 : -1];
typedef char
    SceneTimelinePlayer_pictures_by_id[offsetof(SceneTimelinePlayer, pictures_by_id) == 0x4c ? 1
                                                                                             : -1];
typedef char SceneTimelinePlayer_pictures_in_draw_order
    [offsetof(SceneTimelinePlayer, pictures_in_draw_order) == 0x58 ? 1 : -1];
typedef char SceneTimelinePlayer_pending_timeline_events
    [offsetof(SceneTimelinePlayer, pending_timeline_events) == 0x64 ? 1 : -1];
typedef char SceneTimelinePlayer_bgm_path[offsetof(SceneTimelinePlayer, bgm_path) == 0x70 ? 1 : -1];
typedef char
    SceneTimelinePlayer_clocks[offsetof(SceneTimelinePlayer, playback_start_ms) == 0x04 &&
                                       offsetof(SceneTimelinePlayer, smoothed_elapsed_ms) == 0x08 &&
                                       offsetof(SceneTimelinePlayer, timeline_end_ms) == 0x0c &&
                                       offsetof(SceneTimelinePlayer, tempo_anchor_beat) == 0x10 &&
                                       offsetof(SceneTimelinePlayer, tempo_anchor_ms) == 0x14
                                   ? 1
                                   : -1];
typedef char SceneTimelinePlayer_ending_state_offsets
    [offsetof(SceneTimelinePlayer, notify_fired) == 0x8c &&
             offsetof(SceneTimelinePlayer, staff_roll_active) == 0x90 &&
             offsetof(SceneTimelinePlayer, ending_script_active) == 0x91 &&
             offsetof(SceneTimelinePlayer, ending_fade_out_requested) == 0x92
         ? 1
         : -1];

} // namespace th105
