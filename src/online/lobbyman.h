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
    void onReceiveMessage(BuddyApiMsgT* msg);
    void onBuddyDelete(BuddyApiMsgT* msg);
    void onBuddyAdd(BuddyApiMsgT* msg);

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
    void onroomlistupdate(LobbyApiMsgT* msg);
    void onranklistupdate(LobbyApiMsgT* msg);
    void onchatmsg(LobbyApiMsgT* msg);
    void onconnectionmsg(LobbyApiMsgT* msg);
    void onplaymsg(LobbyApiMsgT* msg);
    void onlobbyconnect(LobbyApiMsgT* msg);
    void onaccountcreated(LobbyApiMsgT* msg);
    void onaccountedited(LobbyApiMsgT* msg);
    void onlostaccountrequestsent(LobbyApiMsgT* msg);
    void onlostpasswordrequestsent(LobbyApiMsgT* msg);
    void onauthentication(LobbyApiMsgT* msg);
    void onpersonaselected(LobbyApiMsgT* msg);
    void onpersonacreated(LobbyApiMsgT* msg);
    void onpersonadeleted(LobbyApiMsgT* msg);
    void onroomselected(LobbyApiMsgT* msg);
    void onRoomCreated(LobbyApiMsgT* msg);
    void onPingReceived(LobbyApiMsgT* msg);
    void onAbuseReportReceived(LobbyApiMsgT* msg);
    void onNewsRetrieved(LobbyApiMsgT* msg);
    void onRanklistRetrieved(LobbyApiMsgT* msg);
    void onPlayerFound(LobbyApiMsgT* msg);
    void onQuickMatchResponse(LobbyApiMsgT* msg);
    void onchallengeresponse(LobbyApiMsgT* msg);
    void onresultsreportresponse(LobbyApiMsgT* msg);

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
