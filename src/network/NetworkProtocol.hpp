#pragma once

namespace th105 {

// First byte of a datagram between two CNetworkUDP transports.
enum NetworkTransportOpcode {
    TransportRouteProbe = 1,    // Forwarded unless the claimed endpoint is the receiver.
    TransportRouteForward = 2,  // Carries the prober's address to the probed peer.
    TransportRouteReply = 3,
    TransportCapacityReport = 4,
    TransportJoinRequest = 5,
    TransportJoinAccept = 6,
    TransportJoinReject = 7,
    TransportJoinRedirect = 8,  // Up to four peers that still have room.
    TransportDisconnect = 11,
    TransportHostData = 13,     // From the host to a peer it accepted.
    TransportPeerData = 14      // From a peer to its host.
};

// First byte of the session packets (CDPP_*) carried as host or peer data.
enum NetworkSessionOpcode {
    SessionScene = 1,
    SessionSceneAck = 2,
    SessionInput = 3,
    SessionAckInfo = 4,
    SessionRequestInfo = 5,
    SessionDelay = 7,
    SessionTerminate = 8,
    SessionReplay = 9,
    SessionReplayAlternate = 10, // Parsed like SessionReplay; no sender in this build.
    SessionRequestReplay = 11
};

} // namespace th105
