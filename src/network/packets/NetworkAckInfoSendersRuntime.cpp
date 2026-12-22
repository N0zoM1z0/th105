#include "network/NetworkOwners.hpp"
#include "NetworkAckInfoPacket.hpp"

namespace th105 {

// The client sends its deck once the server's setup has arrived and Select
// has published its own.
void CNetworkClient::send_ack_info_if_ready()
{
    CCriticalSection *lock = &setup_lock;
    lock->enter();
    const unsigned char ready = export_pending & ack_pending;
    lock->leave();
    if (!ready)
        return;

    CDPP_ACK_INFO packet;
    lock->enter();
    packet.decks[1] = setup.sides[1].deck;
    packet.combo_buttons[1] = setup.sides[1].transition_link->direct_combo_buttons;
    IPacket *request = &packet;
    transport.send_client(
        packet_buffer,
        request->serialize(packet_buffer),
        0,
        0);
    lock->leave();
}

void CNetworkServer::send_ack_info_if_ready()
{
    CCriticalSection *lock = &setup_lock;
    lock->enter();
    const unsigned char ready = ack_pending;
    lock->leave();
    if (!ready)
        return;

    CDPP_ACK_INFO packet;
    lock->enter();
    packet.character_keys[0] = setup.sides[0].character_key;
    packet.palettes[0] = setup.sides[0].palette;
    packet.character_keys[1] = setup.sides[1].character_key;
    packet.palettes[1] = setup.sides[1].palette;
    packet.decks[0] = setup.sides[0].deck;
    packet.combo_buttons[0] = setup.sides[0].transition_link->direct_combo_buttons;
    packet.stage = setup.stage;
    packet.bgm_id = setup.bgm_id;
    packet.seed = setup.seed;
    IPacket *request = &packet;
    transport.send_server(
        0,
        packet_buffer,
        request->serialize(packet_buffer),
        0,
        0);
    lock->leave();
}

} // namespace th105
