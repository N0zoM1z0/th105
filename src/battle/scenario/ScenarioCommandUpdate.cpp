#include "input/InputButtonIndex.hpp"
#include "ScenarioData.hpp"
#include "battle/GameMode.hpp"
#include "ScenarioCommandIds.hpp"
#include "battle/BattleController.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "ui/scene/Title.hpp"
#include "input/InputManager.hpp"
#include "audio/BgmPlayback.hpp"
#include "audio/BgmTransition.hpp"

#include <string.h>
#include <mbstring.h>
#include <windows.h>
#include "input/ReplayStorage.hpp"

// The inlined peeks and pops use the SDK's checked iterator dereference.
template __forceinline const unsigned short &
    std::deque<unsigned short>::const_iterator::operator*() const;

// Keep the unchanged bound and the iterator copy inline in each erase caller.
template __forceinline std::string::iterator std::string::end();
template __forceinline std::string::iterator std::string::iterator::operator-(int) const;

extern template void std::list<th105::ScenarioRenderEntry>::_Incsize(
    std::list<th105::ScenarioRenderEntry>::size_type);

extern template std::string std::operator+(const char *, const std::string &);
extern template std::string std::operator+(const std::string &, const char *);
extern template std::string std::operator+(const std::string &, const std::string &);
template __forceinline int std::string::compare(const char *) const;
extern template std::string::const_iterator &
    std::string::const_iterator::operator+=(int);

namespace th105 {

extern int g_pair_state;

typedef std::map<std::string, ScenarioTextEntryDC> ScenarioTextMap;
struct ScenarioEventHandle {
    HANDLE handle;
    unsigned wait_ms;
    ScenarioEventHandle() : handle(CreateEventA(0, FALSE, FALSE, 0)), wait_ms(16) {}
    ~ScenarioEventHandle() { CloseHandle(handle); }
    void wait() { WaitForSingleObject(handle, wait_ms); }
};

static __forceinline Character *scenario_character(int slot)
{
    return g_fighter_phase_context->get_slot_character(slot);
}

static __forceinline void scenario_prepare_fighter(Character *fighter)
{
    fighter->initialize_battle_state();
    fighter->set_opponent(scenario_character(0));
}

typedef std::deque<unsigned short> ScenarioControlDeque;

// LTCG inlined the storage's peek and pop into this function. Reading the
// deque's length field reproduces that inlined code; size() does not.
#define SCENARIO_CONTROL_COUNT(slot) \
    (reinterpret_cast<const ShortDequeLayout &>((slot).controls).live_count)

static __forceinline unsigned short scenario_peek_inline()
{
    ReplayStorage *input = get_player2_input();
    input->control_queue_lock.enter();
    const ReplayStorageSlot &state = *input->selected_slot;
    const ScenarioControlDeque &queue = state.controls;
    unsigned short word;
    if (SCENARIO_CONTROL_COUNT(state) != 0) {
        const ScenarioControlDeque::const_iterator first = queue.begin();
        word = *first;
    } else {
        word = 0;
    }
    input->control_queue_lock.leave();
    return word;
}

static __forceinline void scenario_pop_inline()
{
    ReplayStorage *input = get_player2_input();
    input->control_queue_lock.enter();
    ReplayStorageSlot &state = *input->selected_slot;
    ScenarioControlDeque &queue = state.controls;
    if (SCENARIO_CONTROL_COUNT(state) != 0) {
        const ScenarioControlDeque &read_queue = queue;
        const ScenarioControlDeque::const_iterator first = read_queue.begin();
        // Keep the checked read before mutation; this caller discards the word.
        static_cast<void>(*first);
        queue.pop_front();
    }
    input->control_queue_lock.leave();
}

typedef char ScenarioStringIterator_size[sizeof(std::string::iterator) == 8 ? 1 : -1];
typedef char ScenarioConstStringIterator_size[
    sizeof(std::string::const_iterator) == 8 ? 1 : -1];

static __forceinline void scenario_install_character(CScenarioData &scenario, CComCharacter *command)
{
    scenario.install_character(command->directory, command->directory,
        static_cast<signed char>(command->slot), command->x, command->y,
        command->color[0], command->color[1], command->color[2]);
}

static __forceinline void scenario_append_render_entry(
    std::list<ScenarioRenderEntry> &entries,
    const ScenarioRenderEntry &entry)
{
    entries.push_back(entry);
}

static __forceinline void scenario_begin_entry_fade(
    std::list<ScenarioRenderEntry>::iterator &entry)
{
    entry->delta = -5;
}

// Keep these checked operations inline at the observed interpreter sites.
static __forceinline ScenarioRenderEntry &scenario_last_render_entry(
    std::list<ScenarioRenderEntry> &entries)
{
    return entries.back();
}

static __forceinline const char *scenario_string_data(const std::string &text)
{
    return text.c_str();
}

static __forceinline void scenario_append_text(std::string &text,
    const std::string &suffix)
{
    text += suffix;
}

static __forceinline ScenarioTextEntryDC &scenario_text_entry(
    ScenarioTextMap::iterator &it)
{
    return it->second;
}

static __forceinline const std::string &scenario_text_key(ScenarioTextMap::iterator &it)
{
    return (*it).first;
}

static __forceinline bool scenario_text_available(
    const ScenarioTextMap::iterator &it, ScenarioTextMap &entries)
{
    return it != entries.end();
}

static __forceinline bool scenario_render_entry_available(
    const std::list<ScenarioRenderEntry>::iterator &entry,
    std::list<ScenarioRenderEntry> &entries)
{
    return entry != entries.end();
}

static __forceinline void scenario_next_render_entry(
    std::list<ScenarioRenderEntry>::iterator &entry)
{
    ++entry;
}

static __forceinline void scenario_next_text_entry(
    ScenarioTextMap::iterator &entry)
{
    ++entry;
}

// The final path leaves scope inline; concatenation temporaries still use
// the ordinary string destructor calls.
struct ScenarioStandPath {
    std::string text;
    __forceinline ~ScenarioStandPath() {}
};

#if _SECURE_SCL && !_HAS_ITERATOR_DEBUGGING
static __forceinline std::string::iterator scenario_adopt_suffix_end(std::string &text, char *cursor)
{
    std::string::iterator result;
    result._Mycont = &text;
    result._Checked_iterator_assign_from_base(cursor);
    return result;
}
#endif

static __forceinline std::string::iterator scenario_checked_suffix_end(std::string &text)
{
#if _SECURE_SCL && !_HAS_ITERATOR_DEBUGGING
    char *const cursor = const_cast<char *>(text.data() + text.size());
    // Validate the endpoint before attaching its VC8 iterator owner.
    _SCL_SECURE_VALIDATE(cursor != 0 && text.data() <= cursor &&
        reinterpret_cast<size_t>(cursor) <= text.size() + reinterpret_cast<size_t>(text.data()));
    return scenario_adopt_suffix_end(text, cursor);
#else
    return text.end();
#endif
}

static __forceinline std::string::iterator scenario_checked_continuation_end(std::string &text)
{
#if _SECURE_SCL && !_HAS_ITERATOR_DEBUGGING
    const char *bytes = text.data();
    const unsigned long &length = text.size();
    char *const cursor = const_cast<char *>(bytes + length);
    // Reload the storage pointer for the upper check after the lower check.
    _SCL_SECURE_VALIDATE(cursor != 0 && text.data() <= cursor &&
        reinterpret_cast<size_t>(cursor) <= length + reinterpret_cast<size_t>(bytes = text.data()));
    return scenario_adopt_suffix_end(text, cursor);
#else
    return text.end();
#endif
}

signed char CScenarioData::update()
{
    CScenarioData &scenario = *this;
    ScenarioTextMap::iterator it;
    scenario.staff_roll_requested = 0;
    scenario.system_effects.update_and_prune(&SystemEffectObjectBase::update_state);
    scenario.update_list(&scenario.background_layers);
    scenario.update_list(&scenario.cg_layers);
    {
        it = scenario.actors.begin();
        while (scenario_text_available(it, scenario.actors)) {
            scenario_text_entry(it).update_dynamic_state();
            scenario_next_text_entry(it);
        }
    }

    if (scenario.dialogue_window_requested) {
        if (scenario.dialogue_window_half_height < DialogueWindowOpenHalfHeight)
            scenario.dialogue_window_half_height += 4;
        else
            scenario.update_list(&scenario.dialogue_text_layers);
    } else if (scenario.dialogue_text_layers.empty()) {
        if (scenario.dialogue_window_half_height > 0)
            scenario.dialogue_window_half_height -= 4;
    } else {
        for (std::list<ScenarioRenderEntry>::iterator p =
                 scenario.dialogue_text_layers.begin();
             scenario_render_entry_available(p, scenario.dialogue_text_layers);
             scenario_next_render_entry(p))
            p->delta = -20;
        scenario.update_list(&scenario.dialogue_text_layers);
    }

    {
        it = scenario.actors.begin();
        while (scenario_text_available(it, scenario.actors)) {
            if (scenario_text_entry(it).system_command_pending) {
                if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
                    if (static_cast<unsigned short>(g_pair_state) !=
                        scenario_peek_inline())
                        goto keep_running;
                    scenario_pop_inline();
                    if (!g_fighter_phase_context->is_slot_active(
                            scenario_text_entry(it).fighter_slot)) {
                        ScenarioEventHandle event;
                        while (!g_fighter_phase_context->finish_fighter_slot_setup(
                                   scenario_text_entry(it).fighter_slot))
                            event.wait();
                        const signed char active_slot = scenario_text_entry(it).fighter_slot;
                        scenario_prepare_fighter(scenario_character(active_slot));
                    }
                } else {
                    if (g_fighter_phase_context->is_slot_active(
                            scenario_text_entry(it).fighter_slot))
                        goto character_slot_ready;
                    const signed char slot = scenario_text_entry(it).fighter_slot;
                    if (!g_fighter_phase_context->finish_fighter_slot_setup(slot))
                        goto keep_running;
                    const signed char active_slot = scenario_text_entry(it).fighter_slot;
                    scenario_prepare_fighter(scenario_character(active_slot));
                }
            character_slot_ready:
                if (get_session_setup_option() == SESSION_REPLAY_RECORD) {
                    const unsigned short word = static_cast<unsigned short>(g_pair_state);
                    get_player2_input()->queue_control_word(word);
                }
                const signed char command_slot = scenario_text_entry(it).fighter_slot;
                scenario_text_entry(it).system_command_pending = scenario_character(command_slot)
                    ->handle_system_command(scenario_text_entry(it).pending_system_command);
                if (!scenario_text_entry(it).system_command_pending)
                    scenario.command_dispatch_paused = 0;
                goto keep_running;
            }
            scenario_next_text_entry(it);
        }
    }

    if (scenario.story_result.update()) {
        if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
            if (static_cast<unsigned short>(g_pair_state) ==
                scenario_peek_inline()) {
                scenario_pop_inline();
                scenario.story_result.begin_dismissal();
            }
        } else {
            CInputManager *input = scenario.input;
            if (input->hold.buttons[InputButtonA] == 1 || input->hold.buttons[InputButtonC] != 0) {
                if (get_session_setup_option() == SESSION_REPLAY_RECORD) {
                    const unsigned short word = static_cast<unsigned short>(g_pair_state);
                    get_player2_input()->queue_control_word(word);
                }
                scenario.story_result.begin_dismissal();
            }
        }
        return 1;
    }
    if (scenario.script_sleep_frames != 0) {
        --scenario.script_sleep_frames;
        goto keep_running;
    }
    if (scenario.scenario_end_pending) {
        {
            it = scenario.actors.begin();
            while (scenario_text_available(it, scenario.actors)) {
                if (scenario_text_entry(it).visible)
                    return -1;
                scenario_next_text_entry(it);
            }
        }
        scenario.reset_runtime_state();
        return 0;
    }
    if (scenario.advance_without_input) {
        if (scenario.advance_delay_frames != 0 && --scenario.advance_delay_frames == 0)
            scenario.command_dispatch_paused = 0;
    } else if (scenario.command_dispatch_paused) {
        if (scenario.advance_delay_frames != 0) {
            if (--scenario.advance_delay_frames == 0)
                scenario.command_dispatch_paused = 0;
            goto keep_running;
        }
        if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
            unsigned short word;
            if (static_cast<unsigned short>(g_pair_state) !=
                get_player2_input()->peek_control_word(&word))
                goto keep_running;
            ReplayStorage *input = get_player2_input();
            input->control_queue_lock.enter();
            input->selected_slot->pop_control_word(&word);
            input->control_queue_lock.leave();
        } else {
            CInputManager *input = scenario.input;
            if (input->hold.buttons[InputButtonA] != 1 && input->hold.buttons[InputButtonC] == 0)
                goto keep_running;
            if (get_session_setup_option() == SESSION_REPLAY_RECORD) {
                const unsigned short word = static_cast<unsigned short>(g_pair_state);
                get_player2_input()->queue_control_word(word);
            }
        }
        scenario.advance_delay_frames = 0;
        scenario.command_dispatch_paused = 0;
    }
    while (!scenario.command_dispatch_paused) {
        CCommandBase *command = scenario.script.next_command();
        if (!command)
            return 0;
        int command_id = command->command_id;
        switch (command_id) {
        case ScenarioDialogue: {
            if (scenario.dialogue_page_reset_pending) {
                scenario.dialogue_markup = scenario.dialogue_color_open_tag;
                {
                    it = scenario.actors.begin();
                    while (scenario_text_available(it, scenario.actors)) {
                        scenario_text_entry(it).focused = 0;
                        scenario_next_text_entry(it);
                    }
                }
                scenario.trim_render_entries_and_begin_fade();
                scenario.dialogue_page_reset_pending = 0;
            }
            it = scenario.actors.find(scenario.dialogue_speaker_key);
            if (scenario_text_available(it, scenario.actors))
                scenario_text_entry(it).focused = 1;
            TCommand1<std::string> *text =
                static_cast<TCommand1<std::string> *>(command);
            scenario.dialogue_window_requested = 1;
            scenario_append_text(scenario.dialogue_markup, text->arg0);
            const char *at = reinterpret_cast<const char *>(_mbsrchr(
                reinterpret_cast<const unsigned char *>(scenario_string_data(text->arg0)), '@'));
            const char *slash = reinterpret_cast<const char *>(_mbsrchr(
                reinterpret_cast<const unsigned char *>(scenario_string_data(text->arg0)), '\\'));
            signed char continuation = false;
            signed char wait = false;
            if (at)
                wait = at - scenario_string_data(text->arg0) + 1 == text->arg0.size();
            if (slash)
                continuation = slash - scenario_string_data(text->arg0) + 1 == text->arg0.size();
            if (wait) {
                const std::string::iterator end = scenario.dialogue_markup.end();
                scenario.dialogue_markup.erase(
                    scenario_checked_suffix_end(scenario.dialogue_markup) - 1, end);
                scenario.rebuild_text(&scenario.dialogue_markup);
                scenario.dialogue_markup.append("<br>", 4);
                scenario.command_dispatch_paused = 1;
            } else if (continuation) {
                scenario.dialogue_markup.erase(
                    scenario_checked_continuation_end(scenario.dialogue_markup) - 1,
                    scenario_checked_continuation_end(scenario.dialogue_markup));
                scenario.rebuild_text(&scenario.dialogue_markup);
                scenario.dialogue_page_reset_pending = 1;
                scenario.command_dispatch_paused = 1;
            } else {
                scenario.dialogue_markup.append("<br>", 4);
            }
            break;
        }
        case ScenarioCharacter: {
            CComCharacter *character_command = static_cast<CComCharacter *>(command);
            scenario_install_character(scenario, character_command);
            break;
        }
        case ScenarioFace: {
            typedef TCommand2<std::string, std::string> StandCommand;
            StandCommand *character_command = static_cast<StandCommand *>(command);
            ScenarioTextMap::iterator it = scenario.actors.find(character_command->arg0);
            if (scenario_text_available(it, scenario.actors)) {
                ScenarioTextEntryDC &entry = scenario_text_entry(it);
                ScenarioStandPath path;
                unsigned int width, height;
                if (!character_command->arg1.empty()) {
                    // The map key may be a role such as "win" or "lose".
                    // The record text holds the character resource directory.
                    path.text = "data/character/" + entry.character_directory + "/stand/" +
                                character_command->arg1 + ".bmp";
                    g_title_resource_manager.release_title_resource_handle(
                        entry.resource_handle);
                    entry.resource_handle = g_title_resource_manager.load_texture(scenario_string_data(path.text), &width, &height);
                    entry.sprite.set_texture_options(
                        entry.resource_handle, 0, 0, width, height, width >> 1, height);
                    entry.sprite.set_scale(static_cast<float>(entry.facing), 1.0f);
                    entry.show_requested = 1;
                } else {
                    entry.show_requested = 0;
                }
                scenario.set_effect_color_bytes(entry.dialogue_red,
                    entry.dialogue_green, entry.dialogue_blue);
                scenario.dialogue_speaker_key = scenario_text_key(it);
            }
            break;
        }
        case ScenarioAction: {
            TCommand2<std::string, int> *character_command =
                static_cast<TCommand2<std::string, int> *>(command);
            ScenarioTextMap::iterator it = scenario.actors.find(character_command->arg0);
            if (scenario_text_available(it, scenario.actors)) {
                scenario_text_entry(it).system_command_pending = 1;
                scenario_text_entry(it).pending_system_command = character_command->arg1;
                scenario.command_dispatch_paused = 1;
                if (scenario_text_entry(it).fighter_slot != 0 &&
                    it->second.fighter_slot != 1)
                    goto keep_running;
                const signed char slot = scenario_text_entry(it).fighter_slot;
                Character *fighter = scenario_character(slot);
                scenario_text_entry(it).system_command_pending = fighter->handle_system_command(
                    scenario_text_entry(it).pending_system_command);
                if (scenario_text_entry(it).system_command_pending)
                    goto keep_running;
                scenario.command_dispatch_paused = 0;
            }
            break;
        }
        case ScenarioObject: {
            typedef TCommand4<std::string, int, float, float> Effect;
            Effect *character_command = static_cast<Effect *>(command);
            scenario.system_effects.spawn(scenario_string_data(character_command->arg0),
                static_cast<unsigned short>(character_command->arg1), character_command->arg2, character_command->arg3);
            break;
        }
        case ScenarioStage: {
            TCommand2<int, int> *character_command = static_cast<TCommand2<int, int> *>(command);
            scenario.change_stage(character_command->arg0, character_command->arg1);
            break;
        }
        case ScenarioPlayBgm:
            play_bgm(scenario_string_data(static_cast<TCommand1<std::string> *>(command)->arg0));
            break;
        case ScenarioStopBgm:
            stop_bgm();
            break;
        case ScenarioFadeBgm: {
            TCommand2<int, int> *character_command = static_cast<TCommand2<int, int> *>(command);
            set_bgm_volume(character_command->arg0, character_command->arg1);
            break;
        }
        case ScenarioCrossFadeBgm: {
            typedef TCommand3<std::string, int, bool> Sound;
            Sound *character_command = static_cast<Sound *>(command);
            transition_bgm(scenario_string_data(character_command->arg0), character_command->arg1, character_command->arg2);
            break;
        }
        case ScenarioPlaySound: {
            TCommand2<std::string, int> *character_command =
                static_cast<TCommand2<std::string, int> *>(command);
            ScenarioTextMap::iterator it = scenario.actors.find(character_command->arg0);
            if (!scenario_text_available(it, scenario.actors))
                dispatch_indexed_event(character_command->arg1);
            else {
                const signed char slot = scenario_text_entry(it).fighter_slot;
                scenario_character(slot)->dispatch_character_wave_handle(character_command->arg1);
            }
            break;
        }
        case ScenarioBackground: {
            TCommand1<std::string> *character_command =
                static_cast<TCommand1<std::string> *>(command);
            for (std::list<ScenarioRenderEntry>::iterator p =
                     scenario.background_layers.begin();
                 scenario_render_entry_available(p, scenario.background_layers);
                 scenario_next_render_entry(p))
                scenario_begin_entry_fade(p);
            if (!character_command->arg0.empty()) {
                scenario_append_render_entry(scenario.background_layers,
                ScenarioRenderEntry());
                unsigned int width, height;
                const char *filename = scenario_string_data(character_command->arg0);
                ScenarioRenderEntry &destination =
                    scenario_last_render_entry(scenario.background_layers);
                destination.resource_handle =
                    g_title_resource_manager.load_texture(filename, &width, &height);
                scenario_last_render_entry(scenario.background_layers)
                    .sprite.set_texture(
                        scenario_last_render_entry(scenario.background_layers)
                            .resource_handle,
                        0, 0, width, height);
                scenario_last_render_entry(scenario.background_layers)
                    .sprite.set_color(0x00ffffff);
            }
            break;
        }
        case ScenarioCg: {
            typedef TCommand3<std::string, int, int> Backdrop;
            Backdrop *character_command = static_cast<Backdrop *>(command);
            for (std::list<ScenarioRenderEntry>::iterator p =
                     scenario.cg_layers.begin();
                 scenario_render_entry_available(p, scenario.cg_layers);
                 scenario_next_render_entry(p))
                scenario_begin_entry_fade(p);
            scenario_append_render_entry(scenario.cg_layers,
                ScenarioRenderEntry());
            const std::string &name = character_command->arg0;
            if (name.compare("BLACK") == 0) {
                scenario_last_render_entry(scenario.cg_layers).resource_handle = 0;
                scenario_last_render_entry(scenario.cg_layers).sprite.set_texture(0, 0, 0, 640, 480);
                scenario_last_render_entry(scenario.cg_layers).sprite.set_color(0);
                scenario.dialogue_text_fade_in_step = 4;
            } else if (!character_command->arg0.empty()) {
                unsigned int width, height;
                const char *filename = scenario_string_data(character_command->arg0);
                ScenarioRenderEntry &destination =
                    scenario_last_render_entry(scenario.cg_layers);
                destination.resource_handle =
                    g_title_resource_manager.load_texture(filename, &width, &height);
                scenario_last_render_entry(scenario.cg_layers)
                    .sprite.set_texture_options(
                        scenario_last_render_entry(scenario.cg_layers)
                            .resource_handle,
                        0, 0, width, height, -character_command->arg1, -character_command->arg2);
                scenario_last_render_entry(scenario.cg_layers)
                    .sprite.set_color(0x00ffffff);
            }
            break;
        }
        case ScenarioNext:
            scenario.advance_delay_frames = static_cast<TCommand1<int> *>(command)->arg0;
            scenario.advance_without_input = 1;
            break;
        case ScenarioLabel: {
            // Bind the C-string overload here to keep the native outlined call.
            int (std::string::*const compare)(const char *) const = &std::string::compare;
            const std::string &name = static_cast<TCommand1<std::string> *>(command)->arg0;
            if ((name.*compare)("Start") == 0)
                goto keep_running;
            break;
        }
        case ScenarioFont: {
            typedef TCommand4<std::string, int, int, int> Font;
            Font *character_command = static_cast<Font *>(command);
            const char *face = scenario_string_data(character_command->arg0);
            TextFontConfig &config = scenario.dialogue_font_config;
            strcpy_s(config.face_name, sizeof(config.face_name), face);
            scenario.dialogue_font_config.height = character_command->arg1;
            const int origin_y = character_command->arg2;
            config.origin_x = 0;
            config.origin_y = origin_y;
            const int spacing_y = character_command->arg3;
            config.spacing_x = 0;
            config.spacing_y = spacing_y;
            scenario.dialogue_font.configure(&config);
            break;
        }
        case ScenarioColor:
            if (!scenario.dialogue_color_open_tag.empty())
                scenario.dialogue_markup.append("</color>");
            scenario.dialogue_color_open_tag.assign("<color ", 7);
            scenario_append_text(scenario.dialogue_color_open_tag,
                static_cast<TCommand1<std::string> *>(command)->arg0);
            scenario.dialogue_color_open_tag.append(">", 1);
            scenario_append_text(scenario.dialogue_markup, scenario.dialogue_color_open_tag);
            break;
        case ScenarioWindow: {
            typedef TCommand4<unsigned char, unsigned char, unsigned char,
                              unsigned char> Color;
            Color *character_command = static_cast<Color *>(command);
            if (character_command->arg0)
                scenario.dialogue_window_argb = (static_cast<unsigned>(character_command->arg0) << 24) |
                    (static_cast<unsigned>(character_command->arg1) << 16) |
                    (static_cast<unsigned>(character_command->arg2) << 8) | character_command->arg3;
            else
                scenario.dialogue_window_argb = 0;
            break;
        }
        case ScenarioHide:
            if (static_cast<TCommand1<int> *>(command)->arg0 != 0) {
                {
                    it = scenario.actors.begin();
                    while (scenario_text_available(it, scenario.actors)) {
                        scenario_text_entry(it).show_requested = 0;
                        scenario_next_text_entry(it);
                    }
                }
                scenario.dialogue_window_requested = 0;
            } else {
                {
                    it = scenario.actors.begin();
                    while (scenario_text_available(it, scenario.actors)) {
                        scenario_text_entry(it).show_requested = 1;
                        scenario_next_text_entry(it);
                    }
                }
            }
            break;
        case ScenarioSleep:
            scenario.script_sleep_frames = static_cast<TCommand1<int> *>(command)->arg0;
            goto keep_running;
        case ScenarioResult:
            scenario.story_result.start();
            goto keep_running;
        case ScenarioStaffRoll:
            scenario.staff_roll_requested = 1;
            scenario.advance_without_input = 1;
            goto keep_running;
        case ScenarioEnd:
            {
                it = scenario.actors.begin();
                while (scenario_text_available(it, scenario.actors)) {
                    scenario_text_entry(it).show_requested = 0;
                    scenario_next_text_entry(it);
                }
            }
            scenario.dialogue_window_requested = 0;
            scenario.scenario_end_pending = 1;
            return -1;
        }
    }
keep_running:
    return 1;
}

} // namespace th105
