#pragma once

#include "NetworkBaseMembers.hpp"
#include "NetworkStateRecord.hpp"
#include "NetworkUdpEvent.hpp"
#include "NetworkWinsockOwner.hpp"
#include "battle/EffectSprite.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include <stddef.h>

namespace th105 {

struct NetworkReplayRecord24;

// The original primary table has 17 slots, including destruction and reset.
struct CNetworkBase {
public:
    CNetworkBase();
    virtual ~CNetworkBase();
    virtual void reset_runtime();
    virtual void import_state(const NetworkStateRecord4C *source) = 0;
    virtual bool export_state(NetworkStateRecord4C *destination) = 0;
    virtual void send_ack_info_if_ready() = 0;
    virtual void send_request_info() = 0;
    virtual void import_aux(const void *record) = 0;
    virtual void publish_input() = 0;
    virtual void consume_record(const NetworkReplayRecord24 *record) = 0;
    virtual bool maintain_endpoints() = 0;
    virtual unsigned char sync_peer_state(unsigned char value) = 0;
    virtual void set_state(signed char value) = 0;
    virtual int state() const = 0;
    virtual void update_delay(int value) = 0;
    virtual signed char read_status_byte() const = 0;
    virtual unsigned char flush_send_state() = 0;
    virtual unsigned char send_state() = 0;

    unsigned char reserved_004[0x44];
    CriticalSectionWrapper critical_048;
    ScenePacket0C scene_packets_064[2];
    unsigned char reserved_07c[0x14];
    InputPacket24 input_packet_090;
    std::deque<short> queues_0b4[2];
    CriticalSectionWrapper critical_0dc;
    NetworkInputEndpoint7C endpoints_0f8[2];
    unsigned char input_records_1f0[0x1c];
    NetworkQueuePair48 queue_pair_20c;
    unsigned char reserved_254[0x08];
    CriticalSectionWrapper critical_25c;
    DesignTextureHandle texture_278;
    ::CSprite sprites_27c[2];
    unsigned char state_3a4;
    unsigned char reserved_3a5[7];
    unsigned int state_3ac;
    unsigned int score_value_3b0;
    NetworkWinsockState314CtorView socket_3b4;
    std::deque<short> replay_values_6c8;
};

// Callback implementations in the secondary table receive the interface at
// +0x6DC. Its state dword is part of the eight-byte native subobject.
class CNetworkServer : public CNetworkBase, public INetworkUDPEventProc {
public:
    CNetworkServer();
    virtual ~CNetworkServer();
    virtual void reset_runtime();
    virtual void import_state(const NetworkStateRecord4C *source);
    virtual bool export_state(NetworkStateRecord4C *destination);
    virtual void send_ack_info_if_ready();
    virtual void send_request_info();
    virtual void import_aux(const void *record);
    virtual void publish_input();
    virtual void consume_record(const NetworkReplayRecord24 *record);
    virtual bool maintain_endpoints();
    virtual unsigned char sync_peer_state(unsigned char value);
    virtual void set_state(signed char value);
    virtual int state() const;
    virtual void update_delay(int value);
    virtual signed char read_status_byte() const;
    virtual unsigned char flush_send_state();
    virtual unsigned char send_state();
    virtual void on_peer_data(unsigned slot, const void *payload, int size);
    virtual int route_payload(unsigned slot, int *code,
        const unsigned char *payload, int size, void **reply, unsigned short *reply_size);

private:
    unsigned char server_tail_6e4[8];
};

class CNetworkClient : public CNetworkBase, public INetworkUDPEventProc {
public:
    CNetworkClient();
    virtual ~CNetworkClient();
    virtual void import_state(const NetworkStateRecord4C *source);
    virtual bool export_state(NetworkStateRecord4C *destination);
    virtual void send_ack_info_if_ready();
    virtual void send_request_info();
    virtual void import_aux(const void *record);
    virtual void publish_input();
    virtual void consume_record(const NetworkReplayRecord24 *record);
    virtual bool maintain_endpoints();
    virtual unsigned char sync_peer_state(unsigned char value);
    virtual void set_state(signed char value);
    virtual int state() const;
    virtual void update_delay(int value);
    virtual signed char read_status_byte() const;
    virtual unsigned char flush_send_state();
    virtual unsigned char send_state();
    virtual void on_accepted(unsigned code, const void *payload, unsigned size);
    virtual void on_rejected(unsigned code);
    virtual void on_primary_data(const void *payload, int size);
    virtual void on_peer_data(unsigned slot, const void *payload, int size);
    virtual int route_payload(unsigned slot, int *code,
        const unsigned char *payload, int size, void **reply, unsigned short *reply_size);
};

typedef char NetworkBaseSize[sizeof(CNetworkBase) == 0x6dc ? 1 : -1];
typedef char NetworkServerSize[sizeof(CNetworkServer) == 0x6ec ? 1 : -1];
typedef char NetworkClientSize[sizeof(CNetworkClient) == 0x6e4 ? 1 : -1];
typedef char NetworkTextureOffset[offsetof(CNetworkBase, texture_278) == 0x278 ? 1 : -1];
typedef char NetworkSocketOffset[offsetof(CNetworkBase, socket_3b4) == 0x3b4 ? 1 : -1];
typedef char NetworkEndpointOffset[offsetof(CNetworkBase, endpoints_0f8) == 0xf8 ? 1 : -1];
typedef char NetworkQueueOffset[offsetof(CNetworkBase, queue_pair_20c) == 0x20c ? 1 : -1];

extern CNetworkBase *g_network_session;

} // namespace th105
