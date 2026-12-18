#include "NetworkWinsockSendClient.hpp"
#include "ui/ConnectConfigFile.hpp"
#include "NetworkInputPacket.hpp"
#include "NetworkReplayRequestPacket.hpp"
#include "NetworkReplayPacket.hpp"
#include "../engine/CriticalSectionWrapper.hpp"

#include <deque>
#include <string.h>

namespace th105 {

class PacketSerializeView {
public:
    virtual unsigned int serialize(void *buffer);
};



struct ReplayPacketDequeOwner28 {
    unsigned char reserved_000[0x14];
    std::deque<short> values_014;

    ~ReplayPacketDequeOwner28();
};


class NetworkInputSinkView {
public:
    void flush_to(std::deque<short> *destination);
    void reset_locked_44d700();
    void append_replay_value_42b270(unsigned short value);
    void build_replay_filename_42a560(
        char *output,
        const char *player0_name,
        const char *player1_name);
    void save_replay_428d90(const char *path);
};


extern "C" const char connect_config_file[];
extern "C" const char connect_config_section[];
extern "C" const char network_save_replay_key[] = "savereplay";

class NetworkClientPacketOwnerView {
public:
    virtual ~NetworkClientPacketOwnerView();
    int send_simple_packet(PacketSerializeView *packet, int option);
    void pump_replay_request_44d880();
    void flush_replay_values_44d800();
    void save_replay_if_enabled_44e2c0();

    char player0_name_004[0x20];
    char player1_name_024[0x20];
    unsigned char reserved_044[0x98];
    CriticalSectionWrapper replay_critical;
    unsigned char reserved_0f8[0x2bc];
    NetworkWinsockSendClientView sender;
    unsigned char packet_buffer[0x100];
    NetworkInputSinkView *input_sink;
    unsigned char expected_tag;
    unsigned char reserved_6b9[3];
    unsigned int replay_sequence;
    unsigned int replay_metadata;
    unsigned char reserved_6c4[4];
    std::deque<short> replay_values;
};

class ConnectSessionRuntimeView {
public:
    void apply_profile_44d7d0(const char *profile, unsigned char side);

    unsigned char reserved_000[4];
    char profile_004[0x20];
    unsigned char reserved_024[0x384];
    unsigned char side_3a8;
};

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
    void reset_locked_44d700();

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
    short values_00a[123];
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
        values_010.push_back(*reinterpret_cast<const short *>(input));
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
                const short &value = values_010[index];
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
    const std::deque<short> &values = values_014;
    decoded.count_009 = static_cast<unsigned char>(values.size());
    short *value = decoded.values_00a;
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
    const short *value = decoded.values_00a;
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

int NetworkClientPacketOwnerView::send_simple_packet(
    PacketSerializeView *packet, int option)
{
    return sender.send_client(
        packet_buffer,
        packet->serialize(packet_buffer),
        option,
        0);
}

void NetworkClientPacketOwnerView::flush_replay_values_44d800()
{
    if (input_sink != 0) {
        CriticalSectionWrapper *lock = &replay_critical;
        lock->enter();
        input_sink->flush_to(&replay_values);
        lock->leave();
    }
}

void NetworkClientPacketOwnerView::pump_replay_request_44d880()
{
    if (++g_replay_request_poll_counter % 4 == 0) {
        NetworkRequestReplay10 packet;
        packet.tag_00c = expected_tag;
        packet.value_008 = replay_sequence;
        NetworkPacketBase8 *request = &packet;
        sender.send_client(
            packet_buffer,
            request->serialize(packet_buffer),
            0x20,
            0);
    }
}

void NetworkClientPacketOwnerView::save_replay_if_enabled_44e2c0()
{
    char path[260];
    if (g_connect_config_ini.has_file_40f0b0(connect_config_file) &&
        g_connect_config_ini.read_uint_40f100(
            connect_config_section, network_save_replay_key)) {
        ScopedNetworkCriticalSection scope(&replay_critical);
        input_sink->reset_locked_44d700();
        for (std::deque<short>::iterator it = replay_values.begin();
             it != replay_values.end();
             ++it) {
            input_sink->append_replay_value_42b270(
                static_cast<unsigned short>(*it));
        }
        input_sink->build_replay_filename_42a560(
            path, player0_name_004, player1_name_024);
        input_sink->save_replay_428d90(path);
        input_sink->reset_locked_44d700();
    }
}

void ConnectSessionRuntimeView::apply_profile_44d7d0(
    const char *profile, unsigned char side)
{
    strcpy_s(profile_004, sizeof(profile_004), profile);
    side_3a8 = side;
}

void NetworkReplayStateView::reset_locked_44d700()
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
typedef char NetworkClientPacketOwnerView_replay_offset[
    offsetof(NetworkClientPacketOwnerView, replay_values) == 0x6c8 ? 1 : -1];
typedef char NetworkReplayStateView_critical_offset[
    offsetof(NetworkReplayStateView, critical_124) == 0x124 ? 1 : -1];

} // namespace th105

typedef char NetworkClientPacketSenderOffset[offsetof(th105::NetworkClientPacketOwnerView,sender)==0x3b4?1:-1];
typedef char NetworkClientPacketBufferOffset[offsetof(th105::NetworkClientPacketOwnerView,packet_buffer)==0x5b4?1:-1];
