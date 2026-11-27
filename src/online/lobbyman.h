#ifndef ONLINE_LOBBYMAN_H
#define ONLINE_LOBBYMAN_H

#include "common.h"
#include "dirtysock/lobbyapi.h"

// The online lobby (names from the July 17 prototype). Only the members and methods used by decompiled code
// are declared.
class LobbyMan {
public:
    void onincomingmsg(LobbyApiMsgT* msg);

    /* 0x00 */ char Unknown00[0x54];
    /* 0x54 */ LobbyApiRefT* LobbyApi;
};

#endif /* ONLINE_LOBBYMAN_H */
