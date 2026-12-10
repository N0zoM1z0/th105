#include "ScenarioFontView.hpp"
#include "ScenarioData.hpp"
#include "BattleController.hpp"
#include "BattleStageMusic.hpp"
#include "Collision.hpp"
#include "FighterPhaseContext.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "ui/Title.hpp"
#include "input/InputManager.hpp"
#include "audio/BgmPlayback.hpp"
#include "audio/BgmTransition.hpp"

#include <string.h>
#include <mbstring.h>

// The inlined peeks and pops use the SDK's checked iterator dereference.
template __forceinline const short &
    std::deque<short>::const_iterator::operator*() const;

// Keep the unchanged bound and the iterator copy inline in each erase caller.
template __forceinline std::string::iterator std::string::end();
template __forceinline std::string::iterator std::string::iterator::operator-(int) const;

extern template void std::list<th105::ScenarioRenderEntry9C>::_Incsize(
    std::list<th105::ScenarioRenderEntry9C>::size_type);

extern template std::string std::operator+(const char *, const std::string &);
extern template std::string std::operator+(const std::string &, const char *);
extern template std::string std::operator+(const std::string &, const std::string &);
template __forceinline int std::string::compare(const char *) const;
extern template std::string::const_iterator &
    std::string::const_iterator::operator+=(int);

extern "C" __declspec(dllimport) void *__stdcall CreateEventA(
    void *, int, int, const char *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

namespace th105 {

extern int g_pair_state;

// The roster's primary animation slots precede these shared Fighter slots.
class ScenarioCharacterView : public AnimationSequenceObjectView {
public:
    virtual void update_shared_state_40();
    virtual int reset_character_state();
    virtual void update_movement_action_state();
    virtual unsigned char handle_system_command(int command);
};

typedef std::map<std::string, ScenarioTextEntryDC> ScenarioTextMap;
struct ScenarioEventHandle {
    void *handle;
    unsigned wait_ms;
    ScenarioEventHandle() : handle(CreateEventA(0, 0, 0, 0)), wait_ms(16) {}
    ~ScenarioEventHandle() { CloseHandle(handle); }
    void wait() { WaitForSingleObject(handle, wait_ms); }
};

static __forceinline ScenarioCharacterView *scenario_character(int slot)
{
    return reinterpret_cast<ScenarioCharacterView *>(
        g_fighter_phase_context->get_slot_character(slot));
}

static __forceinline void scenario_prepare_fighter(ScenarioCharacterView *fighter)
{
    fighter->reset_character_state();
    reinterpret_cast<Fighter *>(fighter)->reset_for_roster_45e040(
        reinterpret_cast<Fighter *>(scenario_character(0)));
}

// The synchronization state still exposes a layout view of the native deque.
typedef std::deque<short> ScenarioControlDeque;
typedef char ScenarioInputDeque_layout[
    offsetof(SynchronizedInputState, controls_3c) == 0x3c &&
    sizeof(ShortDeque8) == 0x14 &&
    sizeof(ScenarioControlDeque) == sizeof(ShortDeque8) &&
    offsetof(ShortDeque8, blocks_04) == 4 &&
    offsetof(ShortDeque8, block_capacity_08) == 8 &&
    offsetof(ShortDeque8, head_0c) == 0x0c &&
    offsetof(ShortDeque8, live_count_10) == 0x10 ? 1 : -1];

static __forceinline unsigned short scenario_peek_inline()
{
    BattleInputGate *input = get_player2_input();
    input->lock_124.enter();
    const SynchronizedInputState &state = *input->input_104;
    const ScenarioControlDeque &queue =
        reinterpret_cast<const ScenarioControlDeque &>(state.controls_3c);
    unsigned short word;
    if (state.controls_3c.live_count_10 != 0) {
        const ScenarioControlDeque::const_iterator first = queue.begin();
        word = static_cast<unsigned short>(*first);
    } else {
        word = 0;
    }
    input->lock_124.leave();
    return word;
}

static __forceinline void scenario_advance_deque_head(unsigned &head, unsigned capacity)
{
    if (capacity * 8u <= ++head)
        head = 0;
}

static __forceinline void scenario_pop_inline()
{
    BattleInputGate *input = get_player2_input();
    input->lock_124.enter();
    SynchronizedInputState &state = *input->input_104;
    ScenarioControlDeque &queue =
        reinterpret_cast<ScenarioControlDeque &>(state.controls_3c);
    if (state.controls_3c.live_count_10 != 0) {
        const ScenarioControlDeque &read_queue = queue;
        const ScenarioControlDeque::const_iterator first = read_queue.begin();
        // Keep the checked read before mutation; this caller discards the word.
        static_cast<void>(*first);
        queue.pop_front();
    }
    input->lock_124.leave();
}

struct ScenarioDequePop {
    unsigned count;
    unsigned capacity;
};

static __forceinline void scenario_pop_after_read(ShortDeque8 &deque, ScenarioDequePop pop)
{
    if (pop.count != 0) {
        scenario_advance_deque_head(deque.head_0c, pop.capacity);
        const unsigned remaining = pop.count - 1u;
        deque.live_count_10 = remaining;
        if (remaining == 0)
            deque.head_0c = 0;
    }
}

static __forceinline void scenario_result_pop()
{
    BattleInputGate *input = get_player2_input();
    input->lock_124.enter();
    SynchronizedInputState &state = *input->input_104;
    const ScenarioControlDeque &queue =
        reinterpret_cast<const ScenarioControlDeque &>(state.controls_3c);
    if (state.controls_3c.live_count_10 != 0) {
        const ScenarioControlDeque::const_iterator first = queue.begin();
        static_cast<void>(*first);
        // The checked read precedes the pop's own count test.
        ShortDeque8 &controls = state.controls_3c;
        const ScenarioDequePop pop = {controls.live_count_10, controls.block_capacity_08};
        scenario_pop_after_read(controls, pop);
    }
    input->lock_124.leave();
}

typedef char ScenarioStringIterator_size[sizeof(std::string::iterator) == 8 ? 1 : -1];
typedef char ScenarioConstStringIterator_size[
    sizeof(std::string::const_iterator) == 8 ? 1 : -1];

static __forceinline void scenario_install_character(CScenarioData &s, CComCharacter *c)
{
    s.install_character(c->name_08, c->name_08,
        static_cast<signed char>(c->value_2c), c->value_24, c->value_28,
        c->color_2d[0], c->color_2d[1], c->color_2d[2]);
}

static __forceinline void scenario_append_render_entry(
    std::list<ScenarioRenderEntry9C> &entries,
    const ScenarioRenderEntry9C &entry)
{
    entries.push_back(entry);
}

static __forceinline void scenario_begin_entry_fade(
    std::list<ScenarioRenderEntry9C>::iterator &entry)
{
    entry->delta_099 = -5;
}

// Keep these checked operations inline at the observed interpreter sites.
static __forceinline ScenarioRenderEntry9C &scenario_last_render_entry(
    std::list<ScenarioRenderEntry9C> &entries)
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
    const std::list<ScenarioRenderEntry9C>::iterator &entry,
    std::list<ScenarioRenderEntry9C> &entries)
{
    return entry != entries.end();
}

static __forceinline void scenario_next_render_entry(
    std::list<ScenarioRenderEntry9C>::iterator &entry)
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
    // Keep the converted 32-bit length alive through the upper check.
    const char *const bytes = text.data();
    const unsigned long &length = text.size();
    char *const cursor = const_cast<char *>(bytes + length);
    _SCL_SECURE_VALIDATE(cursor != 0 && text.data() <= cursor &&
        reinterpret_cast<size_t>(cursor) <= length + reinterpret_cast<size_t>(text.data()));
    return scenario_adopt_suffix_end(text, cursor);
#else
    return text.end();
#endif
}

signed char CScenarioData::update()
{
    CScenarioData &s = *this;
    ScenarioTextMap::iterator it;
    s.field_514 = 0;
    s.system_effects_004.update_and_prune(&SystemEffectObjectBase::update_state);
    s.update_list(&s.render_entries_338);
    s.update_list(&s.render_entries_344);
    {
        it = s.text_entries_32c.begin();
        while (scenario_text_available(it, s.text_entries_32c)) {
            scenario_text_entry(it).update_dynamic_state();
            scenario_next_text_entry(it);
        }
    }

    if (s.state_50d) {
        if (s.field_324 < 40)
            s.field_324 += 4;
        else
            s.update_list(&s.render_entries_350);
    } else if (s.render_entries_350.empty()) {
        if (s.field_324 > 0)
            s.field_324 -= 4;
    } else {
        for (std::list<ScenarioRenderEntry9C>::iterator p =
                 s.render_entries_350.begin();
             scenario_render_entry_available(p, s.render_entries_350);
             scenario_next_render_entry(p))
            p->delta_099 = -20;
        s.update_list(&s.render_entries_350);
    }

    {
        it = s.text_entries_32c.begin();
        while (scenario_text_available(it, s.text_entries_32c)) {
            if (scenario_text_entry(it).flag_0d8) {
                if (get_session_setup_option() == 2) {
                    if (static_cast<unsigned short>(g_pair_state) !=
                        scenario_peek_inline())
                        goto keep_running;
                    scenario_pop_inline();
                    if (!g_fighter_phase_context->is_slot_active(
                            scenario_text_entry(it).flag_0d4)) {
                        ScenarioEventHandle event;
                        while (!g_fighter_phase_context->finish_fighter_slot_setup(
                                   scenario_text_entry(it).flag_0d4))
                            event.wait();
                        const signed char active_slot = scenario_text_entry(it).flag_0d4;
                        scenario_prepare_fighter(scenario_character(active_slot));
                    }
                } else {
                    if (g_fighter_phase_context->is_slot_active(
                            scenario_text_entry(it).flag_0d4))
                        goto character_slot_ready;
                    const signed char slot = scenario_text_entry(it).flag_0d4;
                    if (!g_fighter_phase_context->finish_fighter_slot_setup(slot))
                        goto keep_running;
                    const signed char active_slot = scenario_text_entry(it).flag_0d4;
                    scenario_prepare_fighter(scenario_character(active_slot));
                }
            character_slot_ready:
                if (get_session_setup_option() == 1) {
                    const unsigned short word = static_cast<unsigned short>(g_pair_state);
                    get_player2_input()->queue_control_word(word);
                }
                const signed char command_slot = scenario_text_entry(it).flag_0d4;
                scenario_text_entry(it).flag_0d8 = scenario_character(command_slot)
                    ->handle_system_command(scenario_text_entry(it).value_0d0);
                if (!scenario_text_entry(it).flag_0d8)
                    s.state_50c = 0;
                goto keep_running;
            }
            scenario_next_text_entry(it);
        }
    }

    if (s.result_resources_390.update()) {
        if (get_session_setup_option() == 2) {
            if (static_cast<unsigned short>(g_pair_state) !=
                scenario_peek_inline())
                goto keep_running;
            scenario_result_pop();
            s.result_resources_390.enter_phase_three();
        } else {
            CInputManager *input = s.input_064;
            if (input->hold.buttons[0] == 1 || input->hold.buttons[2] != 0) {
                if (get_session_setup_option() == 1) {
                    const unsigned short word = static_cast<unsigned short>(g_pair_state);
                    get_player2_input()->queue_control_word(word);
                }
                s.result_resources_390.enter_phase_three();
            }
        }
        goto keep_running;
    }
    if (s.field_518 != 0) {
        --s.field_518;
        goto keep_running;
    }
    if (s.state_50f) {
        {
            it = s.text_entries_32c.begin();
            while (scenario_text_available(it, s.text_entries_32c)) {
                if (scenario_text_entry(it).flag_0d9)
                    return -1;
                scenario_next_text_entry(it);
            }
        }
        s.reset_runtime_state();
        return 0;
    }
    if (s.state_511) {
        if (s.field_51c != 0 && --s.field_51c == 0)
            s.state_50c = 0;
    } else if (s.state_50c) {
        if (s.field_51c != 0) {
            if (--s.field_51c == 0)
                s.state_50c = 0;
            goto keep_running;
        }
        if (get_session_setup_option() == 2) {
            unsigned short word;
            if (static_cast<unsigned short>(g_pair_state) !=
                get_player2_input()->peek_front_control_word(&word))
                goto keep_running;
            BattleInputGate *input = get_player2_input();
            input->lock_124.enter();
            input->input_104->pop_control_word(&word);
            input->lock_124.leave();
        } else {
            CInputManager *input = s.input_064;
            if (input->hold.buttons[0] != 1 && input->hold.buttons[2] == 0)
                goto keep_running;
            if (get_session_setup_option() == 1) {
                const unsigned short word = static_cast<unsigned short>(g_pair_state);
                get_player2_input()->queue_control_word(word);
            }
        }
        s.field_51c = 0;
        s.state_50c = 0;
    }
    while (!s.state_50c) {
        CCommandBase *command = s.script_35c.next_command();
        if (!command)
            return 0;
        int command_id = static_cast<CCommand0 *>(command)->command_id_04;
        switch (command_id) {
        case 1: {
            if (s.state_510) {
                s.string_4b8 = s.string_4d4;
                {
                    it = s.text_entries_32c.begin();
                    while (scenario_text_available(it, s.text_entries_32c)) {
                        scenario_text_entry(it).flag_0d7 = 0;
                        scenario_next_text_entry(it);
                    }
                }
                s.trim_render_entries_and_begin_fade_455cd0();
                s.state_510 = 0;
            }
            it = s.text_entries_32c.find(s.string_4f0);
            if (scenario_text_available(it, s.text_entries_32c))
                scenario_text_entry(it).flag_0d7 = 1;
            TCommand1<std::string> *text =
                static_cast<TCommand1<std::string> *>(command);
            s.state_50d = 1;
            scenario_append_text(s.string_4b8, text->arg0_08);
            const char *at = reinterpret_cast<const char *>(_mbsrchr(
                reinterpret_cast<const unsigned char *>(scenario_string_data(text->arg0_08)), '@'));
            const char *slash = reinterpret_cast<const char *>(_mbsrchr(
                reinterpret_cast<const unsigned char *>(scenario_string_data(text->arg0_08)), '\\'));
            signed char continuation = false;
            signed char wait = false;
            if (at)
                wait = at - scenario_string_data(text->arg0_08) + 1 == text->arg0_08.size();
            if (slash)
                continuation = slash - scenario_string_data(text->arg0_08) + 1 == text->arg0_08.size();
            if (wait) {
                s.string_4b8.erase(scenario_checked_suffix_end(s.string_4b8) - 1,
                    s.string_4b8.end());
                s.rebuild_text(&s.string_4b8);
                s.string_4b8.append("<br>", 4);
                s.state_50c = 1;
            } else if (continuation) {
                s.string_4b8.erase(scenario_checked_continuation_end(s.string_4b8) - 1,
                    scenario_checked_continuation_end(s.string_4b8));
                s.rebuild_text(&s.string_4b8);
                s.state_510 = 1;
                s.state_50c = 1;
            } else {
                s.string_4b8.append("<br>", 4);
            }
            break;
        }
        case 2: {
            CComCharacter *c = static_cast<CComCharacter *>(command);
            scenario_install_character(s, c);
            break;
        }
        case 3: {
            typedef TCommand2<std::string, std::string> StandCommand;
            StandCommand *c = static_cast<StandCommand *>(command);
            ScenarioTextMap::iterator it = s.text_entries_32c.find(c->arg0_08);
            if (scenario_text_available(it, s.text_entries_32c)) {
                ScenarioTextEntryDC &entry = scenario_text_entry(it);
                ScenarioStandPath path;
                unsigned int width, height, handle;
                if (!c->arg1.empty()) {
                    // The map key may be a role such as "win" or "lose".
                    // The record text holds the character resource directory.
                    path.text = "data/character/" + entry.text_098 + "/stand/" +
                                c->arg1 + ".bmp";
                    g_title_resource_manager.release_title_resource_handle(
                        entry.resource_handle_000);
                    entry.resource_handle_000 = *g_title_resource_manager.load_texture(
                        &handle, scenario_string_data(path.text), &width, &height);
                    entry.sprite_004.set_texture_options(
                        entry.resource_handle_000, 0, 0, width, height, width >> 1, height);
                    entry.sprite_004.set_scale(static_cast<float>(entry.flag_0d5), 1.0f);
                    entry.flag_0d6 = 1;
                } else {
                    entry.flag_0d6 = 0;
                }
                s.set_effect_color_bytes(entry.flag_0b5,
                    entry.flag_0b6, entry.flag_0b7);
                s.string_4f0 = scenario_text_key(it);
            }
            break;
        }
        case 4: {
            TCommand2<std::string, int> *c =
                static_cast<TCommand2<std::string, int> *>(command);
            ScenarioTextMap::iterator it = s.text_entries_32c.find(c->arg0_08);
            if (scenario_text_available(it, s.text_entries_32c)) {
                scenario_text_entry(it).flag_0d8 = 1;
                scenario_text_entry(it).value_0d0 = c->arg1;
                s.state_50c = 1;
                if (scenario_text_entry(it).flag_0d4 != 0 &&
                    it->second.flag_0d4 != 1)
                    goto keep_running;
                const signed char slot = scenario_text_entry(it).flag_0d4;
                ScenarioCharacterView *fighter = scenario_character(slot);
                scenario_text_entry(it).flag_0d8 = fighter->handle_system_command(
                    scenario_text_entry(it).value_0d0);
                if (scenario_text_entry(it).flag_0d8)
                    goto keep_running;
                s.state_50c = 0;
            }
            break;
        }
        case 5: {
            typedef TCommand4<std::string, int, float, float> Effect;
            Effect *c = static_cast<Effect *>(command);
            s.system_effects_004.spawn(scenario_string_data(c->arg0_08),
                static_cast<unsigned short>(c->arg1), c->arg2, c->arg3);
            break;
        }
        case 6: {
            TCommand2<int, int> *c = static_cast<TCommand2<int, int> *>(command);
            reinterpret_cast<BattleAudioSetupView *>(&s.system_effects_004)
                ->set_stage_music_433860(c->arg0_08, c->arg1);
            break;
        }
        case 9:
            play_bgm(scenario_string_data(static_cast<TCommand1<std::string> *>(command)->arg0_08));
            break;
        case 10:
            stop_bgm();
            break;
        case 11: {
            TCommand2<int, int> *c = static_cast<TCommand2<int, int> *>(command);
            set_bgm_volume(c->arg0_08, c->arg1);
            break;
        }
        case 13: {
            typedef TCommand3<std::string, int, bool> Sound;
            Sound *c = static_cast<Sound *>(command);
            transition_bgm(scenario_string_data(c->arg0_08), c->arg1, c->arg2);
            break;
        }
        case 12: {
            TCommand2<std::string, int> *c =
                static_cast<TCommand2<std::string, int> *>(command);
            ScenarioTextMap::iterator it = s.text_entries_32c.find(c->arg0_08);
            if (!scenario_text_available(it, s.text_entries_32c))
                dispatch_indexed_event(c->arg1);
            else {
                const signed char slot = scenario_text_entry(it).flag_0d4;
                scenario_character(slot)->dispatch_character_wave_handle(c->arg1);
            }
            break;
        }
        case 7: {
            TCommand1<std::string> *c =
                static_cast<TCommand1<std::string> *>(command);
            for (std::list<ScenarioRenderEntry9C>::iterator p =
                     s.render_entries_338.begin();
                 scenario_render_entry_available(p, s.render_entries_338);
                 scenario_next_render_entry(p))
                scenario_begin_entry_fade(p);
            if (!c->arg0_08.empty()) {
                scenario_append_render_entry(s.render_entries_338,
                ScenarioRenderEntry9C());
                unsigned int width, height, handle;
                const char *filename = scenario_string_data(c->arg0_08);
                ScenarioRenderEntry9C &destination =
                    scenario_last_render_entry(s.render_entries_338);
                destination.resource_handle_000 =
                    *g_title_resource_manager.load_texture(
                        &handle, filename, &width, &height);
                scenario_last_render_entry(s.render_entries_338)
                    .sprite_004.set_texture(
                        scenario_last_render_entry(s.render_entries_338)
                            .resource_handle_000,
                        0, 0, width, height);
                scenario_last_render_entry(s.render_entries_338)
                    .sprite_004.set_color(0x00ffffff);
            }
            break;
        }
        case 8: {
            typedef TCommand3<std::string, int, int> Backdrop;
            Backdrop *c = static_cast<Backdrop *>(command);
            for (std::list<ScenarioRenderEntry9C>::iterator p =
                     s.render_entries_344.begin();
                 scenario_render_entry_available(p, s.render_entries_344);
                 scenario_next_render_entry(p))
                scenario_begin_entry_fade(p);
            scenario_append_render_entry(s.render_entries_344,
                ScenarioRenderEntry9C());
            const std::string &name = c->arg0_08;
            if (name.compare("BLACK") == 0) {
                scenario_last_render_entry(s.render_entries_344).resource_handle_000 = 0;
                scenario_last_render_entry(s.render_entries_344).sprite_004.set_texture(0, 0, 0, 640, 480);
                scenario_last_render_entry(s.render_entries_344).sprite_004.set_color(0);
                s.field_520 = 4;
            } else if (!c->arg0_08.empty()) {
                unsigned int width, height, handle;
                const char *filename = scenario_string_data(c->arg0_08);
                ScenarioRenderEntry9C &destination =
                    scenario_last_render_entry(s.render_entries_344);
                destination.resource_handle_000 =
                    *g_title_resource_manager.load_texture(
                        &handle, filename, &width, &height);
                scenario_last_render_entry(s.render_entries_344)
                    .sprite_004.set_texture_options(
                        scenario_last_render_entry(s.render_entries_344)
                            .resource_handle_000,
                        0, 0, width, height, -c->arg1, -c->arg2);
                scenario_last_render_entry(s.render_entries_344)
                    .sprite_004.set_color(0x00ffffff);
            }
            break;
        }
        case 15:
            s.field_51c = static_cast<TCommand1<int> *>(command)->arg0_08;
            s.state_511 = 1;
            break;
        case 0: {
            // Bind the C-string overload here to keep the native outlined call.
            int (std::string::*const compare)(const char *) const = &std::string::compare;
            const std::string &name = static_cast<TCommand1<std::string> *>(command)->arg0_08;
            if ((name.*compare)("Start") == 0)
                goto keep_running;
            break;
        }
        case 16: {
            typedef TCommand4<std::string, int, int, int> Font;
            Font *c = static_cast<Font *>(command);
            const char *face = scenario_string_data(c->arg0_08);
            ScenarioEffectConfig128 &config = s.effect_config_1fc;
            strcpy_s(config.text_000, sizeof(config.text_000), face);
            s.effect_config_1fc.count_108 = c->arg1;
            const int origin_y = c->arg2;
            config.mode_118 = 0;
            config.state_11c = origin_y;
            const int spacing_y = c->arg3;
            config.option_120 = 0;
            config.option_124 = spacing_y;
            scenario_font_owner(s.effect_owner_068).configure(
                scenario_font_config(&config));
            break;
        }
        case 17:
            if (!s.string_4d4.empty())
                s.string_4b8.append("</color>");
            s.string_4d4.assign("<color ", 7);
            scenario_append_text(s.string_4d4, static_cast<TCommand1<std::string> *>(command)->arg0_08);
            s.string_4d4.append(">", 1);
            scenario_append_text(s.string_4b8, s.string_4d4);
            break;
        case 18: {
            typedef TCommand4<unsigned char, unsigned char, unsigned char,
                              unsigned char> Color;
            Color *c = static_cast<Color *>(command);
            if (c->arg0_08)
                s.field_328 = (static_cast<unsigned>(c->arg0_08) << 24) |
                    (static_cast<unsigned>(c->arg1) << 16) |
                    (static_cast<unsigned>(c->arg2) << 8) | c->arg3;
            else
                s.field_328 = 0;
            break;
        }
        case 19:
            if (static_cast<TCommand1<int> *>(command)->arg0_08 != 0) {
                {
                    it = s.text_entries_32c.begin();
                    while (scenario_text_available(it, s.text_entries_32c)) {
                        scenario_text_entry(it).flag_0d6 = 0;
                        scenario_next_text_entry(it);
                    }
                }
                s.state_50d = 0;
            } else {
                {
                    it = s.text_entries_32c.begin();
                    while (scenario_text_available(it, s.text_entries_32c)) {
                        scenario_text_entry(it).flag_0d6 = 1;
                        scenario_next_text_entry(it);
                    }
                }
            }
            break;
        case 14:
            s.field_518 = static_cast<TCommand1<int> *>(command)->arg0_08;
            goto keep_running;
        case 20:
            s.result_resources_390.start();
            goto keep_running;
        case 21:
            s.field_514 = 1;
            s.state_511 = 1;
            goto keep_running;
        case 22:
            {
                it = s.text_entries_32c.begin();
                while (scenario_text_available(it, s.text_entries_32c)) {
                    scenario_text_entry(it).flag_0d6 = 0;
                    scenario_next_text_entry(it);
                }
            }
            s.state_50d = 0;
            s.state_50f = 1;
            return -1;
        }
    }
keep_running:
    return 1;
}

} // namespace th105
