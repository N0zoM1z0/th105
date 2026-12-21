#include "NetworkOwners.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "input/InputSelection.hpp"
#include "network/packets/NetworkAckInfoPacket.hpp"

namespace th105 {

class ScopedClientStateLock {
public:
    explicit ScopedClientStateLock(CriticalSectionWrapper *lock) : lock_(lock) { lock_->enter(); }
    ~ScopedClientStateLock() { lock_->leave(); }
private:
    CriticalSectionWrapper *lock_;
};

// A watcher takes both sides from each new ACK info; a player takes the
// server's side and loads its own deck from the local profile.
void CNetworkClient::consume_ack_info(const NetworkAckInfoPacket40 *packet)
{
    ScopedClientStateLock scope(&setup_lock);
    if (watching == 1) {
        if (ack_sequence != packet->sequence) {
            set_peer_scene(3);
            ack_sequence = packet->sequence;
            replay_sequence = 0;
            replay_end = 0;
            for (int i = 0; i < 2; ++i) {
                setup.sides[i].character_key_00 = packet->character_keys[i];
                setup.sides[i].palette = packet->palettes[i];
                setup.sides[i].deck = packet->decks[i];
                setup.sides[i].transition_link->direct_combo_buttons =
                    packet->combo_buttons[i];
            }
            setup.stage = packet->stage;
            setup.bgm_id = packet->bgm_id;
            setup.seed_48 = packet->seed;
        }
    } else {
        setup.sides[0].character_key_00 = packet->character_keys[0];
        setup.sides[0].palette = packet->palettes[0];
        setup.sides[1].character_key_00 = packet->character_keys[1];
        setup.sides[1].palette = packet->palettes[1];
        setup.sides[0].deck = packet->decks[0];
        setup.sides[0].transition_link->direct_combo_buttons = packet->combo_buttons[0];
        get_player_slot_record(0)->saved_deck(
            &setup.sides[1].deck, setup.sides[1].character_key_00);
        setup.stage = packet->stage;
        setup.bgm_id = packet->bgm_id;
        setup.seed_48 = packet->seed;
    }
    export_pending = 1;
}

} // namespace th105
