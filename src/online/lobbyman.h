#ifndef ONLINE_LOBBYMAN_H
#define ONLINE_LOBBYMAN_H

#include "common.h"
#include "dirtysock/lobbyapi.h"

struct BuddyApiMsgT;

// The buddy list (names from the July 17 prototype). Only the methods used by decompiled code are declared.
class BuddyMan {
public:
    void onBuddySend(BuddyApiMsgT* msg);
};

// The online lobby (names from the July 17 prototype). Only the members and methods used by decompiled code
// are declared.
class LobbyMan {
public:
    void onincomingmsg(LobbyApiMsgT* msg);

    /* 0x00 */ char Unknown00[0x54];
    /* 0x54 */ LobbyApiRefT* LobbyApi;
};

#endif /* ONLINE_LOBBYMAN_H */
