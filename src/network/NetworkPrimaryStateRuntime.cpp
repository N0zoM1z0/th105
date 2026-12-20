#include "NetworkOwners.hpp"
#include "input/BattleControlWord.hpp"

namespace th105 {

unsigned char CNetworkClient::enter_scene(signed char scene)
{
    CriticalSectionWrapper *lock = &packet_lock;
    lock->enter();
    const bool same = scene_packets[0].scene == scene;
    scene_packets[1].scene = scene;
    if (!same) {
        ScenePacket0C *packet = &scene_packets[1];
        unsigned char *buffer = packet_buffer;
        transport.send_client(
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result_004.value);
        lock->leave();
        return 0;
    }

    if (input_packet.tag_00c != scene) {
        reset_runtime();
        input_packet.tag_00c = scene_packets[1].scene;
    }
    lock->leave();

    input_lock.enter();
    unsigned int available = endpoints[0].queue_068.size();
    input_lock.leave();
    if (!available) {
        publish_input();
        return 0;
    }
    return 1;
}

void CNetworkClient::publish_input()
{
    CriticalSectionWrapper *lock = &packet_lock;
    lock->enter();
    if (input_packet.values_010.size() != 0) {
        unsigned short value = input->resolved_mask;
        input_packet.values_010[0] = static_cast<unsigned short>(value & BATTLE_PLAYER_INPUT_MASK);
    } else {
        unsigned short value = input->resolved_mask;
        input_packet.values_010.push_back(static_cast<unsigned short>(value & BATTLE_PLAYER_INPUT_MASK));
    }

    NetworkPacketBase8 *packet = &input_packet;
    unsigned char *buffer = packet_buffer;
    transport.send_client(
        buffer,
        packet->serialize(buffer),
        0x50,
        &packet->result_004.value);
    lock->leave();
}

unsigned char CNetworkServer::enter_scene(signed char scene)
{
    CriticalSectionWrapper *lock = &packet_lock;
    lock->enter();
    const bool same = scene == scene_packets[1].scene;
    scene_packets[0].scene = scene;
    if (!same) {
        ScenePacket0C *packet = &scene_packets[0];
        unsigned char *buffer = packet_buffer;
        transport.send_server(
            0,
            buffer,
            packet->serialize(buffer),
            0x50,
            &packet->result_004.value);
        lock->leave();
        return 0;
    }

    if (input_packet.tag_00c != scene) {
        reset_runtime();
        input_packet.tag_00c = scene_packets[0].scene;
    }
    lock->leave();

    input_lock.enter();
    unsigned int available = endpoints[0].queue_068.size();
    input_lock.leave();
    if (available < static_cast<unsigned int>(adaptive_delay)) {
        publish_input();
        return 0;
    }
    return 1;
}

} // namespace th105
