#include "battle/effects/EventEffectStateData.hpp"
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

struct CsvReaderRuntimeInit {
    unsigned unknown_00;
    void *row_map;
    unsigned row_map_capacity;
    unsigned row_start;
    unsigned row_count;
    unsigned outer_iterator_aux;
    CsvReaderRuntimeInit *outer_iterator_owner;
    unsigned outer_row_position;
    unsigned inner_iterator_aux;
    void *current_row;
    unsigned current_field_position;
    unsigned char parser_comment;
    unsigned char parser_quote;

    CsvReaderRuntimeInit()
        : row_map(0), row_map_capacity(0), row_start(0), row_count(0),
          outer_iterator_aux(0), outer_iterator_owner(0), outer_row_position(0),
          inner_iterator_aux(0), current_row(0), current_field_position(0)
    {}
    ~CsvReaderRuntimeInit() throw() { clear_rows(); }
    bool load(const char *path);
    int next_int();
    bool advance_row();
    void clear_rows() throw();
};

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

    CsvReaderRuntimeInit reader;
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
