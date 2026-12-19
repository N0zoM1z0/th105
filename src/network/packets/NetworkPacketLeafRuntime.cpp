#include "network/NetworkOwners.hpp"
#include "network/transport/NetworkWinsockSendClient.hpp"
#include "ui/connect/ConnectConfigFile.hpp"
#include "NetworkInputPacket.hpp"
#include "NetworkReplayRequestPacket.hpp"
#include "NetworkReplayPacket.hpp"
#include "engine/CriticalSectionWrapper.hpp"

#include <deque>
#include <string.h>

namespace th105 {

struct ReplayPacketDequeOwner28 {
    unsigned char reserved_000[0x14];
    std::deque<unsigned short> values_014;

    ~ReplayPacketDequeOwner28();
};


class NetworkInputSinkView {
public:
    void flush_to(std::deque<unsigned short> *destination);
    void reset_locked();
    void append_replay_value(unsigned short value);
    void build_replay_filename(
        char *output,
        const char *player0_name,
        const char *player1_name);
    void save_replay(const char *path);
};


extern "C" const char connect_config_file[];
extern "C" const char connect_config_section[];
extern "C" const char network_save_replay_key[] = "savereplay";

class NetworkReplayBufferView {
public:
    void reset_428b70();
};

class ScopedNetworkCriticalSection {
public:
    explicit ScopedNetworkCriticalSection(CriticalSectionWrapper *lock)
        : lock_(lock)
    {
        lock_->enter();
    }

    ~ScopedNetworkCriticalSection()
    {
        lock_->leave();
    }

private:
    CriticalSectionWrapper *lock_;
};

class NetworkReplayStateView {
public:
    void reset_locked();

    unsigned char reserved_000[0x104];
    NetworkReplayBufferView *buffer_104;
    unsigned char reserved_108[0x1c];
    CriticalSectionWrapper critical_124;
};

struct ReplayDecoded256 {
    unsigned int sequence;
    unsigned int metadata;
    unsigned char tag;
    unsigned char count_009;
    unsigned short values_00a[123];
};

extern "C" void __cdecl decompress_network_replay(
    const void *source,
    unsigned int source_size,
    void *destination,
    unsigned int destination_size);
extern "C" unsigned char __cdecl compress_network_replay(
    const void *source,
    unsigned int source_size,
    void *destination,
    unsigned int destination_size);
extern "C" {
int g_replay_request_poll_counter;
}

ReplayPacketDequeOwner28::~ReplayPacketDequeOwner28()
{
}

unsigned int NetworkRequestReplay10::serialize(void *buffer)
{
    unsigned char *output = static_cast<unsigned char *>(buffer);
    output[0] = 11;
    memcpy(output + 1, &value_008, sizeof(value_008));
    output[5] = tag_00c;
    return 6;
}

void NetworkRequestReplay10::parse(const unsigned char *input)
{
    memcpy(&value_008, input + 1, sizeof(value_008));
    tag_00c = input[5];
}

void InputPacket24::parse(const unsigned char *input)
{
    ++input;
    memcpy(&sequence_008, input, sizeof(sequence_008));
    input += 4;
    tag_00c = *input++;
    unsigned char count = *input++;

    values_010.clear();
    if (count >= 100)
        return;
    for (unsigned char index = 0; index < count; ++index) {
        values_010.push_back(*reinterpret_cast<const unsigned short *>(input));
        input += 2;
    }
}

unsigned int InputPacket24::serialize(void *buffer)
{
    unsigned char *output = static_cast<unsigned char *>(buffer);
    *output++ = 3;
    memcpy(output, &sequence_008, sizeof(sequence_008));
    output += 4;
    *output++ = tag_00c;
    *output++ = static_cast<unsigned char>(values_010.size());
    if (values_010.size() < 100) {
        unsigned int index = 0;
        if (values_010.size() > 0) {
            do {
                const unsigned short &value = values_010[index];
                memcpy(output, &value, sizeof(value));
                output += 2;
                ++index;
            } while (index < values_010.size());
        }
    }
    return static_cast<unsigned int>(
        output - static_cast<unsigned char *>(buffer));
}

unsigned int ReplayPacket28::serialize(void *buffer)
{
    unsigned char *output = static_cast<unsigned char *>(buffer);
    output[0] = 9;

    ReplayDecoded256 decoded;
    decoded.sequence = sequence_008;
    decoded.metadata = metadata;
    decoded.tag = tag_010;
    const std::deque<unsigned short> &values = values_014;
    decoded.count_009 = static_cast<unsigned char>(values.size());
    unsigned short *value = decoded.values_00a;
    unsigned int index = 0;
    if (values.size() > 0) {
        do {
            *value++ = values[index];
            ++index;
        } while (index < values.size());
    }

    unsigned char compressed_size = compress_network_replay(
        &decoded,
        reinterpret_cast<unsigned char *>(value) -
            reinterpret_cast<unsigned char *>(&decoded),
        output + 2,
        254);
    output[1] = compressed_size;
    return compressed_size + 2;
}

void ReplayPacket28::parse(const unsigned char *input)
{
    ReplayDecoded256 decoded;
    decompress_network_replay(
        input + 2, input[1], &decoded, sizeof(decoded));

    sequence_008 = decoded.sequence;
    metadata = decoded.metadata;
    tag_010 = decoded.tag;
    unsigned char count = decoded.count_009;
    const unsigned short *value = decoded.values_00a;
    values_014.clear();
    if (count > 100) {
        sequence_008 = 0;
        metadata = 0;
    } else if (count > 0) {
        int remaining = count;
        do {
            values_014.push_back(*value);
            ++value;
        } while (--remaining != 0);
    }
}

int CNetworkClient::send_simple_packet(
    NetworkPacketBase8 *packet, int option)
{
    return sender().send_client(
        packet_buffer,
        packet->serialize(packet_buffer),
        option,
        0);
}

void CNetworkBase::flush_replay_values()
{
    if (replay_storage != 0) {
        CriticalSectionWrapper *lock = &input_lock;
        lock->enter();
        reinterpret_cast<NetworkInputSinkView *>(replay_storage)->flush_to(&replay_values);
        lock->leave();
    }
}

// A watcher asks the server for more replay frames every fourth frame.
void CNetworkClient::pump_replay_request()
{
    if (++g_replay_request_poll_counter % 4 == 0) {
        NetworkRequestReplay10 packet;
        packet.tag_00c = ack_sequence;
        packet.value_008 = replay_sequence;
        NetworkPacketBase8 *request = &packet;
        sender().send_client(
            packet_buffer,
            request->serialize(packet_buffer),
            0x20,
            0);
    }
}

void CNetworkBase::save_replay_if_enabled()
{
    char path[260];
    if (g_connect_config_ini.has_file(connect_config_file) &&
        g_connect_config_ini.read_uint(
            connect_config_section, network_save_replay_key)) {
        ScopedNetworkCriticalSection scope(&input_lock);
        reinterpret_cast<NetworkInputSinkView *>(replay_storage)->reset_locked();
        for (std::deque<unsigned short>::iterator it = replay_values.begin();
             it != replay_values.end();
             ++it) {
            reinterpret_cast<NetworkInputSinkView *>(replay_storage)->append_replay_value(
                static_cast<unsigned short>(*it));
        }
        reinterpret_cast<NetworkInputSinkView *>(replay_storage)->build_replay_filename(
            path, profile.names[0], profile.names[1]);
        reinterpret_cast<NetworkInputSinkView *>(replay_storage)->save_replay(path);
        reinterpret_cast<NetworkInputSinkView *>(replay_storage)->reset_locked();
    }
}

void CNetworkBase::apply_profile(const char *name, unsigned char option)
{
    strcpy_s(profile.names[0], sizeof(profile.names[0]), name);
    option_flag = option;
}

void NetworkReplayStateView::reset_locked()
{
    ScopedNetworkCriticalSection scope(&critical_124);
    buffer_104->reset_428b70();
}

typedef char InputPacket24_size[
    sizeof(InputPacket24) == 0x24 ? 1 : -1];
typedef char ReplayPacket28_size[
    sizeof(ReplayPacket28) == 0x28 ? 1 : -1];
typedef char ReplayPacketDequeOwner28_size[
    sizeof(ReplayPacketDequeOwner28) == 0x28 ? 1 : -1];
typedef char ReplayDecoded256_size[
    sizeof(ReplayDecoded256) == 0x100 ? 1 : -1];
typedef char NetworkReplayStateView_critical_offset[
    offsetof(NetworkReplayStateView, critical_124) == 0x124 ? 1 : -1];

} // namespace th105
