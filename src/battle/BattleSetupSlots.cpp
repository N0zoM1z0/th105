#include "input/ReplayStorage.hpp"
#include "GameMode.hpp"

#include <vector>

template __declspec(noinline) th105::ReplayStorageSlot &
    std::vector<th105::ReplayStorageSlot>::operator[](size_type);

namespace th105 {

// Records the match setup into a slot; a linked side keeps its input
// manager and combo buttons.
void ReplayStorage::save_setup_slot(signed char slot, MatchSetup *setup)
{
    if (slot < 0)
        return;
    if (slot > static_cast<signed char>(slots.size()))
        return;

    selected_slot = &slots[slot];
    for (int side = 0; side < 2; ++side) {
        selected_slot->character_keys[side] =
            static_cast<signed char>(setup->sides[side].character_key_00);
        selected_slot->palettes[side] = setup->sides[side].palette;
        selected_slot->decks[side] = setup->sides[side].deck;
        selected_slot->player_indices[side] = setup->sides[side].player_index;
        selected_slot->fighter_categories[side] = setup->sides[side].fighter_category;
        if (setup->sides[side].transition_link != 0) {
            selected_slot->combo_buttons[side] =
                setup->sides[side].transition_link->direct_combo_buttons;
            link_inputs[side] = setup->sides[side].transition_link->manager;
        } else {
            link_inputs[side] = 0;
        }
    }

    selected_slot->difficulty = static_cast<signed char>(setup->difficulty);
    selected_slot->stage = setup->stage;
    selected_slot->bgm_id = setup->bgm_id;
    selected_slot->seed = setup->seed_48;
    last_recorded_slot_index = slot > last_recorded_slot_index ? slot : last_recorded_slot_index;
}

// Restores a slot's setup for playback; linked sides read the replay's own
// injected inputs. The body reads the storage through one alias of `this`
// taken before the bounds check; VC8 then addresses the deck from its
// offset register, as the target does.
void ReplayStorage::load_setup_slot(signed char slot, MatchSetup *setup)
{
    if (slot < 0)
        return;

    ReplayStorage *storage = this;
    if (slot > static_cast<signed char>(storage->slots.size()))
        return;

    ReplayStorageSlot *selected = &storage->slots[slot];
    storage->playback_slot_index = slot;
    storage->selected_slot = selected;
    for (int side = 0; side < 2; ++side) {
        setup->sides[side].character_key_00 = storage->selected_slot->character_keys[side];
        setup->sides[side].palette = storage->selected_slot->palettes[side];
        setup->sides[side].deck = storage->selected_slot->decks[side];
        setup->sides[side].player_index = storage->selected_slot->player_indices[side];
        setup->sides[side].fighter_category = storage->selected_slot->fighter_categories[side];
        if ((storage->header.link_mask & (1 << side)) != 0) {
            storage->links[side].direct_combo_buttons =
                storage->selected_slot->combo_buttons[side];
            setup->sides[side].transition_link =
                ((storage->header.link_mask & (1 << side)) != 0) ? &storage->links[side] : 0;
        } else {
            setup->sides[side].transition_link = 0;
        }
    }

    setup->difficulty = storage->selected_slot->difficulty;
    setup->stage = storage->selected_slot->stage;
    setup->bgm_id = storage->selected_slot->bgm_id;
    setup->seed_48 = storage->selected_slot->seed;
}

static inline void rebind_link(
    PlayerInputLink *&link, unsigned char &combo_buttons, PlayerInputLink *replay_link,
    const PlayerInputLink *source)
{
    if (link != 0) {
        combo_buttons = source->direct_combo_buttons;
        link = replay_link;
    } else {
        link = 0;
    }
}

// A watcher records the match it receives and plays it through the
// replay's injected inputs.
void ReplayStorage::configure_watch_player(signed char slot, MatchSetup *setup)
{
    header.link_mask = static_cast<signed char>(
        2 * (setup->sides[1].transition_link != 0) +
        (setup->sides[0].transition_link != 0));
    save_setup_slot(slot, setup);
    injected[0].use_injected_input = 1;
    injected[0].injected_mask = 0;
    rebind_link(setup->sides[0].transition_link, links[0].direct_combo_buttons,
        &links[0], setup->sides[0].transition_link);
    injected[1].use_injected_input = 1;
    injected[1].injected_mask = 0;
    // The second side copies its buttons from the already rebound first link.
    rebind_link(setup->sides[1].transition_link, links[1].direct_combo_buttons,
        &links[1], setup->sides[0].transition_link);
}

} // namespace th105
