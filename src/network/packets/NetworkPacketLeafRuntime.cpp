#include "network/NetworkProtocol.hpp"
#include "network/NetworkOwners.hpp"
#include "input/ReplayStorage.hpp"
#include "ui/connect/ConnectConfigFile.hpp"
#include "NetworkInputPacket.hpp"
#include "NetworkReplayRequestPacket.hpp"
#include "NetworkReplayPacket.hpp"
#include "engine/CCriticalSection.hpp"

#include <deque>
#include <string.h>

namespace th105 {

struct ReplayPacketDequeOwner {
    unsigned char packet_head[0x14];
    std::deque<unsigned short> inputs;

    ~ReplayPacketDequeOwner();
};



extern "C" const char connect_config_file[];
extern "C" const char connect_config_section[];
extern "C" const char network_save_replay_key[] = "savereplay";

class ScopedNetworkCriticalSection {
public:
    explicit ScopedNetworkCriticalSection(CCriticalSection *lock)
        : lock_(lock)
    {
        lock_->enter();
    }

    ~ScopedNetworkCriticalSection()
    {
        lock_->leave();
    }

private:
    CCriticalSection *lock_;
};

struct ReplayPacketRecord {
    unsigned int frame_count;
    unsigned int replay_end;
    unsigned char match_serial;
    unsigned char count;
    unsigned short values[123];
};

// The score file codec (0x004067F0 and 0x00406890) also packs replay packets.
unsigned __cdecl encode_score_payload(const unsigned char *, unsigned, unsigned char *, unsigned);
unsigned __cdecl decode_score_payload(const unsigned char *, unsigned, unsigned char *, unsigned);
extern "C" {
int g_replay_request_poll_counter;
}

ReplayPacketDequeOwner::~ReplayPacketDequeOwner()
{
}

unsigned int CDPP_REQ_REPLAY::serialize(void *buffer)
{
    unsigned char *output = static_cast<unsigned char *>(buffer);
    output[0] = SessionRequestReplay;
    memcpy(output + 1, &first_frame, sizeof(first_frame));
    output[5] = match_serial;
    return 6;
}

void CDPP_REQ_REPLAY::parse(const unsigned char *input)
{
    memcpy(&first_frame, input + 1, sizeof(first_frame));
    match_serial = input[5];
}

void CDPP_INPUT::parse(const unsigned char *input)
{
    ++input;
    memcpy(&frame_count, input, sizeof(frame_count));
    input += 4;
    scene = *input++;
    unsigned char count = *input++;

    inputs.clear();
    if (count >= 100)
        return;
    for (unsigned char index = 0; index < count; ++index) {
        inputs.push_back(*reinterpret_cast<const unsigned short *>(input));
        input += 2;
    }
}

unsigned int CDPP_INPUT::serialize(void *buffer)
{
    unsigned char *output = static_cast<unsigned char *>(buffer);
    *output++ = SessionInput;
    memcpy(output, &frame_count, sizeof(frame_count));
    output += 4;
    *output++ = scene;
    *output++ = static_cast<unsigned char>(inputs.size());
    if (inputs.size() < 100) {
        unsigned int index = 0;
        if (inputs.size() > 0) {
            do {
                const unsigned short &value = inputs[index];
                memcpy(output, &value, sizeof(value));
                output += 2;
                ++index;
            } while (index < inputs.size());
        }
    }
    return static_cast<unsigned int>(
        output - static_cast<unsigned char *>(buffer));
}

unsigned int CDPP_REPLAY::serialize(void *buffer)
{
    unsigned char *output = static_cast<unsigned char *>(buffer);
    output[0] = SessionReplay;

    ReplayPacketRecord decoded;
    decoded.frame_count = frame_count;
    decoded.replay_end = replay_end;
    decoded.match_serial = match_serial;
    const std::deque<unsigned short> &values = inputs;
    decoded.count = static_cast<unsigned char>(values.size());
    unsigned short *value = decoded.values;
    unsigned int index = 0;
    if (values.size() > 0) {
        do {
            *value++ = values[index];
            ++index;
        } while (index < values.size());
    }

    unsigned char compressed_size = static_cast<unsigned char>(encode_score_payload(
        reinterpret_cast<const unsigned char *>(&decoded),
        reinterpret_cast<unsigned char *>(value) -
            reinterpret_cast<unsigned char *>(&decoded),
        output + 2,
        254));
    output[1] = compressed_size;
    return compressed_size + 2;
}

void CDPP_REPLAY::parse(const unsigned char *input)
{
    ReplayPacketRecord decoded;
    decode_score_payload(
        input + 2, input[1],
        reinterpret_cast<unsigned char *>(&decoded), sizeof(decoded));

    frame_count = decoded.frame_count;
    replay_end = decoded.replay_end;
    match_serial = decoded.match_serial;
    unsigned char count = decoded.count;
    const unsigned short *value = decoded.values;
    inputs.clear();
    if (count > 100) {
        frame_count = 0;
        replay_end = 0;
    } else if (count > 0) {
        int remaining = count;
        do {
            inputs.push_back(*value);
            ++value;
        } while (--remaining != 0);
    }
}

int CNetworkClient::send_simple_packet(
    IPacket *packet, int option)
{
    return transport.send_client(
        packet_buffer,
        packet->serialize(packet_buffer),
        option,
        0);
}

void CNetworkBase::flush_replay_values()
{
    if (replay_storage != 0) {
        CCriticalSection *lock = &input_lock;
        lock->enter();
        replay_storage->copy_controls_to(&replay_values);
        lock->leave();
    }
}

// A watcher asks the server for more replay frames every fourth frame.
void CNetworkClient::pump_replay_request()
{
    if (++g_replay_request_poll_counter % 4 == 0) {
        CDPP_REQ_REPLAY packet;
        packet.match_serial = match_serial;
        packet.first_frame = replay_frames_received;
        IPacket *request = &packet;
        transport.send_client(
            packet_buffer,
            request->serialize(packet_buffer),
            0x20,
            0);
    }
}

void CNetworkBase::save_replay_if_enabled()
{
    char path[260];
    if (g_configex_ini.has_file(connect_config_file) &&
        g_configex_ini.read_uint(
            connect_config_section, network_save_replay_key)) {
        ScopedNetworkCriticalSection scope(&input_lock);
        replay_storage->reset_locked();
        for (std::deque<unsigned short>::iterator it = replay_values.begin();
             it != replay_values.end();
             ++it) {
            replay_storage->queue_control_word(
                static_cast<unsigned short>(*it));
        }
        replay_storage->build_filename(
            path, profile.names[0], profile.names[1]);
        replay_storage->save(path);
        replay_storage->reset_locked();
    }
}

void CNetworkBase::apply_profile(const char *name, unsigned char option)
{
    strcpy_s(profile.names[0], sizeof(profile.names[0]), name);
    option_flag = option;
}

// Drops the selected match's control words.
void ReplayStorage::reset_locked()
{
    ScopedNetworkCriticalSection scope(&control_queue_lock);
    selected_slot->clear_controls();
}

typedef char CDPP_INPUT_size[
    sizeof(CDPP_INPUT) == 0x24 ? 1 : -1];
typedef char CDPP_REPLAY_size[
    sizeof(CDPP_REPLAY) == 0x28 ? 1 : -1];
typedef char ReplayPacketDequeOwner_size[
    sizeof(ReplayPacketDequeOwner) == 0x28 ? 1 : -1];
typedef char ReplayPacketRecord_size[
    sizeof(ReplayPacketRecord) == 0x100 ? 1 : -1];

} // namespace th105
