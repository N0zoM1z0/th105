#pragma once

#include "NetworkPacketBase.hpp"
#include <stddef.h>

namespace th105 {

class CDPP_REQ_INFO : public IPacket {
public:
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *) {}
};

class CDPP_DELAY : public IPacket {
public:
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input) { delay = input[1]; }

    unsigned char delay;
};

class CDPP_SCENE_ACK : public IPacket {
public:
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *input) { scene = input[1]; }

    unsigned char scene;
};

class CDPP_TERMINATE : public IPacket {
public:
    virtual unsigned int serialize(void *buffer);
    virtual void parse(const unsigned char *) {}
};

typedef char NetworkRequestInfoExtent[sizeof(CDPP_REQ_INFO) == 8 ? 1 : -1];
typedef char NetworkDelayPacketExtent[sizeof(CDPP_DELAY) == 0x0c ? 1 : -1];
typedef char NetworkDelayPayloadOffset[
    offsetof(CDPP_DELAY, delay) == 8 ? 1 : -1];
typedef char SceneAckPacketExtent[sizeof(CDPP_SCENE_ACK) == 0x0c ? 1 : -1];
typedef char SceneAckPacketPayloadOffset[
    offsetof(CDPP_SCENE_ACK, scene) == 8 ? 1 : -1];
typedef char NetworkTerminatePacketExtent[
    sizeof(CDPP_TERMINATE) == 8 ? 1 : -1];

} // namespace th105
