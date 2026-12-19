#pragma once

#include "NetworkBaseMembers.hpp"
#include "battle/GameMode.hpp"
#include "input/InputManager.hpp"
#include "network/transport/NetworkUdpEvent.hpp"
#include "network/transport/NetworkWinsockOwner.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include <stddef.h>

namespace th105 {

class NetworkAckInfoPacket40;
class NetworkRequestReplay10;
class ReplayPacket28;
class NetworkWinsockSendClientView;
struct PlayerSlotRecord;
struct BattleInputGate;
struct ReplayStorageLifetime;

// The profile record the server sends when it accepts a peer: both players'
// names and the server's score flags.
struct NetworkSessionProfile {
    char names[2][0x20];
    int score_flags;
};

// Frames the client ran ahead of and behind the server's input, summed
// every 60 frames.
struct NetworkFrameCounters {
    unsigned int ahead;
    unsigned int behind;
    unsigned int drift;

    void sample() { drift = behind + ahead; }
};

// A network match. The server and the client share this state; each keeps
// its own scene in scene_packets ([0] the server's, [1] the client's) and
// tags its input packets with it.
struct CNetworkBase {
public:
    CNetworkBase();
    virtual ~CNetworkBase();
    virtual void reset_runtime();
    virtual void import_setup(const MatchSetup *source) = 0;
    virtual bool export_setup(MatchSetup *destination) = 0;
    virtual void send_ack_info_if_ready() = 0;
    virtual void send_request_info() = 0;
    virtual void consume_ack_info(const NetworkAckInfoPacket40 *packet) = 0;
    virtual void publish_input() = 0;
    virtual void consume_input(const InputPacket24 *packet) = 0;
    virtual bool advance_frame() = 0;
    // Enter a scene; true once the peer is in it too and input is buffered.
    virtual unsigned char enter_scene(signed char scene) = 0;
    virtual void set_peer_scene(signed char scene) = 0;
    virtual int peer_scene() const = 0;
    virtual void update_delay(int value) = 0;
    virtual signed char current_delay() const = 0;
    virtual unsigned char disconnected() = 0;
    virtual unsigned char finish_session() = 0;

    NetworkSessionProfile profile;
    CriticalSectionWrapper packet_lock;
    ScenePacket0C scene_packets[2];
    unsigned short server_input;
    unsigned short client_input;
    signed char adaptive_delay;
    signed char delay;
    signed char pacing;
    unsigned char wait_frames;
    NetworkFrameCounters frame_counters;
    InputPacket24 input_packet;
    std::deque<short> queues[2];
    CriticalSectionWrapper input_lock;
    NetworkInputEndpoint7C endpoints[2];
    PlayerInputLink links[2];
    PlayerInputLink *local_link;
    CInputManagerEx *local_input;
    CInputManagerEx *input;
    MatchSetup setup;
    CriticalSectionWrapper setup_lock;
    DesignTextureHandle texture;
    ::CSprite sprites[2];
    unsigned char peer_joined;
    unsigned char export_pending;
    unsigned char ack_pending;
    unsigned char terminated;
    unsigned char option_flag;
    unsigned char reserved_3a9[3];
    int option_bits;
    int score_flags;
    NetworkWinsockState314CtorView socket_3b4;
    unsigned char packet_buffer[0x100];
    ReplayStorageLifetime *replay_storage;
    unsigned char ack_sequence;
    unsigned char reserved_6b9[3];
    unsigned int replay_sequence;
    // The replay length once the match has ended, 0 while it runs.
    unsigned int replay_end;
    unsigned int recovery_frames;
    std::deque<unsigned short> replay_values;

    void apply_profile(const char *name, unsigned char option);
    void bind_result_input(CInputManager *input, PlayerSlotRecord *player);
    void create_name_texture();
    void dispatch_replay_request(unsigned channel, const NetworkRequestReplay10 *request);
    void flush_replay_values();
    void mark_replay_end();
    void save_replay_if_enabled();
    NetworkWinsockSendClientView &sender()
    {
        return *reinterpret_cast<NetworkWinsockSendClientView *>(&socket_3b4);
    }
};

class CNetworkServer : public CNetworkBase, public INetworkUDPEventProc {
public:
    CNetworkServer();
    virtual ~CNetworkServer();
    virtual void reset_runtime();
    virtual void import_setup(const MatchSetup *source);
    virtual bool export_setup(MatchSetup *destination);
    virtual void send_ack_info_if_ready();
    virtual void send_request_info();
    virtual void consume_ack_info(const NetworkAckInfoPacket40 *packet);
    virtual void publish_input();
    virtual void consume_input(const InputPacket24 *packet);
    virtual bool advance_frame();
    virtual unsigned char enter_scene(signed char scene);
    virtual void set_peer_scene(signed char scene);
    virtual int peer_scene() const;
    virtual void update_delay(int value);
    virtual signed char current_delay() const;
    virtual unsigned char disconnected();
    virtual unsigned char finish_session();
    virtual void on_peer_data(unsigned slot, const void *payload, int size);
    virtual int route_payload(unsigned slot, int *code,
        const unsigned char *payload, int size, void **reply, unsigned short *reply_size);

    void send_packet(unsigned int channel, NetworkPacketBase8 *packet, int option);

    int delay_samples;
    int delay_sample_sum;
    unsigned int acked_sequence;
};

class CNetworkClient : public CNetworkBase, public INetworkUDPEventProc {
public:
    CNetworkClient();
    virtual ~CNetworkClient();
    virtual void import_setup(const MatchSetup *source);
    virtual bool export_setup(MatchSetup *destination);
    virtual void send_ack_info_if_ready();
    virtual void send_request_info();
    virtual void consume_ack_info(const NetworkAckInfoPacket40 *packet);
    virtual void publish_input();
    virtual void consume_input(const InputPacket24 *packet);
    virtual bool advance_frame();
    virtual unsigned char enter_scene(signed char scene);
    virtual void set_peer_scene(signed char scene);
    virtual int peer_scene() const;
    virtual void update_delay(int value);
    virtual signed char current_delay() const;
    virtual unsigned char disconnected();
    virtual unsigned char finish_session();
    virtual void on_accepted(unsigned code, const void *payload, unsigned size);
    virtual void on_rejected(unsigned code);
    virtual void on_primary_data(const void *payload, int size);
    virtual void on_peer_data(unsigned slot, const void *payload, int size);
    virtual int route_payload(unsigned slot, int *code,
        const unsigned char *payload, int size, void **reply, unsigned short *reply_size);

    int send_packet(NetworkPacketBase8 *packet, int option);
    int send_simple_packet(NetworkPacketBase8 *packet, int option);
    int send_delay(unsigned char value);
    void consume_replay(ReplayPacket28 *packet);
    void pump_replay_request();

    // 1 when the server accepted this client as a watcher.
    int watching;
};

typedef char NetworkBaseSize[sizeof(CNetworkBase) == 0x6dc ? 1 : -1];
typedef char NetworkServerSize[sizeof(CNetworkServer) == 0x6ec ? 1 : -1];
typedef char NetworkClientSize[sizeof(CNetworkClient) == 0x6e4 ? 1 : -1];
typedef char NetworkBaseLayout[
    offsetof(CNetworkBase, packet_lock) == 0x48 &&
    offsetof(CNetworkBase, scene_packets) == 0x64 &&
    offsetof(CNetworkBase, server_input) == 0x7c &&
    offsetof(CNetworkBase, adaptive_delay) == 0x80 &&
    offsetof(CNetworkBase, frame_counters) == 0x84 &&
    offsetof(CNetworkBase, input_packet) == 0x90 &&
    offsetof(CNetworkBase, input_lock) == 0xdc &&
    offsetof(CNetworkBase, endpoints) == 0xf8 &&
    offsetof(CNetworkBase, links) == 0x1f0 &&
    offsetof(CNetworkBase, input) == 0x208 &&
    offsetof(CNetworkBase, setup) == 0x20c &&
    offsetof(CNetworkBase, setup_lock) == 0x25c &&
    offsetof(CNetworkBase, texture) == 0x278 &&
    offsetof(CNetworkBase, peer_joined) == 0x3a4 &&
    offsetof(CNetworkBase, option_bits) == 0x3ac &&
    offsetof(CNetworkBase, socket_3b4) == 0x3b4 &&
    offsetof(CNetworkBase, packet_buffer) == 0x5b4 &&
    offsetof(CNetworkBase, replay_storage) == 0x6b4 &&
    offsetof(CNetworkBase, replay_end) == 0x6c0 &&
    offsetof(CNetworkBase, replay_values) == 0x6c8 &&
    offsetof(CNetworkServer, delay_samples) == 0x6e0 &&
    offsetof(CNetworkServer, acked_sequence) == 0x6e8 &&
    offsetof(CNetworkClient, watching) == 0x6e0 ? 1 : -1];

extern CNetworkBase *g_network_session;

} // namespace th105
