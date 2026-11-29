#ifndef ONLINE_LOBBYMAN_H
#define ONLINE_LOBBYMAN_H

#include "common.h"
#include "dirtysock/lobbyapi.h"

struct BuddyApiMsgT;
struct BuddyApiRefT;

// The buddy list (names from the July 17 prototype). Only the methods used by decompiled code are declared.
class BuddyMan {
public:
    void onBuddySend(BuddyApiMsgT* msg);
    void onconnect(BuddyApiMsgT* msg);
    void onrosterupdate(BuddyApiMsgT* msg);

    // Adapts a member function to a DirtySock buddy callback; userData is the BuddyMan.
    template <void (BuddyMan::*Func)(BuddyApiMsgT*)>
    struct BuddyFunctor {
        static void invoke(BuddyApiRefT* ref, BuddyApiMsgT* msg, void* userData)
        {
            (static_cast<BuddyMan*>(userData)->*Func)(msg);
        }
    };
};

// The online lobby (names from the July 17 prototype). Only the members and methods used by decompiled code
// are declared.
class LobbyMan {
public:
    void onincomingmsg(LobbyApiMsgT* msg);
    void onuserlistupdate(LobbyApiMsgT* msg);

    // Adapts a member function to a DirtySock lobby callback; userData is the LobbyMan.
    template <void (LobbyMan::*Func)(LobbyApiMsgT*)>
    struct LobbyFunctor {
        static void invoke(LobbyApiRefT* ref, LobbyApiMsgT* msg, void* userData)
        {
            (static_cast<LobbyMan*>(userData)->*Func)(msg);
        }
    };

    /* 0x00 */ char Unknown00[0x54];
    /* 0x54 */ LobbyApiRefT* LobbyApi;
};

#endif /* ONLINE_LOBBYMAN_H */
