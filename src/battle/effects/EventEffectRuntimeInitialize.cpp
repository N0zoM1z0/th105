#include "battle/effects/EventEffectStateData.hpp"
#include "assets/CsvContext.hpp"
#include "battle/effects/EffectManager.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "battle/effects/EventEffectState.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "battle/animation/SpriteTextureSetup.hpp"

#include <deque>
#include <map>
#include <vector>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);

namespace th105 {

struct EventTextureLoadView {
    DesignTextureHandle load_texture(const char *,unsigned *,unsigned *);
};

extern int g_event_runtime_state;
extern int g_event_runtime_zero;
extern unsigned char g_battle_stage;

void EventEffectStateData::initialize_effect_runtime()
{
    emitter.load_effect_resource_and_preallocate(
        "data/weather/effect/effect.pat", 0);

    resources.assign(17, 0);
    sprites.assign(17, CEffectSprite());

    for (int i = 0; i < 17; ++i) {
        char path[260];
        wsprintfA(path, "data/weather/%02d.bmp", i);
        unsigned width;
        unsigned height;
        resources[i] = reinterpret_cast<EventTextureLoadView *>(&g_title_resource_manager)->load_texture(path, &width, &height).value;
        sprites[i].set_texture_options(
                resources[i], 0, 0, width, height, width >> 1, height);
    }

    CsvContext reader;
    reader.load("data/csv/background/sky.csv");
    // Advance while the row remains alive; native cleanup follows that call.
    for (;;) {
        signed char key = static_cast<signed char>(reader.next_int());
        std::vector<unsigned char> row;
        row.assign(17, 0);
        for (int i = 0; i <= 16; ++i)
            row[i] = static_cast<unsigned char>(reader.next_int());
        stage_rows.insert(
            std::pair<signed char, std::vector<unsigned char> >(key, row));
        if (!reader.advance_row())
            break;
    }

    emitter.release_all_tracked_objects();
    current_stage = -2;
    current_event_id = 16;
    g_event_runtime_state = 16;
    g_event_runtime_zero = 0;
    background_entries.clear();
    publish_stage_state(g_battle_stage);
    runtime_x = 0.0f;
    runtime_y = 0.0f;
    runtime_z = 0.0f;
}
}
