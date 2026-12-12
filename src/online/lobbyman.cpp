#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "lobbyman.h" // emits the handlers defined inline here (deferred, as in retail)
#endif
#include "online/lobbyman.h"
#include "dirtysock/tags.h"
#include "dirtysock.h"
#include "fe/fereal.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "be/be.h"
#include "be/beintnetwork.h"
#include "be/beintoption.h"
#include "be/beintnewrace.h"
#include "be/berules.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "ai/ridermetrix.h"
#include "main/loadscreens.h"
#include "network/commsystem.h"
#include "network/gamecomm.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uistate.h"
#include "online/usbkeyboard.h"
#include "online/voipman.h"
#include "online/setupman.h"
#include "netconn.h"

// Data of this unit returned by address (unnamed; see docs/unnamed_symbols.md).
extern unsigned int gLobbyServerAddress; // the lobby server's address when it is given directly (unnamed)
extern int gRankListChannelBase; // added to 4 for the CHAN field of a rank list request (unnamed)
extern float gChallengeLockTimer; // unnamed; set to 21 when a "lockChal" goes out
extern float kLobbyTimeoutBroadband; // 60: the connection timeout on broadband (unnamed)
extern float kLobbyTimeoutDefault; // 180: the timeout otherwise (unnamed)
extern float kNetworkLatency; // 1/60: the race latency (unnamed)
extern float kRaceConnectTimeout; // 60: the race connection timeout (unnamed)
extern char D_004A2F18[]; // the language code sent as LANG
extern char D_004A2F20[]; // the country code

#ifdef SKIP_ASM
inline void LobbyMan::postEvent(int type)
{
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", startLobbyRace__FPvii);
#ifdef SKIP_ASM
void openRaceConnection(void* connMan, int address, bool isHost, int controllerId, int cancelFlag); // starts the race connection

// Starts the peer-to-peer race connection for the lobby's game: the opponent's address when hosting, else the host's;
// gives the network interface the character and the two names, submits it and connects.
void startLobbyRace(void* connMan, int controllerId, int cancelFlag)
{
    LobbyMan* lobbyMan = LobbyMan::mLobbyMan;
    int address;
    if (lobbyMan->UnknownB4)
        address = lobbyMan->UnknownAC;
    else
        address = lobbyMan->UnknownA8;
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    network->setMyCharacterID(player->getPlayerCharID(0));
    network->setRaceName(LobbyMan::mLobbyMan->Unknown98.Str);
    network->setMyName(LobbyMan::mLobbyMan->Unknown80.Str);
    network->submit();
    openRaceConnection(connMan, address, lobbyMan->UnknownB4, controllerId, cancelFlag);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
float kLobbyTimeoutBroadband = 60.0f;
float kLobbyTimeoutDefault = 180.0f;
float kRaceConnectTimeout = 60.0f;
#endif

INCLUDE_ASM("online/lobbyman", getLanguageCode__Fv);
#ifdef SKIP_ASM
const char* getLanguageCode()
{
    return D_004A2F18;
}
#endif

INCLUDE_ASM("online/lobbyman", getCountryCode__Fv);
#ifdef SKIP_ASM
const char* getCountryCode()
{
    return D_004A2F20;
}
#endif

INCLUDE_ASM("online/lobbyman", getConnMan__Fv);
#ifdef SKIP_ASM
cConnMan* getConnMan()
{
    return &SSXApp->m_pAptFE->ConnMan;
}
#endif

INCLUDE_ASM("online/lobbyman", getGameConnMan__Fv);
#ifdef SKIP_ASM
cGameConnMan* getGameConnMan()
{
    return &SSXApp->m_pAptFE->GameConnMan;
}
#endif

INCLUDE_ASM("online/lobbyman", LobbyAlloc);
#ifdef SKIP_ASM
void* LobbyAlloc(int size)
{
    return new ("Lobby", 0x20000000, 0) char[size];
}
#endif

INCLUDE_ASM("online/lobbyman", LobbyFree);
#ifdef SKIP_ASM
void LobbyFree(void* ptr)
{
    delete[] (char*)ptr;
}
#endif

INCLUDE_ASM("online/lobbyman", postFEEvent__FPQ26online5Event);
#ifdef SKIP_ASM
void postFEEvent(online::Event* event)
{
    cRealFE* fe = SSXApp->m_pAptFE;
    if (fe != 0) {
        fe->mpUIEngine->getStateStack()->getTopState()->handleEvent(event->Type, event);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", tagFieldSetEscaped__FPciPCcT2);
#ifdef SKIP_ASM
void tagFieldSetEscaped(char* record, int reclen, const char* name, const char* value)
{
    if (value[0] == '\'') {
        char text[0x100];
        text[0] = '`';
        strcpy(text + 1, value);
        TagFieldSetString(record, reclen, name, text);
    } else {
        TagFieldSetString(record, reclen, name, value);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", tagFieldGetEscaped__FPCcPciT0);
#ifdef SKIP_ASM
void tagFieldGetEscaped(const char* field, char* buffer, int length, const char* defval)
{
    char text[length + 1];

    TagFieldGetString(field, text, length + 1, defval);
    if (text[0] == '`') {
        strcpy(buffer, text + 1);
    } else {
        strcpy(buffer, text);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", func_00259390__Fv);
#ifdef SKIP_ASM
void func_00259390() {}
#endif

INCLUDE_ASM("online/lobbyman", compareRoomNames__FPvN30);
#ifdef SKIP_ASM
// Sorts the room list by name.
int compareRoomNames(void* ref, void* arg, void* reca, void* recb)
{
    return strcasecmp(static_cast<tRoom*>(reca)->Name, static_cast<tRoom*>(recb)->Name);
}
#endif

INCLUDE_ASM("online/lobbyman", compareUserNames__FPvN30);
#ifdef SKIP_ASM
// Sorts the player list by name.
int compareUserNames(void* ref, void* arg, void* reca, void* recb)
{
    return strcasecmp(static_cast<tLobbyUser*>(reca)->Name, static_cast<tLobbyUser*>(recb)->Name);
}
#endif

INCLUDE_ASM("online/lobbyman", isUserNotInGame__FPvN20);
#ifdef SKIP_ASM
// A list filter: shows the players whose flag bit 21 is clear.
int isUserNotInGame(void* ref, void* arg, void* rec)
{
    return ((static_cast<tLobbyUser*>(rec)->Flags >> 21) ^ 1) & 1;
}
#endif

INCLUDE_ASM("online/lobbyman", compareRankValues__FPvN30);
#ifdef SKIP_ASM
// Sorts a rank list by its entries' first field, highest first.
int compareRankValues(void* ref, void* arg, void* reca, void* recb)
{
    return static_cast<tListEntry*>(recb)->Unknown00 - static_cast<tListEntry*>(reca)->Unknown00;
}
#endif

INCLUDE_ASM("online/lobbyman", compareRankStats__FPvN30);
#ifdef SKIP_ASM
// Sorts a rank list by the first number of its entries' text, highest first.
int compareRankStats(void* ref, void* arg, void* reca, void* recb)
{
    int a[2];
    int b[2];
    TagFieldGetStructure(static_cast<tListEntry*>(reca)->Stat, a, sizeof(a), "l*");
    TagFieldGetStructure(static_cast<tListEntry*>(recb)->Stat, b, sizeof(b), "l*");
    return b[0] - a[0];
}
#endif

INCLUDE_ASM("online/lobbyman", compareUserPing__FPvN30);
#ifdef SKIP_ASM
// Sorts the player list by connection quality (the first number of each player's quality text), lowest first.
int compareUserPing(void* ref, void* arg, void* reca, void* recb)
{
    int a[2];
    int b[2];

    TagFieldGetStructure(static_cast<tLobbyUser*>(reca)->Unknown28, a, sizeof(a), "l*");
    TagFieldGetStructure(static_cast<tLobbyUser*>(recb)->Unknown28, b, sizeof(b), "l*");
    return a[0] - b[0];
}
#endif

INCLUDE_ASM("online/lobbyman", __8LobbyMan);
#ifdef SKIP_ASM
LobbyMan::LobbyMan()
    : Unknown00(0), Unknown04(0), Unknown08(0), Unknown0C(0), Unknown10(0), Unknown14(0), Unknown18(0),
      Unknown44(0), LobbyApi(0), Unknown58(0), Unknown5C(0), Unknown60(0), Unknown64(0), Unknown6C(0),
      UnknownE8("ps2ssx04.ea.com"), UnknownF4(0), UnknownF8(0), UnknownFC(0), Unknown100(0)
{
    for (int i = 28; i >= 0; i--) {
        Unknown1EC[i] = 0;
    }
    resetAccount();
}
#endif

INCLUDE_ASM("online/lobbyman", _$_8LobbyMan);
#ifdef SKIP_ASM
// 99.92%: see docs/problematic_functions.md (online/lobbyman LobbyMan::~LobbyMan)
LobbyMan::~LobbyMan()
{
    disconnect();
}
#endif

INCLUDE_ASM("online/lobbyman", onincomingmsg__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onincomingmsg(LobbyApiMsgT* msg)
{
    LobbyApiDebug(LobbyApi, msg);
}
#endif

INCLUDE_ASM("online/lobbyman", onconnectionmsg__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onconnectionmsg(LobbyApiMsgT* msg)
{
    if (msg->Kind == 'disc') {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0x115));
        Unknown10 = 1;
        if (getGameConnMan()->Unknown0 != 0)
            closeRaceConnection(getGameConnMan(), 2);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onuserlistupdate__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onuserlistupdate(LobbyApiMsgT* msg)
{
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xE0));
}
#endif

INCLUDE_ASM("online/lobbyman", onranklistupdate__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onranklistupdate(LobbyApiMsgT* msg)
{
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xE1));
}
#endif

INCLUDE_ASM("online/lobbyman", onchatmsg__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// A chat message from the lobby (N is the sender, T the text). 'chat' and 'cast' lines go to addChatEvent (a
// blocked sender's chat is dropped; a broadcast gets a "*broadcast* " prefix). A 'priv' line with the right
// flags is a command between two players: "challenge" with the challenge's settings, "lockChal", "decline",
// "abortChal", "ignore" or "badversion".
void LobbyMan::onchatmsg(LobbyApiMsgT* msg)
{
    char name[256];
    char text[256];
    TagFieldGetString(TagFieldFind(msg->Data, "N"), name, 256, "");
    tagFieldGetEscaped(TagFieldFind(msg->Data, "T"), text, 256, "");
    switch (msg->Kind) {
    case 'priv':
        if (msg->Error & 0x200000) {
            break;
        }
        if (msg->Error & 0x40000000) {
            char command[256];
            char signature[64];
            int value0;
            int value1;
            int value2;
            int value3;
            int value4;
            int value5;
            int value6;
            int value7;
            int value8;
            int value9;
            int value10;
            int value11;
            sscanf(text, "%s %d %d %d %d %d %d %d %d %s %d %d %d %d", command, &value0, &value1, &value2, &value3,
                   &value4, &value5, &value6, &value7, signature, &value8, &value9, &value10, &value11);
            if (strcmp(command, "challenge") == 0) {
                if (strcmp(signature, cCommSystem::mCommSystem->getSignature()) != 0) {
                    sendPrivateMessage(name, "badversion");
                } else if (BuddyMan::func_unknownInstance()->isBlocked(name)) {
                    sendPrivateMessage(name, "ignore");
                } else if (Unknown00 == 0x16 && strcmp(Unknown98, name) == 0) {
                    cancelChallenge(1, 1);
                } else {
                    BuddyMan::func_unknownInstance()->addChallenger(name, value0, value1, value2, value3 != 0,
                                                                    value4 != 0, value5 != 0, value6, value7 != 0,
                                                                    text, value8, value9, value10, value11);
                }
            } else if (strcmp(command, "lockChal") == 0) {
                if (Unknown00 == 0x16 && strcmp(Unknown98, name) == 0) {
                    hostChallenge(name);
                } else if (Unknown00 == 0x17) {
                    joinChallenge(name);
                } else {
                    sendPrivateMessage(name, "abortChal");
                }
            } else if (strcmp(command, "decline") == 0) {
                if (Unknown00 == 0x16) {
                    Unknown00 = 1;
                }
                mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xED));
            } else if (strcmp(command, "abortChal") == 0) {
                if (BuddyMan::func_unknownInstance()->hasChallenged(name)) {
                    BuddyMan::func_unknownInstance()->removeChallenger(name);
                }
                bool same = strcasecmp(Unknown98, name) == 0;
                bool post = false;
                if (Unknown00 == 0x18) {
                    if (same) {
                        clearChallenge();
                        post = true;
                    }
                } else if (Unknown00 == 0x16 || Unknown00 == 0x17) {
                    if (same) {
                        Unknown00 = 1;
                        post = true;
                    }
                } else {
                    post = true;
                }
                if (post) {
                    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xEE));
                }
            } else if (strcmp(command, "ignore") == 0) {
                if (Unknown00 == 0x16) {
                    Unknown00 = 1;
                }
                mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xF0));
            } else if (strcmp(command, "badversion") == 0) {
                if (Unknown00 == 0x16) {
                    Unknown00 = 1;
                }
                mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xF2));
            }
        }
        break;
    case 'chat':
        if (!BuddyMan::func_unknownInstance()->isBlocked(name)) {
            addChatEvent(name, text);
        }
        break;
    case 'cast':
    {
        cBXString line = cBXString("*broadcast* ") + text;
        addChatEvent(name, line);
        break;
    }
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onplaymsg__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// The lobby's play message, which starts a challenge race: keeps the race's name, players, addresses, time and
// seed, sets up the new race from P1 (the location) and P2 (the event) and posts event 0xEF. Outside states
// 0x18 and 0x14 it only moves to state 0x19 and calls closeRaceConnection.
void LobbyMan::onplaymsg(LobbyApiMsgT* msg)
{
    char name[256];
    char self[256];
    char host[256];
    char oppo[256];
    char auth[256];
    char location[256];
    TagFieldGetString(TagFieldFind(msg->Data, "NAME"), name, 256, "");
    TagFieldGetString(TagFieldFind(msg->Data, "SELF"), self, 256, "");
    TagFieldGetString(TagFieldFind(msg->Data, "HOST"), host, 256, "");
    TagFieldGetString(TagFieldFind(msg->Data, "OPPO"), oppo, 256, "");
    TagFieldGetString(TagFieldFind(msg->Data, "AUTH"), auth, 256, "");
    UnknownA0 = TagFieldGetEpoch(TagFieldFind(msg->Data, "WHEN"), 0);
    int p1 = TagFieldGetNumber(TagFieldFind(msg->Data, "P1"), -1);
    int p2 = TagFieldGetNumber(TagFieldFind(msg->Data, "P2"), -1);
    TagFieldGetString(TagFieldFind(msg->Data, "P1"), location, 256, "");
    UnknownA8 = lookupPlayerAddress(host, TagFieldGetAddress(TagFieldFind(msg->Data, "FROM"), 0));
    UnknownAC = lookupPlayerAddress(oppo, TagFieldGetAddress(TagFieldFind(msg->Data, "ADDR"), 0));
    Unknown88.Unknown00 = name;
    Unknown88.Unknown08 = host;
    Unknown88.Unknown0C = oppo;
    Unknown9C = auth;
    UnknownB4 = strcmp(self, host) == 0;
    Unknown98 = UnknownB4 ? oppo : host;
    UnknownB0 = TagFieldGetNumber(TagFieldFind(msg->Data, "SEED"), 0);
    if (Unknown00 != 0x18 && Unknown00 != 0x14) {
        Unknown00 = 0x19;
        closeRaceConnection(getGameConnMan(), 0);
        return;
    }
    Unknown00 = 0x19;
    if (strlen(location) != 0) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        int mode = 0;
        switch (p2) {
        case 0:
            if (static_cast<unsigned int>(p1 - 14) < 3) {
                mode = 5;
                p2 = 4;
            } else {
                mode = 0;
            }
            break;
        case 1:
            if (static_cast<unsigned int>(p1 - 14) < 3) {
                mode = 6;
                p2 = 5;
            } else {
                mode = 1;
            }
            break;
        case 2:
            mode = 3;
            break;
        case 3:
            mode = 2;
            break;
        }
        race->setGameMode(static_cast<eBEGameMode>(mode));
        race->setGameEvent(static_cast<eBEGameEvent>(p2));
        race->setLocationID(p1);
        if (static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network))->getIsRankedGame()) {
            cBERules::mRules.MyRules.UnknownBit6 = 1;
            cBERules::mRules.MyRules.UnknownBit7 = 1;
            cBERules::mRules.MyRules.UnknownBit8 = 1;
            race->setNumberAI(0);
            race->submit();
        }
    }
    int type = 0xEF;
    startLobbyRace(getGameConnMan(), UnknownA4, 0);
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", createGameUtil__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::createGameUtil()
{
    if (Unknown0C && UnknownF4 == 0) {
        if (LobbyApiInfoPtr(LobbyApi, 'pers') && *LobbyApiInfoPtr(LobbyApi, 'pers')) {
            UnknownF4 = NetGameUtilCreate();
            if (UnknownF4) {
                NetGameUtilAdvert(UnknownF4, "SSX-PS2-2004", LobbyApiInfoPtr(LobbyApi, 'pers'));
            }
        }
    }
}
#endif

INCLUDE_ASM("online/lobbyman", destroyGameUtil__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::destroyGameUtil()
{
    if (UnknownF4) {
        NetGameUtilDestroy(UnknownF4);
        UnknownF4 = 0;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", lookupPlayerAddress__8LobbyManPCcUi);
#ifdef SKIP_ASM
unsigned int LobbyMan::lookupPlayerAddress(const char* player, unsigned int address)
{
    if (UnknownF4) {
        unsigned int found = NetGameUtilLocate(UnknownF4, "SSX-PS2-2004", player);
        if (found) {
            address = found;
        }
    }
    return address;
}
#endif

INCLUDE_ASM("online/lobbyman", allocLists__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::allocLists()
{
    Unknown5C = LobbyApiListAlloc(LobbyApi, 0, LobbyFunctor<&LobbyMan::onroomlistupdate>::invoke, this);
    DispListSort(Unknown5C, 0, 0, compareRoomNames);
    Unknown60 = LobbyApiListAlloc(LobbyApi, 1, LobbyFunctor<&LobbyMan::onuserlistupdate>::invoke, this);
    DispListSort(Unknown60, 0, 0, compareUserNames);
    Unknown64 = LobbyApiListAlloc(LobbyApi, 2, LobbyFunctor<&LobbyMan::onranklistupdate>::invoke, this);
    for (int i = 0; i < 29; i++) {
        Unknown104[i] = 0xFFFFFFFF;
        Unknown178[i] = 0xFFFFFFFF;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", freeRankLists__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::freeRankLists()
{
    for (int i = 0; i < 29; i++) {
        if (Unknown1EC[i]) {
            LobbyApiListFree(LobbyApi, 4, Unknown1EC[i]);
            Unknown1EC[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("online/lobbyman", freeLists__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::freeLists()
{
    if (Unknown5C) {
        LobbyApiListFree(LobbyApi, 0, Unknown5C);
        Unknown5C = 0;
    }
    if (Unknown60) {
        LobbyApiListFree(LobbyApi, 1, Unknown60);
        Unknown60 = 0;
    }
    if (Unknown64) {
        LobbyApiListFree(LobbyApi, 2, Unknown64);
        Unknown64 = 0;
    }
    freeRankLists();
    if (Unknown58) {
        Unknown58->Free(Unknown58);
        Unknown58 = 0;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", createLobbyApi__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::createLobbyApi()
{
    char version[0x40];
    char config[0x100];
    config[0] = 0;
    TagFieldSetString(config, sizeof(config), "PROD", "SSX-PS2-2004");
    sprintf(version, "%s/%s-%s", "PS2", "Beta 1.04", "Sep 17 2003");
    TagFieldSetString(config, sizeof(config), "VERS", version);
    TagFieldSetString(config, sizeof(config), "LANG", getLanguageCode());
    TagFieldSetString(config, sizeof(config), "SLUS", "SLUS_20772");
    LobbyApi = LobbyApiCreate(config, 0, func_00259390);
    LobbyApiSetCallback(LobbyApi, 0, LobbyFunctor<&LobbyMan::onincomingmsg>::invoke, this);
    LobbyApiSetCallback(LobbyApi, 1, LobbyFunctor<&LobbyMan::onchatmsg>::invoke, this);
    LobbyApiSetCallback(LobbyApi, 3, LobbyFunctor<&LobbyMan::onconnectionmsg>::invoke, this);
    LobbyApiSetCallback(LobbyApi, 4, LobbyFunctor<&LobbyMan::onplaymsg>::invoke, this);
    allocLists();
}
#endif

INCLUDE_ASM("online/lobbyman", destroyLobbyApi__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::destroyLobbyApi()
{
    freeLists();
    if (LobbyApi) {
        LobbyApiDisconnect(LobbyApi);
        LobbyApiDestroy(LobbyApi);
        LobbyApi = 0;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", sendChat__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::sendChat(const char* message)
{
    char request[0x200];
    if (Unknown00) {
        request[0] = 0;
        tagFieldSetEscaped(request, sizeof(request), "TEXT", message);
        LobbyApiRequestCB(LobbyApi, 'mesg', request, 0, 0);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", addChatEvent__8LobbyManPCcT1);
#ifdef SKIP_ASM
void LobbyMan::addChatEvent(const char* player, const char* text)
{
    mEvents.push_back(new ("ChatEvent", 0x20000000, 0) online::ChatEvent(player, text));
}
#endif

INCLUDE_ASM("online/lobbyman", update__8LobbyMan);
#ifdef SKIP_ASM
// The per-frame update. With the lobby API up: runs it, takes its status and advertises the persona, then handles a
// disconnect (event 0x115) or works the state: 2 waits for the server name lookup and connects (error dnsf when it
// fails), 3 waits for the connection (down when the server says so, time on timeout), 0x1A waits for the buddy
// server (its error, or state 1 and event 0xDA), 0x17 and 0x18 count the challenge down (event 0x112, then drop the
// challenge or back out of it), 0x14 times the quick match out (event 0xE6); any other busy state but 0x16 and 0x19
// times out with time. Outside a game (0x19) it shuts the race connection or channel 0, re-sorts the room lists when
// in a room and counts the two timers down. Always runs the buddy manager and hands every queued event to
// dispatchLobbyEvent, deleting it after.
void LobbyMan::update()
{
    if (LobbyApi) {
        LobbyApiUpdate(LobbyApi);
        unsigned int status = LobbyApiNextEvent(LobbyApi);
        createGameUtil();
        if (Unknown10) {
            Unknown10 = 0;
            disconnect();
            mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0x115));
        } else {
            int state = Unknown00;
            if (state == 2) {
                int done = Unknown58->Done(Unknown58);
                if (done > 0) {
                    unsigned int address = Unknown58->addr;
                    Unknown04 = address;
                    gLobbyServerAddress = address;
                    Unknown00 = 3;
                    mRequestTimeout = 30.0f;
                    LobbyApiConnect(LobbyApi, address, 11000, LobbyFunctor<&LobbyMan::onlobbyconnect>::invoke, this);
                } else if (done < 0) {
                    disconnect();
                    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent('dnsf'));
                }
                if (done != 0) {
                    func_unknownFreeLookup();
                }
            } else if (state == 3) {
                if (status == 0x400) {
                    const char* text = LobbyApiInfoPtr(LobbyApi, 'down');
                    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::tDownEvent(text));
                    disconnect();
                } else {
                    int expired = mRequestTimeout < 0.0f;
                    if (expired) {
                        disconnect();
                        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent('time'));
                        func_unknownFreeLookup();
                    }
                }
            } else if (state == 0x1A) {
                if (BuddyMan::mBuddyMan->UnknownD0) {
                    BuddyMan::mBuddyMan->disconnect();
                    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::BuddyErrorEvent(BuddyMan::mBuddyMan->UnknownD0));
                } else if (BuddyMan::mBuddyMan->isConnected()) {
                    Unknown00 = 1;
                    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xDA));
                }
            } else if (state == 0x16) {
            } else if (state == 0x17) {
                float timeout = mRequestTimeout;
                if (timeout < gChallengeLockTimer - 1.0f) {
                    gChallengeLockTimer = timeout;
                }
                int expired = timeout < 0.0f;
                if (expired) {
                    if (BuddyMan::func_unknownInstance()->hasChallenged(Unknown98.Str)) {
                        BuddyMan::func_unknownInstance()->removeChallenger(Unknown98.Str);
                    }
                    postEvent(0x112);
                    Unknown00 = 1;
                }
            } else if (state == 0x18) {
                float timeout = mRequestTimeout;
                if (timeout < gChallengeLockTimer - 1.0f) {
                    gChallengeLockTimer = timeout;
                }
                int expired = timeout < 0.0f;
                if (expired) {
                    postEvent(0x112);
                    cancelChallenge(0, 1);
                }
            } else if (state == 0x14) {
                int expired = mRequestTimeout < 0.0f;
                if (expired) {
                    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xE6));
                    leaveRoom();
                }
            } else if (state != 0x19) {
                int notIdle = state != 1;
                int busy = notIdle || Unknown44 != 0;
                if (busy) {
                    int expired = mRequestTimeout < 0.0f;
                    if (expired) {
                        disconnect();
                        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent('time'));
                        Unknown44 = 0;
                        func_unknownFreeLookup();
                    }
                }
            }
        }
        int inGame = Unknown00 == 0x19;
        if (!inGame) {
            if (getGameConnMan()->Unknown0) {
                closeRaceConnection(getGameConnMan(), 0);
            } else if (cCommSystem::mCommSystem->isChannelOpen(0)) {
                cCommSystem::mCommSystem->closeChannel(0);
            }
        }
        if (Unknown0C) {
            DispListOrder(Unknown5C);
            DispListOrder(Unknown60);
        }
        mRequestTimeout -= SSXApp->TimerPeriod;
        UnknownE4 -= SSXApp->TimerPeriod;
    }
    BuddyMan::mBuddyMan->update();
    while (!mEvents.empty()) {
        const online::Event* event = mEvents.front();
        mEvents.pop_front();
        dispatchLobbyEvent(this, const_cast<online::Event*>(event));
        delete event;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", sendRequest__8LobbyManiiPCcPFP12LobbyApiRefTP12LobbyApiMsgTPv_vf);
#ifdef SKIP_ASM
void LobbyMan::sendRequest(int state, int tag, const char* request, LobbyApiCallbackT callback, float timeout)
{
    Unknown00 = state;
    mRequestTimeout = timeout;
    mRequestId = LobbyApiRequestCB(LobbyApi, tag, request, callback, this);
}
#endif

INCLUDE_ASM("online/lobbyman", construct__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::construct()
{
    LobbyMan::mLobbyMan = new ("LobbyMan", 0x20000000, 0) LobbyMan;
}
#endif

INCLUDE_ASM("online/lobbyman", destroy__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::destroy()
{
    if (mLobbyMan != 0) {
        mLobbyMan->disconnect();
        delete mLobbyMan;
        mLobbyMan = 0;
    }
    if (cGameComm::mGameComm != 0) {
        cGameComm::destroy();
    }
}
#endif

INCLUDE_ASM("online/lobbyman", connect__8LobbyMani);
#ifdef SKIP_ASM
void LobbyMan::connect(int address)
{
    if (LobbyApi == 0) {
        createLobbyApi();
    }
    Unknown14 = address;
    if (address) {
        Unknown00 = 3;
        mRequestTimeout = 30.0f;
        Unknown04 = gLobbyServerAddress;
        LobbyApiConnect(LobbyApi, gLobbyServerAddress, 11000, LobbyFunctor<&LobbyMan::onlobbyconnect>::invoke, this);
    } else {
        Unknown00 = 2;
        Unknown58 = ProtoNameAsync(UnknownE8, 0);
    }
    int type = 0xC8;
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", disconnect__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::disconnect()
{
    destroyGameUtil();
    if (LobbyApi != 0) {
        destroyLobbyApi();
    }
    Unknown08 = 0;
    Unknown0C = 0;
    Unknown00 = 0;
}
#endif

INCLUDE_ASM("online/lobbyman", onlobbyconnect__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// The lobby connection's reply: selects what the lobby sends and posts event 0xC9, or posts the error and
// marks the lobby disconnected.
void LobbyMan::onlobbyconnect(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    if (msg->Error == 0) {
        LobbyApiRequestCB(LobbyApi, 'sele', "ROOMS=1 USERS=1 RANKS=0 MESGS=1 GAMES=1", 0, 0);
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xC9));
    } else {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
        Unknown10 = 1;
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
unsigned int gLobbyServerAddress = 0xFFFFFFFF;
LobbyMan* LobbyMan::mLobbyMan = 0;
#endif

INCLUDE_ASM("online/lobbyman", createAccount__8LobbyManP11tNetAccount);
#ifdef SKIP_ASM
// Sends the create-account request ('acct') from the record the create screens filled in, then posts event
// 0xCA.
void LobbyMan::createAccount(tNetAccount* account)
{
    char request[0x200];
    char spam[0x10];
    char gender[0x10];
    char born[0x10];
    sprintf(spam, "%c%c", account->Unknown38 ? 'Y' : 'N', account->Unknown3C ? 'Y' : 'N');
    sprintf(gender, "%c", account->Unknown34 ? 'F' : 'M');
    sprintf(born, "%4d%02d%02d", account->Unknown30, account->Unknown28, account->Unknown2C);
    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "NAME", account->Unknown00);
    TagFieldSetString(request, sizeof(request), "PASS", account->Unknown04);
    TagFieldSetString(request, sizeof(request), "SPAM", spam);
    TagFieldSetString(request, sizeof(request), "MAIL", account->Unknown0C);
    if (account->Unknown10.length() != 0) {
        TagFieldSetString(request, sizeof(request), "PMAIL", account->Unknown10);
    }
    int type = 0xCA;
    TagFieldSetString(request, sizeof(request), "GEND", gender);
    TagFieldSetString(request, sizeof(request), "BORN", born);
    TagFieldSetNumber(request, sizeof(request), "DEFPER", 0);
    TagFieldSetNumber(request, sizeof(request), "ALTS", 4);
    TagFieldSetNumber(request, sizeof(request), "MINAGE", 13);
    TagFieldSetString(request, sizeof(request), "LANG", getLanguageCode());
    sendRequest(4, 'acct', request, LobbyFunctor<&LobbyMan::onaccountcreated>::invoke, 20.0f);
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", readNameOptions__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// Takes the account names the lobby offers in place of a taken one (its OPTS field, comma separated, at most 4).
void LobbyMan::readNameOptions(LobbyApiMsgT* msg)
{
    char options[0x100];
    char* cursor;
    char* start;

    TagFieldGetString(TagFieldFind(msg->Data, "OPTS"), options, sizeof(options), "");
    cursor = options;
    Unknown260.Unknown24 = 0;
    if (options[0] != 0) {
        do {
            start = cursor;
            if (*cursor != 0) {
                while ((*cursor != 0) && (*cursor != ',')) {
                    cursor++;
                }
                if (*cursor != 0) {
                    *cursor++ = 0;
                }
            }
            Unknown260.Unknown14[Unknown260.Unknown24++] = start;
        } while ((*cursor != 0) && (Unknown260.Unknown24 < 4));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onaccountcreated__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// The reply to an account creation: posts the success event, the "too young" event with the reply's AGE
// field, or the error (a duplicate name first goes to readNameOptions).
void LobbyMan::onaccountcreated(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    int error = msg->Error;
    if (error == 0) {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xCB));
    } else if (error == 'tooy') {
        int age = TagFieldGetNumber(TagFieldFind(msg->Data, "AGE"), 0);
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::AcctTooYoungEvent(age));
    } else {
        if (error == 'dupl') {
            readNameOptions(msg);
        }
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", editAccount__8LobbyManP11tNetAccount);
#ifdef SKIP_ASM
// Sends the edit-account request ('edit') with what the record marks as changed (the password, the two
// mail choices, the e-mail address), then posts event 0xCD.
void LobbyMan::editAccount(tNetAccount* account)
{
    char request[0x200];
    char spam[0x10];
    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "NAME", Unknown48);
    if (account->Unknown44) {
        TagFieldSetString(request, sizeof(request), "PASS", Unknown4C);
        TagFieldSetString(request, sizeof(request), "CHNG", account->Unknown04);
    }
    if (account->Unknown48) {
        sprintf(spam, "%c%c", account->Unknown38 ? 'Y' : 'N', account->Unknown3C ? 'Y' : 'N');
        TagFieldSetString(request, sizeof(request), "SPAM", spam);
    }
    if (account->Unknown4C) {
        TagFieldSetString(request, sizeof(request), "MAIL", account->Unknown0C);
    }
    sendRequest(5, 'edit', request, LobbyFunctor<&LobbyMan::onaccountedited>::invoke, 20.0f);
    int type = 0xCD;
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", onaccountedited__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onaccountedited(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    if (msg->Error == 0)
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xCE));
    else
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
}
#endif

INCLUDE_ASM("online/lobbyman", requestLostAccount__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::requestLostAccount(const char* name)
{
    char request[0x200];
    request[0] = 0;
    int type = 0xD1;
    TagFieldSetString(request, sizeof(request), "MAIL", name);
    sendRequest(6, 'lost', request, LobbyFunctor<&LobbyMan::onlostaccountrequestsent>::invoke, 20.0f);
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", onlostaccountrequestsent__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onlostaccountrequestsent(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    if (msg->Error == 0)
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xCF));
    else
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
}
#endif

INCLUDE_ASM("online/lobbyman", requestLostPassword__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::requestLostPassword(const char* name)
{
    char request[0x200];
    request[0] = 0;
    int type = 0xD0;
    TagFieldSetString(request, sizeof(request), "NAME", name);
    sendRequest(7, 'lost', request, LobbyFunctor<&LobbyMan::onlostpasswordrequestsent>::invoke, 20.0f);
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", onlostpasswordrequestsent__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onlostpasswordrequestsent(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    if (msg->Error == 0)
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xD2));
    else
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
}
#endif

INCLUDE_ASM("online/lobbyman", authenticate__8LobbyMan);
#ifdef SKIP_ASM
// Sends the login request ('auth'): the account name and password, the machine's MAC address, the product ID
// and the hardware flags (the network interface's kind, a USB keyboard, a headset), then posts event 0xD3.
void LobbyMan::authenticate()
{
    char request[0x200];
    int hwFlag = 0;
    int hwMask = 0;
    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "NAME", Unknown48);
    TagFieldSetString(request, sizeof(request), "PASS", Unknown4C);
    TagFieldSetNumber(request, sizeof(request), "TOS", 1);
    TagFieldSetString(request, sizeof(request), "MID", NetConnMAC());
    TagFieldSetString(request, sizeof(request), "PID", "SSX-PS2-2004");
    int interfaceType = cCommSystem::mCommSystem->mInterfaceType;
    if (interfaceType != 1) {
        hwMask = 0x10024;
        hwFlag = interfaceType & 4;
        if (interfaceType & 0x10) {
            hwFlag |= 0x10000;
        }
        if (interfaceType & 8) {
            hwFlag |= 0x20;
        }
    }
    hwMask |= 0x800;
    int i = 0;
    cVoipMan* voip = VoipMan;
    for (; i < 8; i++) {
        if (gpUsbKeyboard->mKeyboards[i].Flags & 1) {
            hwFlag |= 0x800;
            break;
        }
    }
    hwMask |= 0x100;
    if (voipGetStatus(voip) & 0x10) {
        hwFlag |= 0x100;
    }
    TagFieldSetNumber(request, sizeof(request), "HWFLAG", hwFlag);
    TagFieldSetNumber(request, sizeof(request), "HWMASK", hwMask);
    int type = 0xD3;
    sendRequest(8, 'auth', request, LobbyFunctor<&LobbyMan::onauthentication>::invoke, 20.0f);
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", cancelAuthentication__8LobbyMan);
#ifdef SKIP_ASM
// Unnamed and uncalled: cancels the pending request while in state 8.
void LobbyMan::cancelAuthentication()
{
    if (Unknown00 == 8) {
        LobbyApiCancelCB(LobbyApi, mRequestId);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onauthentication__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// The login reply. On success: reads the account's persona names (PERSONAS, comma separated, at most four), its
// e-mail and its two SPAM flags, copies the login texts into the edited account, decodes the CPAT field if there
// is one and posts event 0xD4. A locked account posts an AcctLockedEvent with the reply's DATE and INTRO; any
// other error is posted as it is.
// Inline: its only use is the LobbyFunctor address in authenticate, so retail emits it as a deferred
// inline (as onroomlistupdate), which gives its register allocation.
inline void LobbyMan::onauthentication(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    int error = msg->Error;
    if (error == 0) {
        char personas[256];
        char mail[256];
        char spam[3];
        TagFieldGetString(TagFieldFind(msg->Data, "PERSONAS"), personas, 256, "");
        char* p = personas;
        Unknown6C = 0;
        while (*p != 0 && Unknown6C < 4) {
            char* name = p;
            while (*p != 0 && *p != ',') {
                p++;
            }
            if (*p != 0) {
                *p = 0;
                p++;
            }
            Unknown70[Unknown6C++] = name;
        }
        TagFieldGetString(TagFieldFind(msg->Data, "MAIL"), mail, 256, "");
        Unknown2B0.Unknown0C = mail;
        TagFieldGetString(TagFieldFind(msg->Data, "SPAM"), spam, 3, "");
        Unknown2B0.Unknown38 = spam[0] == 'Y';
        Unknown2B0.Unknown3C = spam[1] == 'Y';
        Unknown2B0.Unknown00 = Unknown48;
        Unknown2B0.Unknown04 = Unknown4C;
        Unknown2B0.Unknown08 = Unknown4C;
        const char* field = TagFieldFind(msg->Data, "CPAT");
        if (field != 0) {
            char text[256];
            TagFieldGetString(field, text, 256, "");
            int length = strlen(text);
            CheatCalcResponse(text, length, Unknown1C, 0x21);
            Unknown18 = 1;
        } else {
            Unknown18 = 0;
        }
        Unknown08 = 1;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xD4));
    } else if (error == 'lock') {
        char date[256];
        char intro[256];
        TagFieldGetString(TagFieldFind(msg->Data, "DATE"), date, 256, "");
        TagFieldGetString(TagFieldFind(msg->Data, "INTRO"), intro, 256, "");
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::AcctLockedEvent(date, intro));
    } else {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", selectPersona__8LobbyMani);
#ifdef SKIP_ASM
void LobbyMan::selectPersona(int persona)
{
    selectPersona(Unknown70[persona]);
}
#endif

INCLUDE_ASM("online/lobbyman", selectPersona__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::selectPersona(const char* persona)
{
    char request[0x200];
    Unknown80 = persona;
    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "PERS", persona);
    TagFieldSetString(request, sizeof(request), "MID", NetConnMAC());
    TagFieldSetString(request, sizeof(request), "PID", "SSX-PS2-2004");
    if (Unknown18) {
        TagFieldSetString(request, sizeof(request), "CDEV", Unknown1C);
    }
    sendRequest(9, 'pers', request, LobbyFunctor<&LobbyMan::onpersonaselected>::invoke, 20.0f);
    int type = 0xD9;
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", onpersonaselected__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onpersonaselected(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    if (msg->Error == 0) {
        requestPersonaRecord();
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xDA));
    } else {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", requestPersonaRecord__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::requestPersonaRecord()
{
    char request[0x200];

    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "PERS", Unknown80);
    sendRequest(0x1B, 'onln', request, LobbyFunctor<&LobbyMan::onpersonacreated>::invoke, 20.0f);
}
#endif

INCLUDE_ASM("online/lobbyman", onpersonacreated__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// A reply carrying this player's record (STAT and R fields): keeps it and calls requestNews, or posts the error.
void LobbyMan::onpersonacreated(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    if (msg->Error == 0) {
        char stat[256];
        int values[16];
        TagFieldGetString(TagFieldFind(msg->Data, "STAT"), stat, 256, "");
        TagFieldGetStructure(stat, values, sizeof(values), "l*");
        UnknownB8.Wins = values[2];
        UnknownB8.NumGames = values[2] + values[3] + values[4];
        UnknownB8.Disconnects = values[6];
        UnknownB8.Rank = TagFieldGetNumber(TagFieldFind(msg->Data, "R"), 0);
        UnknownB8.Unknown10 = -1;
        requestNews(0);
    } else {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", createPersona__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::createPersona(const char* persona)
{
    if (Unknown00) {
        char request[0x200];
        request[0] = 0;
        int type = 0xD5;
        TagFieldSetString(request, sizeof(request), "PERS", persona);
        sendRequest(10, 'cper', request, LobbyFunctor<&LobbyMan::onpersonadeleted>::invoke, 20.0f);
        Unknown70[Unknown6C] = persona;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onpersonadeleted__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// A persona reply: on success counts one more persona and posts event 0xD6; else posts the error (a duplicate
// name first goes to readNameOptions).
void LobbyMan::onpersonadeleted(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    int error = msg->Error;
    if (error == 0) {
        Unknown6C++;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xD6));
    } else {
        if (error == 'dupl') {
            readNameOptions(msg);
        }
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", deletePersona__8LobbyMani);
#ifdef SKIP_ASM
void LobbyMan::deletePersona(int index)
{
    if (Unknown00) {
        char request[0x200];
        request[0] = 0;
        int type = 0xD7;
        TagFieldSetString(request, sizeof(request), "PERS", static_cast<const char*>(Unknown70[index]));
        sendRequest(11, 'dper', request, LobbyFunctor<&LobbyMan::onroomselected>::invoke, 20.0f);
        Unknown50 = index;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onroomselected__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// A persona reply: on success drops persona Unknown50 from the list and posts event 0xD8; else posts the error.
void LobbyMan::onroomselected(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    if (msg->Error == 0) {
        Unknown6C--;
        for (int i = Unknown50; i < Unknown6C; i++) {
            Unknown70[i] = Unknown70[i + 1];
        }
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xD8));
    } else {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onroomlistupdate__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// Inline: retail emits it as a deferred inline (its only use is the LobbyFunctor address in the constructor), and
// GCC's saved-inline copy schedules and allocates differently from onuserlistupdate's identical body.
inline void LobbyMan::onroomlistupdate(LobbyApiMsgT* msg)
{
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xDF));
}
#endif

INCLUDE_ASM("online/lobbyman", peekRoom__8LobbyMani);
#ifdef SKIP_ASM
void LobbyMan::peekRoom(int room)
{
    char request[0x100];
    if (Unknown00) {
        request[0] = 0;
        TagFieldSetString(request, sizeof(request), "NAME", room != -1 ? getRoomName(room) : "");
        LobbyApiRequestCB(LobbyApi, 'peek', request, 0, 0);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", joinRoom__8LobbyManiPCc);
#ifdef SKIP_ASM
void LobbyMan::joinRoom(int room, const char* password)
{
    joinRoom(room != -1 ? getRoomName(room) : "", password);
}
#endif

INCLUDE_ASM("online/lobbyman", joinRoom__8LobbyManPCcT1);
#ifdef SKIP_ASM
void LobbyMan::joinRoom(const char* room, const char* password)
{
    char request[0x100];

    if (Unknown00) {
        request[0] = 0;
        TagFieldSetString(request, sizeof(request), "NAME", room);
        if (password != 0) {
            TagFieldSetString(request, sizeof(request), "PASS", password);
        }
        sendRequest(0xC, 'move', request, LobbyFunctor<&LobbyMan::onRoomCreated>::invoke, 20.0f);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onRoomCreated__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// A reply naming a room: keeps its NAME in Unknown84 and posts event 0xDC; on an error clears Unknown84 and
// posts the error.
void LobbyMan::onRoomCreated(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    if (msg->Error == 0) {
        char name[256];
        TagFieldGetString(TagFieldFind(msg->Data, "NAME"), name, 256, "");
        Unknown84 = name;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xDC));
    } else {
        Unknown84.release();
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", getCurrentRoomName__8LobbyMan);
#ifdef SKIP_ASM
const char* LobbyMan::getCurrentRoomName()
{
    if (LobbyApi == 0) {
        return 0;
    }
    const char* name = Unknown84;
    if (name && *name) {
        return name;
    }
    return 0;
}
#endif

INCLUDE_ASM("online/lobbyman", createRoom__8LobbyManPCcN21);
#ifdef SKIP_ASM
void LobbyMan::createRoom(const char* unknown, const char* name, const char* password)
{
    char request[0x100];
    char room[0x100];

    if (Unknown00) {
        sprintf(room, "%s.%s", unknown, name);
        request[0] = 0;
        TagFieldSetString(request, sizeof(request), "NAME", room);
        if (password != 0) {
            TagFieldSetString(request, sizeof(request), "PASS", password);
        }
        sendRequest(0x11, 'room', request, LobbyFunctor<&LobbyMan::onPingReceived>::invoke, 20.0f);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onPingReceived__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// A reply naming a room: keeps its NAME in Unknown84 and posts event 0xE4, or posts the error.
void LobbyMan::onPingReceived(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    int error = msg->Error;
    if (error == 0) {
        int type = 0xE4;
        char name[256];
        TagFieldGetString(TagFieldFind(msg->Data, "NAME"), name, 256, "");
        Unknown84 = name;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    } else {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", pingPlayer__8LobbyManPCci);
#ifdef SKIP_ASM
void LobbyMan::pingPlayer(const char* player, int address)
{
    if (Unknown00) {
        LobbyApiPing(LobbyApi, player, lookupPlayerAddress(player, address), 5000,
                     LobbyFunctor<&LobbyMan::onAbuseReportReceived>::invoke, this);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", pingPlayer__8LobbyMani);
#ifdef SKIP_ASM
// Unnamed and uncalled: pings the shown player at index.
void LobbyMan::pingPlayer(int index)
{
    if (Unknown00) {
        tLobbyUser* user = static_cast<tLobbyUser*>(DispListIndex(Unknown60, index));
        if (user != 0) {
            LobbyApiPing(LobbyApi, user->Name, lookupPlayerAddress(user->Name, user->Unknown30), 5000,
                         LobbyFunctor<&LobbyMan::onAbuseReportReceived>::invoke, this);
        }
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onAbuseReportReceived__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// A ping reply: posts a PingEvent with the reply's NAME and PING (0x7F90 when the reply is an error).
void LobbyMan::onAbuseReportReceived(LobbyApiMsgT* msg)
{
    char name[32];
    TagFieldGetString(TagFieldFind(msg->Data, "NAME"), name, 32, "");
    int ping;
    if (msg->Error == 0) {
        ping = TagFieldGetNumber(TagFieldFind(msg->Data, "PING"), 0);
    } else {
        ping = 0x7F90;
    }
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::PingEvent(name, ping));
}
#endif

INCLUDE_ASM("online/lobbyman", reportAbuse__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::reportAbuse(const char* player)
{
    char request[0x100];

    if (Unknown00) {
        request[0] = 0;
        TagFieldSetString(request, sizeof(request), "PERS", player);
        TagFieldSetString(request, sizeof(request), "LANG", getLanguageCode());
        sendRequest(0x10, 'rept', request, LobbyFunctor<&LobbyMan::onNewsRetrieved>::invoke, 20.0f);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onNewsRetrieved__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onNewsRetrieved(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    int error = msg->Error;
    if (error == 0)
        postEvent(0xE8);
    else
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(error));
}
#endif

INCLUDE_ASM("online/lobbyman", requestNews__8LobbyMani);
#ifdef SKIP_ASM
void LobbyMan::requestNews(int unknown)
{
    char request[0x100];

    if (Unknown00) {
        request[0] = 0;
        TagFieldSetNumber(request, sizeof(request), "NAME", unknown);
        sendRequest(0xE, 'news', request, LobbyFunctor<&LobbyMan::onRanklistRetrieved>::invoke, 20.0f);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onRanklistRetrieved__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// The lobby's news reply: 'new1' carries news text; 'new0' ends it, and the buddy server it names is
// connected to if it isn't already.
void LobbyMan::onRanklistRetrieved(LobbyApiMsgT* msg)
{
    Unknown00 = 1;
    if (msg->Error == 'new1') {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::NewsEvent(msg->Data));
    } else if (msg->Error == 'new0') {
        Unknown0C = 1;
        if (!BuddyMan::mBuddyMan->isConnected()) {
            char server[256];
            char resource[256];
            TagFieldGetString(TagFieldFind(msg->Data, "BUDDYSERVERNAME"), server, 256, "");
            int port = TagFieldGetNumber(TagFieldFind(msg->Data, "BUDDYPORT"), 13505);
            TagFieldGetString(TagFieldFind(msg->Data, "BUDDYRESOURCE"), resource, 256, "SSX-PS2-2004");
            BuddyMan::mBuddyMan->UnknownA4 = TagFieldGetNumber(TagFieldFind(msg->Data, "BUDDYMSGTIMEOUT"), 864000);
            BuddyMan::mBuddyMan->connect(server, port, Unknown80, Unknown4C, resource);
        }
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0x111));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", setRankList__8LobbyMani);
#ifdef SKIP_ASM
// Switches to another rank list: frees the old one's list and asks for the first 100 entries, or rebuilds the
// shown list when it already has them all.
void LobbyMan::setRankList(int list)
{
    if (Unknown00) {
        int old = UnknownF8;
        UnknownF8 = list;
        Unknown100 = LobbyApiInfoInt(LobbyApi, 'slot');
        if (getRankCount() < Unknown104[list]) {
            if (Unknown1EC[UnknownF8] != 0) {
                LobbyApiListFree(LobbyApi, 4, Unknown1EC[UnknownF8]);
                Unknown1EC[UnknownF8] = 0;
            }
            requestRankList(0, 100, old);
        } else {
            onranklistupdate(0);
        }
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int gRankListChannelBase = 0;
#endif

INCLUDE_ASM("online/lobbyman", requestRankList__8LobbyManiii);
#ifdef SKIP_ASM
// Asks for a part of the current rank list ('snap'): registers for the list's updates the first time, cancels
// the request stored at cancel, and remembers the new request's id.
void LobbyMan::requestRankList(int start, int range, int cancel)
{
    if (Unknown00 == 0) {
        return;
    }
    if (Unknown1EC[UnknownF8] == 0) {
        Unknown1EC[UnknownF8] =
            LobbyApiListAlloc(LobbyApi, 4, LobbyFunctor<&LobbyMan::onranklistupdate>::invoke, this);
    }
    char request[0x100];
    request[0] = 0;
    TagFieldSetNumber(request, sizeof(request), "INDEX", UnknownF8);
    TagFieldSetNumber(request, sizeof(request), "CHAN", gRankListChannelBase + 4);
    TagFieldSetNumber(request, sizeof(request), "START", start);
    TagFieldSetNumber(request, sizeof(request), "RANGE", range);
    TagFieldSetNumber(request, sizeof(request), "SEQN", UnknownF8);
    LobbyApiCancelCB(LobbyApi, Unknown178[cancel]);
    sendRequest(Unknown00, 'snap', request, LobbyFunctor<&LobbyMan::onPlayerFound>::invoke, 20.0f);
    Unknown178[UnknownF8] = mRequestId;
}
#endif

INCLUDE_ASM("online/lobbyman", onPlayerFound__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// A reply with START, SEQN and RANGE fields: keeps START plus RANGE in Unknown104 by SEQN, or posts the error.
void LobbyMan::onPlayerFound(LobbyApiMsgT* msg)
{
    int error = msg->Error;
    if (error == 0) {
        int start = TagFieldGetNumber(TagFieldFind(msg->Data, "START"), 0);
        int seqn = TagFieldGetNumber(TagFieldFind(msg->Data, "SEQN"), 0);
        int range = TagFieldGetNumber(TagFieldFind(msg->Data, "RANGE"), 0);
        Unknown104[seqn] = start + range;
    } else {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", findPlayer__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::findPlayer(const char* name)
{
    if (Unknown00 == 0) {
        return;
    }
    if (strcasecmp(Unknown80, name) == 0) {
        int type = 0x10E;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    } else {
        char request[0x100];
        request[0] = 0;
        TagFieldSetString(request, sizeof(request), "PERS", name);
        Unknown44 = 1;
        sendRequest(Unknown00, 'user', request, LobbyFunctor<&LobbyMan::onQuickMatchResponse>::invoke, 20.0f);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onQuickMatchResponse__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// The reply to a player search: posts a FindPlayerEvent with the player's persona, room, address and record, or
// the error.
void LobbyMan::onQuickMatchResponse(LobbyApiMsgT* msg)
{
    Unknown44 = 0;
    int error = msg->Error;
    if (error == 0) {
        char persona[256];
        char room[256];
        online::tFindPlayerData stats;
        char stat[256];
        int values[16];
        TagFieldGetString(TagFieldFind(msg->Data, "PERS"), persona, 256, "");
        TagFieldGetString(TagFieldFind(msg->Data, "STAT"), stat, 256, "");
        TagFieldGetStructure(stat, values, sizeof(values), "l*");
        stats.Unknown00[1] = values[2];
        stats.Unknown00[2] = values[2] + values[3] + values[4];
        stats.Unknown00[3] = values[6];
        stats.Unknown00[0] = TagFieldGetNumber(TagFieldFind(msg->Data, "RANK"), -1);
        stats.Unknown00[4] = -1;
        int address = TagFieldGetNumber(TagFieldFind(msg->Data, "ADDR"), 0);
        TagFieldGetString(TagFieldFind(msg->Data, "ROOM"), room, 256, "");
        mEvents.push_back(new ("NetEvent", 0x20000000, 0)
                              online::FindPlayerEvent(persona, room, address > 0, address, stats));
    } else {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", requestOnlineStatus__8LobbyManPCc);
#ifdef SKIP_ASM
// Unnamed and uncalled: asks the lobby whether the persona is online ('onln'); the answer goes to
// onchallengeresponse.
void LobbyMan::requestOnlineStatus(const char* persona)
{
    char request[0x100];

    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "PERS", persona);
    LobbyApiRequestCB(LobbyApi, 'onln', request, LobbyFunctor<&LobbyMan::onchallengeresponse>::invoke, this);
}
#endif

INCLUDE_ASM("online/lobbyman", onchallengeresponse__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// The reply to a request for a player's details: posts a tUserInfoEvent, or the error unless it is 'uusr'.
void LobbyMan::onchallengeresponse(LobbyApiMsgT* msg)
{
    int error = msg->Error;
    if (error == 0) {
        char text1[256];
        char text2[256];
        char text3[256];
        char stat[32];
        int values[16];
        online::tFindPlayerData stats;
        TagFieldGetString(TagFieldFind(msg->Data, "M"), text1, 256, "");
        TagFieldGetString(TagFieldFind(msg->Data, "N"), text2, 256, "");
        TagFieldGetString(TagFieldFind(msg->Data, "A"), text3, 256, "");
        int flags = TagFieldGetNumber(TagFieldFind(msg->Data, "F"), -1);
        int value = TagFieldGetNumber(TagFieldFind(msg->Data, "P"), -1);
        TagFieldGetString(TagFieldFind(msg->Data, "S"), stat, 20, "");
        int rank = TagFieldGetNumber(TagFieldFind(msg->Data, "R"), 0);
        TagFieldGetStructure(stat, values, sizeof(values), "l*");
        stats.Unknown00[0] = rank;
        stats.Unknown00[1] = values[2];
        stats.Unknown00[2] = values[2] + values[3] + values[4];
        stats.Unknown00[3] = values[6];
        stats.Unknown00[4] = flags;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0)
                              online::tUserInfoEvent(text1, text2, text3, value, flags, stats));
    } else if (error != 'uusr') {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", requestQuickMatch__8LobbyManPPvi);
#ifdef SKIP_ASM
// Asks for a quick match ('quik') of the "DeathRace" kind with the five picked options; only in state 1.
void LobbyMan::requestQuickMatch(void** options, int controller)
{
    char request[0x100];

    int state = Unknown00;
    if (state == 0) {
        return;
    }
    bool idle = state == 1;
    if (idle) {
        UnknownA4 = controller;
        request[0] = 0;
        TagFieldSetString(request, sizeof(request), "KIND", "DeathRace");
        TagFieldSetStructure(request, sizeof(request), "QMFP", options, 5 * sizeof(void*), "l*");
        sendRequest(0x12, 'quik', request, LobbyFunctor<&LobbyMan::onresultsreportresponse>::invoke, 20.0f);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", leaveRoom__8LobbyMan);
#ifdef SKIP_ASM
// Asks for a quick match ('quik' with KIND=*), or in state 0x19 leaves the game connection; then state 1 and
// event 0xE7.
void LobbyMan::leaveRoom()
{
    if (Unknown00 == 0) {
        return;
    }
    if (Unknown00 == 0x19) {
        if (getGameConnMan()->Unknown0 != 0) {
            closeRaceConnection(getGameConnMan(), 2);
        }
    } else if (Unknown00 != 1) {
        char request[0x100];
        request[0] = 0;
        TagFieldSetString(request, sizeof(request), "KIND", "*");
        mRequestTimeout = 20.0f;
        mRequestId = LobbyApiRequestCB(LobbyApi, 'quik', request,
                                   LobbyFunctor<&LobbyMan::onresultsreportresponse>::invoke, this);
    }
    Unknown00 = 1;
    int type = 0xE7;
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/lobbyman", onresultsreportresponse__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
// The reply to a results report: state 0x12 moves on to 0x14; an error goes back to state 1 and is posted.
void LobbyMan::onresultsreportresponse(LobbyApiMsgT* msg)
{
    if (msg->Error == 0) {
        if (Unknown00 == 0x12) {
            Unknown00 = 0x14;
        }
    } else {
        Unknown00 = 1;
        int error = msg->Error;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(error));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", getRoomCount__8LobbyMan);
#ifdef SKIP_ASM
int LobbyMan::getRoomCount()
{
    if (Unknown00 == 0) {
        return 0;
    }
    return DispListShown(Unknown5C);
}
#endif

INCLUDE_ASM("online/lobbyman", getRoomName__8LobbyMani);
#ifdef SKIP_ASM
const char* LobbyMan::getRoomName(int room)
{
    if (Unknown00 == 0) {
        return 0;
    }
    return static_cast<tRoom*>(DispListIndex(Unknown5C, room))->Name;
}
#endif

INCLUDE_ASM("online/lobbyman", isRoomLocked__8LobbyMani);
#ifdef SKIP_ASM
bool LobbyMan::isRoomLocked(int room)
{
    if (Unknown00 == 0) {
        return false;
    }
    int flags = static_cast<tRoom*>(DispListIndex(Unknown5C, room))->Flags;
    return flags & 1;
}
#endif

INCLUDE_ASM("online/lobbyman", getUserCount__8LobbyMan);
#ifdef SKIP_ASM
int LobbyMan::getUserCount()
{
    if (Unknown00 == 0) {
        return 0;
    }
    return DispListShown(Unknown60);
}
#endif

INCLUDE_ASM("online/lobbyman", getUserName__8LobbyManiPi);
#ifdef SKIP_ASM
const char* LobbyMan::getUserName(int index, int* flag)
{
    if (Unknown00 == 0) {
        return 0;
    }
    tLobbyUser* user = static_cast<tLobbyUser*>(DispListIndex(Unknown60, index));
    if (user) {
        if (flag) {
            *flag = (user->Flags >> 21) & 1;
        }
        return user->Name;
    }
    return " ";
}
#endif

INCLUDE_ASM("online/lobbyman", isPlayerInGame__8LobbyMani);
#ifdef SKIP_ASM
int LobbyMan::isPlayerInGame(int player)
{
    if (Unknown00 == 0) {
        return 0;
    }
    tLobbyUser* user = static_cast<tLobbyUser*>(DispListIndex(Unknown60, player));
    if (user) {
        return (user->Flags >> 21) & 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("online/lobbyman", getUserInfo__8LobbyManiP11tRoomPlayer);
#ifdef SKIP_ASM
void LobbyMan::getUserInfo(int player, tRoomPlayer* info)
{
    int values[16];
    if (Unknown00) {
        tLobbyUser* user = static_cast<tLobbyUser*>(DispListIndex(Unknown60, player));
        const char* stat;
        if (user && user->Stat) {
            stat = user->Stat;
            info->Rank = user->Unknown34;
            info->Unknown10 = atoi(user->Unknown28);
        } else {
            info->Rank = 0;
            stat = 0;
            info->Unknown10 = 0;
        }
        TagFieldGetStructure(stat, values, sizeof(values), "l*");
        info->Wins = values[2];
        info->NumGames = values[2] + values[3] + values[4];
        info->Disconnects = values[6];
    }
}
#endif

INCLUDE_ASM("online/lobbyman", getRankCount__8LobbyMan);
#ifdef SKIP_ASM
static inline int listCount_F338(DispListT* h)
{
    return h ? DispListCount(h) : 0;
}

// The number of entries in the current rank list (0 with no connection).
int LobbyMan::getRankCount()
{
    LobbyMan* self = this;
    if (self->Unknown00 == 0)
        return 0;
    return listCount_F338(self->Unknown1EC[self->UnknownF8]);
}
#endif

INCLUDE_ASM("online/lobbyman", getRankEntry__8LobbyManiPiT2);
#ifdef SKIP_ASM
tListEntry* LobbyMan::getRankEntry(int index, int* value, int* rank)
{
    int values[2];
    if (Unknown00 == 0) {
        return 0;
    }
    tListEntry* entry = static_cast<tListEntry*>(DispListIndex(Unknown1EC[UnknownF8], index));
    if (entry) {
        TagFieldGetStructure(entry->Stat, values, sizeof(values), "l*");
        *rank = values[1];
        if (UnknownF8 == 0) {
            *value = entry->Unknown00;
        } else {
            *value = values[0];
        }
    }
    return entry;
}
#endif

INCLUDE_ASM("online/lobbyman", isInRoom__8LobbyMan);
#ifdef SKIP_ASM
int LobbyMan::isInRoom()
{
    if (Unknown00 == 0) {
        return 0;
    }
    const char* room = LobbyApiInfoPtr(LobbyApi, 'room');
    return room && *room;
}
#endif

INCLUDE_ASM("online/lobbyman", challengePlayer__8LobbyManii);
#ifdef SKIP_ASM
// Unnamed and uncalled: challenges the player at index.
void LobbyMan::challengePlayer(int index, int controller)
{
    challengePlayer(getUserName(index, 0), controller);
}
#endif

INCLUDE_ASM("online/lobbyman", challengePlayer__8LobbyManPCci);
#ifdef SKIP_ASM
// Challenges a player: sends them the "challenge" private message with the race set up in the back end, the
// rules, this build's signature and our record, and goes to state 0x16.
void LobbyMan::challengePlayer(const char* player, int controller)
{
    if (Unknown00 == 0) {
        return;
    }
    char text[0x40];
    UnknownB4 = true;
    Unknown98 = player;
    UnknownA4 = controller;
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int location = newRace->getLocationID();
    int gameMode = newRace->getGameMode();
    int gameEvent = newRace->getGameEvent();
    int ranked = network->getIsRankedGame();
    bool rule6 = cBERules::getUnknownBit6();
    bool rule8 = cBERules::getUnknownBit8();
    int numberAI = newRace->getAIRiders_Num();
    bool rule7 = cBERules::getUnknownBit7();
    sprintf(text, "%s %d %d %d %d %d %d %d %d %s %d %d %d %d", "challenge", location, gameMode, gameEvent, ranked,
            rule6, rule8, numberAI, rule7, cCommSystem::mCommSystem->getSignature(), UnknownB8.Wins,
            UnknownB8.NumGames, UnknownB8.Disconnects, UnknownB8.Rank);
    sendPrivateMessage(Unknown98, text);
    Unknown00 = 0x16;
}
#endif

INCLUDE_ASM("online/lobbyman", cancelChallenge__8LobbyManii);
#ifdef SKIP_ASM
void LobbyMan::cancelChallenge(int post, int notify)
{
    if (Unknown00 == 0) {
        return;
    }
    if (Unknown00 == 0x15 || Unknown00 == 0x16 || Unknown00 == 0x18) {
        if (notify) {
            abortChallenge();
        }
        LobbyApiCancelCB(LobbyApi, mRequestId);
        clearChallenge();
    } else if (Unknown00 == 0x19) {
        withdrawChallenge(0);
    }
    if (post) {
        int type = 0xEE;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", withdrawChallenge__8LobbyMani);
#ifdef SKIP_ASM
void LobbyMan::withdrawChallenge(int event)
{
    if (Unknown00 == 0) {
        return;
    }
    if (Unknown00 == 0x19) {
        char request[0x100];
        mRequestTimeout = 20.0f;
        request[0] = 0;
        TagFieldSetString(request, sizeof(request), "PERS", "*");
        LobbyApiRequestCB(LobbyApi, 'chal', request, 0, 0);
        Unknown00 = 1;
    }
    if (event) {
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(event));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", clearChallenge__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::clearChallenge()
{
    LobbyApiRequestCB(LobbyApi, 'chal', "", 0, 0);
    Unknown00 = 1;
}
#endif

INCLUDE_ASM("online/lobbyman", onchallengestatus__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onchallengestatus(LobbyApiMsgT* msg)
{
    char mode[0x10];
    TagFieldGetString(TagFieldFind(msg->Data, "MODE"), mode, sizeof(mode), "");
    if (msg->Error) {
        if (Unknown00 == 0x15) {
            Unknown00 = 1;
            abortChallenge();
            mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(msg->Error));
        }
    } else if (strcmp(mode, "chal") == 0) {
        if (Unknown00 == 0x15) {
            lockChallenge(Unknown98, 0x18);
        }
    } else if (strcmp(mode, "idle") != 0 && strcmp(mode, "play") == 0) {
        if (Unknown00 == 0x15) {
            Unknown00 = 0x18;
            mRequestTimeout = 20.0f;
            gChallengeLockTimer = 20.0f;
        }
    }
}
#endif

INCLUDE_ASM("online/lobbyman", hostChallenge__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::hostChallenge(const char* player)
{
    char request[0x100];
    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "PERS", player);
    TagFieldSetString(request, sizeof(request), "HOST", "1");
    Unknown00 = 1;
    sendRequest(0x15, 'chal', request, LobbyFunctor<&LobbyMan::onchallengestatus>::invoke, 20.0f);
}
#endif

INCLUDE_ASM("online/lobbyman", joinChallenge__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::joinChallenge(const char* player)
{
    char request[0x100];
    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "PERS", player);
    TagFieldSetString(request, sizeof(request), "HOST", "0");
    Unknown00 = 1;
    sendRequest(0x18, 'chal', request, LobbyFunctor<&LobbyMan::onchallengestatus>::invoke, 20.0f);
}
#endif

INCLUDE_ASM("online/lobbyman", acceptChallenge__8LobbyManPCci);
#ifdef SKIP_ASM
void LobbyMan::acceptChallenge(const char* player, int unknown)
{
    if (Unknown00) {
        UnknownA4 = unknown;
        lockChallenge(player, 0x17);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", sendPrivateMessage__8LobbyManPCcT1);
#ifdef SKIP_ASM
void LobbyMan::sendPrivateMessage(const char* player, const char* reply)
{
    char request[0x100];
    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "PRIV", player);
    TagFieldSetString(request, sizeof(request), "TEXT", reply);
    TagFieldSetFlags(request, sizeof(request), "ATTR", 0x40004000);
    LobbyApiRequestCB(LobbyApi, 'mesg', request, LobbyFunctor<&LobbyMan::onPrivateMessageReply>::invoke, this);
}
#endif

INCLUDE_ASM("online/lobbyman", onPrivateMessageReply__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onPrivateMessageReply(LobbyApiMsgT* msg) {}
#endif

INCLUDE_ASM("online/lobbyman", declineChallenge__8LobbyManPCc);
#ifdef SKIP_ASM
void LobbyMan::declineChallenge(const char* player)
{
    sendPrivateMessage(player, "decline");
}
#endif

INCLUDE_ASM("online/lobbyman", abortChallenge__8LobbyMan);
#ifdef SKIP_ASM
void LobbyMan::abortChallenge()
{
    sendPrivateMessage(Unknown98, "abortChal");
}
#endif

INCLUDE_ASM("online/lobbyman", lockChallenge__8LobbyManPCci);
#ifdef SKIP_ASM
void LobbyMan::lockChallenge(const char* player, int state)
{
    sendPrivateMessage(player, "lockChal");
    int type = 0x110;
    Unknown00 = state;
    mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    mRequestTimeout = 20.0f;
    gChallengeLockTimer = 21.0f;
}
#endif

INCLUDE_ASM("online/lobbyman", reportResults__8LobbyManiiiPC11tRiderStatsT4);
#ifdef SKIP_ASM
// 1 when value is set (inline in retail; no name known).
static inline int func_unknownIsSet(int value)
{
    int set = 0;
    if (value) {
        set = 1;
    }
    return set;
}

// The time from the race start to an end time, 0 when it is not set (inline in retail; no name known).
static inline int func_unknownRaceTime(int end)
{
    int time = 0;
    if (end) {
        time = end - cGameComm::mGameComm->Unknown034;
    }
    return time;
}
// Reports a finished online race to the lobby ('rank', DevvyDont's LobbyMan_reportRaceResult): a tag record of the
// race (when, the reporter, the auth text when sendAuth is set, the connection errors, who quit, finished or did not
// finish, the location and whether it was scored, the desync flag) and, for the host (0) and the other player (1),
// the name, quit and disconnect times, cheat count, character, final time or score and the race statistics. This
// machine's side is myIndex and myStats when it hosts, otherIndex and otherStats when it does not. Posts event 0x100.
void LobbyMan::reportResults(int sendAuth, int myIndex, int otherIndex, const tRiderStats* myStats,
                             const tRiderStats* otherStats)
{
    char record[0x800];
    if (Unknown00 == 0) {
        return;
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    cGameModeMan* gameMode = SSXApp->GameModeMan;
    int localDropped = 0;
    int remoteDropped = 0;
    if (cGameComm::mGameComm->mCommErrorWasSignificant) {
        if (cGameComm::mGameComm->Unknown09C == 0) {
            localDropped = 1;
        } else {
            remoteDropped = 1;
        }
    }
    int localQuit = 0;
    int remoteQuit = 0;
    if (!cGameComm::mGameComm->mLocalFinishedRace) {
        localQuit = 1;
    }
    if (!cGameComm::mGameComm->mRemoteFinishedRace) {
        remoteQuit = 1;
    }
    int hostIndex;
    const char* reporter;
    int hostQuitTime;
    int hostDiscTime;
    int hostDisconnected;
    int hostFinished;
    const tRiderStats* hostStats;
    int hostCheats;
    int guestIndex;
    int guestCharacter;
    int guestQuitTime;
    int guestDiscTime;
    int guestFinished;
    int guestDisconnected;
    const tRiderStats* guestStats;
    int guestCheats;
    if (network->getIsHost()) {
        hostIndex = myIndex;
        reporter = Unknown88.Unknown08.Str;
        hostQuitTime = localQuit ? func_unknownRaceTime(cGameComm::mGameComm->LocalEndSec) : 0;
        hostDiscTime = localDropped ? func_unknownRaceTime(cGameComm::mGameComm->LocalEndSec) : 0;
        hostDisconnected = 0;
        if (cGameComm::mGameComm->mLocalDisconnected) {
            hostDisconnected = 1;
        }
        hostFinished = 0;
        if (cGameComm::mGameComm->mLocalFinishedRace) {
            hostFinished = 1;
        }
        hostStats = myStats;
        hostCheats = cGameComm::mGameComm->mCheating[0];
        guestIndex = otherIndex;
        guestCharacter = network->getOpponentCharacterID();
        guestQuitTime = remoteQuit ? func_unknownRaceTime(cGameComm::mGameComm->Unknown03C) : 0;
        guestDiscTime = remoteDropped ? func_unknownRaceTime(cGameComm::mGameComm->Unknown03C) : 0;
        guestDisconnected = 0;
        if (cGameComm::mGameComm->mRemoteDisconnected) {
            guestDisconnected = 1;
        }
        guestStats = otherStats;
        guestCheats = cGameComm::mGameComm->mCheating[1];
        guestFinished = 0;
        if (cGameComm::mGameComm->mRemoteFinishedRace) {
            guestFinished = 1;
        }
    } else {
        hostIndex = otherIndex;
        reporter = Unknown88.Unknown0C.Str;
        hostQuitTime = remoteQuit ? func_unknownRaceTime(cGameComm::mGameComm->Unknown03C) : 0;
        hostDiscTime = remoteDropped ? func_unknownRaceTime(cGameComm::mGameComm->Unknown03C) : 0;
        hostDisconnected = 0;
        if (cGameComm::mGameComm->mRemoteDisconnected) {
            hostDisconnected = 1;
        }
        hostFinished = 0;
        if (cGameComm::mGameComm->mRemoteFinishedRace) {
            hostFinished = 1;
        }
        hostStats = otherStats;
        hostCheats = cGameComm::mGameComm->mCheating[1];
        guestIndex = myIndex;
        guestCharacter = network->getMyCharacterID();
        guestQuitTime = localQuit ? func_unknownRaceTime(cGameComm::mGameComm->LocalEndSec) : 0;
        guestDiscTime = localDropped ? func_unknownRaceTime(cGameComm::mGameComm->LocalEndSec) : 0;
        guestDisconnected = 0;
        if (cGameComm::mGameComm->mLocalDisconnected) {
            guestDisconnected = 1;
        }
        guestStats = myStats;
        guestCheats = cGameComm::mGameComm->mCheating[0];
        guestFinished = 0;
        if (cGameComm::mGameComm->mLocalFinishedRace) {
            guestFinished = 1;
        }
    }
    record[0] = 0;
    TagFieldSetEpoch(record, sizeof(record), "WHEN", UnknownA0);
    TagFieldSetString(record, sizeof(record), "REPT", reporter);
    if (sendAuth) {
        TagFieldSetString(record, sizeof(record), "AUTH", Unknown9C.Str);
    }
    TagFieldSetNumber(record, sizeof(record), "COMMERR", cGameComm::mGameComm->mCommError);
    TagFieldSetNumber(record, sizeof(record), "SCOMERR", cGameComm::mGameComm->mCommErrorWasSignificant);
    TagFieldSetNumber(record, sizeof(record), "PINGRSLT", cGameComm::mGameComm->Unknown09C);
    TagFieldSetNumber(record, sizeof(record), "STALLCNT", cGameComm::mGameComm->Unknown0B4);
    TagFieldSetNumber(record, sizeof(record), "CERRSTAT", cGameComm::mGameComm->mStateOnCommError);
    TagFieldSetNumber(record, sizeof(record), "CERRFLGS", cGameComm::mGameComm->mFlagsOnCommError);
    TagFieldSetNumber(record, sizeof(record), "DIDQUIT0", hostDisconnected);
    TagFieldSetNumber(record, sizeof(record), "DIDQUIT1", guestDisconnected);
    TagFieldSetNumber(record, sizeof(record), "FINISH0", hostFinished);
    TagFieldSetNumber(record, sizeof(record), "FINISH1", guestFinished);
    TagFieldSetNumber(record, sizeof(record), "DNF0", func_unknownIsSet(cGameModeMan::bDidNotFinish[hostIndex]));
    TagFieldSetNumber(record, sizeof(record), "DNF1", func_unknownIsSet(cGameModeMan::bDidNotFinish[guestIndex]));
    TagFieldSetNumber(record, sizeof(record), "RSLTSLCK", func_unknownIsSet(gameMode->bAreResultsLocked));
    int location = race->getLocationID();
    TagFieldSetNumber(record, sizeof(record), "RACETRA0", location);
    int scored = race->getGameEvent();
    if (location >= kLOCATION_ABC1 && location <= kLOCATION_EBC3) {
        if (scored == kGAMEEVENT_RIVALTIME) {
            scored = 0;
        } else {
            scored = 1;
        }
    }
    TagFieldSetNumber(record, sizeof(record), "RACEEVE0", scored);
    TagFieldSetNumber(record, sizeof(record), "DESYNC", cGameComm::mGameComm->mDesync);
    TagFieldSetString(record, sizeof(record), "NAME0", Unknown88.Unknown08.Str);
    TagFieldSetNumber(record, sizeof(record), "QUIT0", hostQuitTime);
    TagFieldSetNumber(record, sizeof(record), "CHEAT0", hostCheats);
    TagFieldSetNumber(record, sizeof(record), "DISC0", hostDiscTime);
    TagFieldSetNumber(record, sizeof(record), "CHARACTER0", network->getMyCharacterID());
    if (!scored) {
        TagFieldSetNumber(record, sizeof(record), "RACETIM0", cGameModeMan::uiFinalScores[hostIndex]);
    } else {
        TagFieldSetNumber(record, sizeof(record), "SCORE0", cGameModeMan::uiFinalScores[hostIndex]);
    }
    TagFieldSetNumber(record, sizeof(record), "SPINDEG0", hostStats->SpinDegs);
    TagFieldSetNumber(record, sizeof(record), "FLIPDEG0", hostStats->FlipDegs);
    TagFieldSetNumber(record, sizeof(record), "NUMGRAB0", hostStats->NumGrabs);
    TagFieldSetNumber(record, sizeof(record), "NUMRAIL0", hostStats->NumRails);
    TagFieldSetNumber(record, sizeof(record), "NUMTLAN0", hostStats->NumTricksLanded);
    TagFieldSetNumber(record, sizeof(record), "NUMUTRI0", hostStats->NumUberTricks);
    TagFieldSetNumber(record, sizeof(record), "NUMRESE0", hostStats->NumResets);
    TagFieldSetNumber(record, sizeof(record), "NUMWIPE0", hostStats->NumWipeouts);
    TagFieldSetNumber(record, sizeof(record), "NUMFRAG0", hostStats->NumFrags);
    TagFieldSetNumber(record, sizeof(record), "NUMDEAD0", hostStats->NumDeaths);
    TagFieldSetNumber(record, sizeof(record), "NUMPLAY0", hostStats->NumMultipliers);
    TagFieldSetNumber(record, sizeof(record), "NUMCCHL0", hostStats->NumComboChainLinks);
    TagFieldSetNumber(record, sizeof(record), "NUMPLAB0", hostStats->NumPerfectLandingBonus);
    TagFieldSetNumber(record, sizeof(record), "NUMSLAB0", hostStats->NumLastSecondLandingBonus);
    TagFieldSetNumber(record, sizeof(record), "AIRTIME0", (unsigned int)hostStats->AirTime);
    TagFieldSetNumber(record, sizeof(record), "GRABTIM0", (unsigned int)hostStats->GrabTime);
    TagFieldSetNumber(record, sizeof(record), "RAILDIS0", (unsigned int)hostStats->RailDist);
    TagFieldSetNumber(record, sizeof(record), "BAIRTIM0", (unsigned int)hostStats->BiggestAirTime);
    TagFieldSetNumber(record, sizeof(record), "BGRABTI0", (unsigned int)hostStats->BiggestGrabTime);
    TagFieldSetNumber(record, sizeof(record), "BRAILDI0", (unsigned int)hostStats->BiggestRailDist);
    TagFieldSetNumber(record, sizeof(record), "MAXSPEE0", (unsigned int)hostStats->MaxSpeedCPS);
    TagFieldSetNumber(record, sizeof(record), "MAXAVSP0", (unsigned int)hostStats->MaxAvgSpeedCPS);
    TagFieldSetNumber(record, sizeof(record), "SUMSPEE0", (unsigned int)hostStats->SumSpeedCPS);
    TagFieldSetNumber(record, sizeof(record), "SUMTICK0", (unsigned int)hostStats->SumTick);
    TagFieldSetNumber(record, sizeof(record), "TRICKL10", hostStats->TricksAtLevel[0]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL20", hostStats->TricksAtLevel[1]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL30", hostStats->TricksAtLevel[2]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL40", hostStats->TricksAtLevel[3]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL50", hostStats->TricksAtLevel[4]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL60", hostStats->TricksAtLevel[5]);
    TagFieldSetNumber(record, sizeof(record), "BESTRPO0", hostStats->BestTrickPoints);
    TagFieldSetNumber(record, sizeof(record), "POINTS0", hostStats->TotalPoints);
    TagFieldSetNumber(record, sizeof(record), "PLOSTWI0", hostStats->TotalPointsLostToWipeouts);
    TagFieldSetNumber(record, sizeof(record), "PLOSTRE0", hostStats->TotalPointsLostToResets);
    TagFieldSetNumber(record, sizeof(record), "CHARACTER1", guestCharacter);
    if (!scored) {
        TagFieldSetNumber(record, sizeof(record), "RACETIM1", cGameModeMan::uiFinalScores[guestIndex]);
    } else {
        TagFieldSetNumber(record, sizeof(record), "SCORE1", cGameModeMan::uiFinalScores[guestIndex]);
    }
    TagFieldSetString(record, sizeof(record), "NAME1", Unknown88.Unknown0C.Str);
    TagFieldSetNumber(record, sizeof(record), "QUIT1", guestQuitTime);
    TagFieldSetNumber(record, sizeof(record), "CHEAT1", guestCheats);
    TagFieldSetNumber(record, sizeof(record), "DISC1", guestDiscTime);
    TagFieldSetNumber(record, sizeof(record), "SPINDEG1", guestStats->SpinDegs);
    TagFieldSetNumber(record, sizeof(record), "FLIPDEG1", guestStats->FlipDegs);
    TagFieldSetNumber(record, sizeof(record), "NUMGRAB1", guestStats->NumGrabs);
    TagFieldSetNumber(record, sizeof(record), "NUMRAIL1", guestStats->NumRails);
    TagFieldSetNumber(record, sizeof(record), "NUMTLAN1", guestStats->NumTricksLanded);
    TagFieldSetNumber(record, sizeof(record), "NUMUTRI1", guestStats->NumUberTricks);
    TagFieldSetNumber(record, sizeof(record), "NUMRESE1", guestStats->NumResets);
    TagFieldSetNumber(record, sizeof(record), "NUMWIPE1", guestStats->NumWipeouts);
    TagFieldSetNumber(record, sizeof(record), "NUMFRAG1", guestStats->NumFrags);
    TagFieldSetNumber(record, sizeof(record), "NUMDEAD1", guestStats->NumDeaths);
    TagFieldSetNumber(record, sizeof(record), "NUMPLAY1", guestStats->NumMultipliers);
    TagFieldSetNumber(record, sizeof(record), "NUMCCHL1", guestStats->NumComboChainLinks);
    TagFieldSetNumber(record, sizeof(record), "NUMPLAB1", guestStats->NumPerfectLandingBonus);
    TagFieldSetNumber(record, sizeof(record), "NUMSLAB1", guestStats->NumLastSecondLandingBonus);
    TagFieldSetNumber(record, sizeof(record), "AIRTIME1", (unsigned int)guestStats->AirTime);
    TagFieldSetNumber(record, sizeof(record), "GRABTIM1", (unsigned int)guestStats->GrabTime);
    TagFieldSetNumber(record, sizeof(record), "RAILDIS1", (unsigned int)guestStats->RailDist);
    TagFieldSetNumber(record, sizeof(record), "BAIRTIM1", (unsigned int)guestStats->BiggestAirTime);
    TagFieldSetNumber(record, sizeof(record), "BGRABTI1", (unsigned int)guestStats->BiggestGrabTime);
    TagFieldSetNumber(record, sizeof(record), "BRAILDI1", (unsigned int)guestStats->BiggestRailDist);
    TagFieldSetNumber(record, sizeof(record), "MAXSPEE1", (unsigned int)guestStats->MaxSpeedCPS);
    TagFieldSetNumber(record, sizeof(record), "MAXAVSP1", (unsigned int)guestStats->MaxAvgSpeedCPS);
    TagFieldSetNumber(record, sizeof(record), "SUMSPEE1", (unsigned int)guestStats->SumSpeedCPS);
    TagFieldSetNumber(record, sizeof(record), "SUMTICK1", (unsigned int)guestStats->SumTick);
    TagFieldSetNumber(record, sizeof(record), "TRICKL11", guestStats->TricksAtLevel[0]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL21", guestStats->TricksAtLevel[1]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL31", guestStats->TricksAtLevel[2]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL41", guestStats->TricksAtLevel[3]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL51", guestStats->TricksAtLevel[4]);
    TagFieldSetNumber(record, sizeof(record), "TRICKL61", guestStats->TricksAtLevel[5]);
    TagFieldSetNumber(record, sizeof(record), "BESTRPO1", guestStats->BestTrickPoints);
    TagFieldSetNumber(record, sizeof(record), "POINTS1", guestStats->TotalPoints);
    TagFieldSetNumber(record, sizeof(record), "PLOSTWI1", guestStats->TotalPointsLostToWipeouts);
    TagFieldSetNumber(record, sizeof(record), "PLOSTRE1", guestStats->TotalPointsLostToResets);
    sendRequest(Unknown00, 'rank', record, LobbyFunctor<&LobbyMan::onRoomJoined>::invoke, 20.0f);
    postEvent(0x100);
}
#endif

INCLUDE_ASM("online/lobbyman", onRoomJoined__8LobbyManP12LobbyApiMsgT);
#ifdef SKIP_ASM
void LobbyMan::onRoomJoined(LobbyApiMsgT* msg)
{
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    if (msg->Error == 0 || (msg->Error == 'rank' && !network->getIsRankedGame())) {
        int type = 0x101;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    } else {
        int error = msg->Error;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::ErrorEvent(error));
        int type = 0x101;
        mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", getErrorString__8LobbyMani);
#ifdef SKIP_ASM
cBXString LobbyMan::getErrorString(int error)
{
    switch (error) {
    case 'dupl':
        return cBXString("Duplicate");
    case 'time':
        return cBXString("Timeout");
    }
    cBXString text;
    text.printf("Unknown Error Code %08x '%c%c%c%c'\n", error, static_cast<unsigned int>(error) >> 24,
                (static_cast<unsigned int>(error) >> 16) & 0xFF, (static_cast<unsigned int>(error) >> 8) & 0xFF,
                error & 0xFF);
    return text;
}
#endif

INCLUDE_ASM("online/lobbyman", resetAccount__8LobbyMan);
#ifdef SKIP_ASM
// Clears the account being entered and sets its defaults (born 1 January 1985).
void LobbyMan::resetAccount()
{
    Unknown260.Unknown00.release();
    Unknown260.Unknown04.release();
    Unknown260.Unknown08.release();
    Unknown260.Unknown0C.release();
    Unknown260.Unknown10.release();
    Unknown260.Unknown38 = 1;
    Unknown260.Unknown3C = 1;
    Unknown260.Unknown28 = 1;
    Unknown260.Unknown34 = 0;
    Unknown260.Unknown2C = 1;
    Unknown260.Unknown30 = 1985;
    Unknown260.Unknown40 = 0;
}
#endif

INCLUDE_ASM("online/lobbyman", construct__8BuddyMan);
#ifdef SKIP_ASM
void BuddyMan::construct()
{
    BuddyMan::mBuddyMan = new ("BuddyMan", 0x20000000, 0) BuddyMan;
}
#endif

INCLUDE_ASM("online/lobbyman", destroy__8BuddyMan);
#ifdef SKIP_ASM
void BuddyMan::destroy()
{
    if (BuddyMan::mBuddyMan) {
        BuddyMan::mBuddyMan->resetServer();
        BuddyMan::mBuddyMan->purgeMessages();
        BuddyMan::mBuddyMan->disconnect();
        delete BuddyMan::mBuddyMan;
        BuddyMan::mBuddyMan = 0;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", resetServer__8BuddyMan);
#ifdef SKIP_ASM
void BuddyMan::resetServer()
{
    Unknown00[0] = 0;
    Unknown40 = -1;
    Unknown44[0] = 0;
    Unknown64[0] = 0;
}
#endif

INCLUDE_ASM("online/lobbyman", purgeMessages__8BuddyMan);
#ifdef SKIP_ASM
// Deletes every stored message.
void BuddyMan::purgeMessages()
{
    while (mMessages.begin() != mMessages.end()) {
        const cPrivateMessage* message = mMessages.back();
        mMessages.pop_back();
        delete message;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", addMessageSenders__8BuddyMan);
#ifdef SKIP_ASM
// Makes the sender of every stored message who isn't on the roster a temporary buddy.
void BuddyMan::addMessageSenders()
{
    for (int i = 0; i < func_unknownInstance()->getMessageCount(); i++) {
        cPrivateMessage* message = func_unknownInstance()->getMessage(i);
        if (func_unknownInstance()->findBuddy(message->Unknown00) < 0) {
            int result;
            func_unknownInstance()->addToRoster(message->Unknown00, 2, &result);
        }
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
BuddyMan* BuddyMan::mBuddyMan = 0;
#endif

INCLUDE_ASM("online/lobbyman", connect__8BuddyManPCciT1N21);
#ifdef SKIP_ASM
void BuddyMan::connect(const char* server, int port, const char* unknown3, const char* unknown4,
                             const char* resource)
{
    if (UnknownC8 == 0) {
        createBuddyApi(resource);
        BuddyApiConfig(UnknownC8, resource, 'ssx3', getLanguageCode(), 0);
    }
    strcpy(Unknown00, server);
    Unknown40 = port;
    strcpy(Unknown44, unknown3);
    strcpy(Unknown64, unknown4);
    UnknownD0 = 0;
    UnknownDC = 0;
    UnknownE0 = 0;
    UnknownD4 = 30.0f;
    UnknownD8 = 1;
    cBXString key;
    key = unknown3;
    key += ":";
    key += unknown4;
    cBXString path;
    path = "/cso/";
    path += resource;
    UnknownEC = resource;
    BuddyApiConnect(UnknownC8, server, port, 30, key, path, BuddyFunctor<&BuddyMan::onconnect>::invoke, this);
}
#endif

INCLUDE_ASM("online/lobbyman", reconnect__8BuddyMan);
#ifdef SKIP_ASM
// Connects again with the stored server details, when there are any and no connection is being made.
void BuddyMan::reconnect()
{
    if (Unknown40 >= 0 && !func_unknownIsConnecting()) {
        connect(Unknown00, Unknown40, Unknown44, Unknown64, UnknownEC);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", disconnect__8BuddyMan);
#ifdef SKIP_ASM
void BuddyMan::disconnect()
{
    setPresence(0, 1, 0, 0, 0);
    destroyBuddyApi();
    UnknownD8 = 0;
    UnknownD0 = 0;
    UnknownDC = 0;
    UnknownE0 = 0;
    UnknownE8 = 0;
}
#endif

INCLUDE_ASM("online/lobbyman", isConnected__8BuddyMan);
#ifdef SKIP_ASM
// Retail builds the result in a 64-bit register (movz of a constant), so it is a long; it tests UnknownD8 with xori/beqz.
long BuddyMan::isConnected()
{
    long result = 0;
    if (UnknownC8 != 0) {
        bool d8Set = UnknownD8 == 1;
        if (!d8Set) {
            result = 1;
            if (UnknownE0 == 0)
                result = 0;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("online/lobbyman", update__8BuddyMan);
#ifdef SKIP_ASM
// Runs the buddy API for a frame, and resets the connection when it has failed or closed.
void BuddyMan::update()
{
    if (UnknownC8) {
        BuddyApiUpdate(UnknownC8);
        if (UnknownDC) {
            disconnect();
            UnknownDC = 0;
        }
    }
}
#endif

INCLUDE_ASM("online/lobbyman", func_002614E0__Fv);
#ifdef SKIP_ASM
void func_002614E0() {}
#endif

INCLUDE_ASM("online/lobbyman", createBuddyApi__8BuddyManPCc);
#ifdef SKIP_ASM
void BuddyMan::createBuddyApi(const char* resource)
{
    UnknownC8 = BuddyApiCreate(resource, "2003-10-20");
    BuddyApiRecv(UnknownC8, BuddyFunctor<&BuddyMan::onReceiveMessage>::invoke, this);
}
#endif

INCLUDE_ASM("online/lobbyman", destroyBuddyApi__8BuddyMan);
#ifdef SKIP_ASM
// Shuts the buddy API down, dropping every challenge first.
void BuddyMan::destroyBuddyApi()
{
    if (UnknownC8) {
        while (mChallengers.begin() != mChallengers.end()) {
            const cChallenger* challenger = mChallengers.back();
            LobbyMan::mLobbyMan->declineChallenge(challenger->Unknown00);
            mChallengers.pop_back();
            delete challenger;
        }
        BuddyApiFlush(UnknownC8);
        BuddyApiDestroy(UnknownC8);
        UnknownC8 = 0;
        UnknownCC = 0;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onconnect__8BuddyManP12BuddyApiMsgT);
#ifdef SKIP_ASM
// The buddy connection's messages. 'auth': on success asks for the roster, sorts it and sets the presence; on
// failure posts event 0x104 and keeps the code. 'conn': a closed or failed connection is flagged.
void BuddyMan::onconnect(BuddyApiMsgT* msg)
{
    switch (msg->Type) {
    case 'conn':
        if (msg->Kind == 2) {
            UnknownDC = 1;
            if (UnknownD0 == 0) {
                UnknownD0 = 1;
            }
        } else if (msg->Kind == 6) {
            UnknownE8 = 0;
            UnknownDC = 1;
            if (UnknownD0 == 0) {
                UnknownD0 = 1;
            }
        } else if (msg->Kind == 4) {
            UnknownDC = 1;
            if (UnknownD0 == 0) {
                UnknownD0 = 1;
            }
        } else if (msg->Kind == 3) {
            UnknownDC = 1;
            if (UnknownD0 == 0) {
                UnknownD0 = 1;
            }
        }
        break;
    case 'auth':
        if (msg->Code == 0) {
            UnknownCC = BuddyApiRoster(UnknownC8, BuddyFunctor<&BuddyMan::onrosterupdate>::invoke, this);
            DispListSort(UnknownCC, 0, 0, compareBuddyNames);
            setPresence(1, 0, 0, 0, 0);
            UnknownD8 = 0;
            UnknownE0 = 1;
        } else {
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0x104));
            int code = msg->Code;
            UnknownDC = 1;
            UnknownD0 = code;
        }
        break;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onrosterupdate__8BuddyManP12BuddyApiMsgT);
#ifdef SKIP_ASM
// A roster update: the first 'endr' (end of roster) posts event 0x107, anything else 0x106.
void BuddyMan::onrosterupdate(BuddyApiMsgT* msg)
{
    if (msg->Type == 'endr' && UnknownE8 == 0) {
        int type = 0x107;
        addMessageSenders();
        UnknownE8 = 1;
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    } else {
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0x106));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", onBuddyAdd__8BuddyManP12BuddyApiMsgT);
#ifdef SKIP_ASM
void BuddyMan::onBuddyAdd(BuddyApiMsgT* msg)
{
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0x10A));
}
#endif

INCLUDE_ASM("online/lobbyman", onBuddyDelete__8BuddyManP12BuddyApiMsgT);
#ifdef SKIP_ASM
void BuddyMan::onBuddyDelete(BuddyApiMsgT* msg)
{
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0x10B));
}
#endif

INCLUDE_ASM("online/lobbyman", onBuddySend__8BuddyManP12BuddyApiMsgT);
#ifdef SKIP_ASM
void BuddyMan::onBuddySend(BuddyApiMsgT* msg) {}
#endif

INCLUDE_ASM("online/lobbyman", onReceiveMessage__8BuddyManP12BuddyApiMsgT);
#ifdef SKIP_ASM
// Deletes the first stored message whose sender is name (inline in retail; no name known).
inline void BuddyMan::func_unknownDropMessageFrom(const char* name)
{
    for (unsigned int i = 0; i < mMessages.size(); i++) {
        cPrivateMessage* message = getMessage(i);
        if (message != 0 && strcmp(message->Unknown00, name) == 0) {
            removeMessage(i);
            return;
        }
    }
}

// A message from another player. Unless the sender is blocked: joins the subject and body, formats the time,
// stores the message, drops an older message from the same sender when getMessageCount says there are too many
// (over 30), and posts event 0x109.
// Inline: its only use is the BuddyFunctor address passed to BuddyApiRecv, so retail emits it as a deferred
// inline (bulletin 374), which gives its register allocation.
inline void BuddyMan::onReceiveMessage(BuddyApiMsgT* msg)
{
    char body[0x800];
    char text[0x8D0];
    char user[0x40];
    char time[0x40];
    char type[2];
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
    TagFieldGetString(TagFieldFind(msg->Data, "TYPE"), type, 2, "Not Present");
    TagFieldGetString(TagFieldFind(msg->Data, "USER"), user, 0x40, "Not Present");
    if (!isBlocked(user)) {
        TagFieldGetString(TagFieldFind(msg->Data, "SUBJ"), text, 0x8CF, " ");
        tagFieldGetEscaped(TagFieldFind(msg->Data, "BODY"), body, 0x800, "Not Present");
        strcat(text, body);
        TagFieldGetDate(TagFieldFind(msg->Data, "TIME"), &year, &month, &day, &hour, &minute, &second, 0);
        sprintf(time, "%02d/%02d/%02d, %02d:%02d GMT", month, day, year, hour, minute);
        addMessage(user, text, time);
        if (getMessageCount(user) >= 31) {
            func_unknownDropMessageFrom(user);
        }
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        int event = 0x109;
        lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(event));
    }
}
#endif

INCLUDE_ASM("online/lobbyman", addMessage__8BuddyManPCcN21);
#ifdef SKIP_ASM
// Stores a received message. A sender who isn't a buddy (and isn't blocked) is added as a temporary one first,
// as in addChallenger.
void BuddyMan::addMessage(const char* sender, const char* text, const char* time)
{
    int result;
    if (!isBuddy(sender) && !isBlocked(sender) && !isTemporary(sender)) {
        addRosterEntry(sender, 2, &result, 0);
        if (result == 2) {
            for (int i = 0; i < getRosterCount(); i++) {
                if (isTemporary(i)) {
                    removeTemporary(i);
                    break;
                }
            }
            addRosterEntry(sender, 2, &result, 0);
            int event = 0x108;
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(event));
        }
    }
    const cPrivateMessage* message = new ("cPrivateMessage", 0x20000000, 0) cPrivateMessage(sender, text, time);
    mMessages.push_back(message);
}
#endif

INCLUDE_ASM("online/lobbyman", addToRoster__8BuddyManPCciPi);
#ifdef SKIP_ASM
void BuddyMan::addToRoster(const char* name, int kind, int* result)
{
    tBuddy* buddy = static_cast<tBuddy*>(BuddyApiFind(UnknownC8, name));
    if (buddy == 0) {
        addRosterEntry(name, kind, result, 0);
        if (*result != 0) {
            return;
        }
    } else {
        int flags = buddy->Flags;
        BuddyApiDel(UnknownC8, buddy, BuddyFunctor<&BuddyMan::onBuddyDelete>::invoke, this, 600);
        bool challenged = hasChallenged(name);
        switch (kind) {
        case 0:
            if (!(flags & 4)) {
                addRosterEntry(name, 0, result, buddy);
                if (*result != 0) {
                    if (flags & 0x100000) {
                        int unused;
                        addRosterEntry(name, 2, &unused, buddy);
                    }
                    return;
                }
                if (flags & 0x100000) {
                    challenged = false;
                }
            }
            break;
        case 1:
            if (flags & 0x200) {
                addRosterEntry(name, 2, result, buddy);
                if (*result != 0) {
                    return;
                }
            } else {
                addRosterEntry(name, 1, result, buddy);
                if (*result != 0) {
                    if (challenged) {
                        removeChallenger(name);
                    }
                    return;
                }
            }
            break;
        case 2:
            if (!(flags & 0x100000)) {
                addRosterEntry(name, 2, result, buddy);
                if (*result != 0) {
                    return;
                }
            }
            break;
        }
        if (challenged) {
            removeChallenger(name);
        }
    }
    *result = 0;
}
#endif

INCLUDE_ASM("online/lobbyman", addRosterEntry__8BuddyManPCciPiP6tBuddy);
#ifdef SKIP_ASM
int BuddyMan::addRosterEntry(const char* name, int kind, int* result, tBuddy* existing)
{
    tBuddy record;
    if (strcasecmp(LobbyMan::mLobbyMan->Unknown80, name) == 0) {
        *result = 3;
        return 0;
    }
    int added = 0;
    int addedTemporary = 0;
    if (existing == 0) {
        added = 1;
        addedTemporary = 1;
    } else if (existing->Flags & 0x100000) {
        added = 1;
    } else {
        addedTemporary = 1;
    }
    strcpy(record.Name, name);
    strcpy(record.Unknown40, UnknownEC);
    record.Unknown20[0] = 0;
    switch (kind) {
    case 0:
        if (getBuddyCount() + added > 40) {
            *result = 1;
            return 0;
        }
        record.Flags |= 4;
        break;
    case 1:
        if (getBuddyCount() + added > 40) {
            *result = 1;
            return 0;
        }
        record.Flags |= 0x200;
        break;
    case 2:
        if (getTemporaryCount() + addedTemporary > 10) {
            *result = 2;
            return 0;
        }
        record.Flags |= 0x100000;
        record.Flags |= 0x800000;
        break;
    default:
        break;
    }
    *result = 0;
    return BuddyApiAdd(UnknownC8, &record, BuddyFunctor<&BuddyMan::onBuddyAdd>::invoke, this, 600);
}
#endif

INCLUDE_ASM("online/lobbyman", getBuddyCount__8BuddyMan);
#ifdef SKIP_ASM
// The number of roster entries that aren't temporary buddies.
int BuddyMan::getBuddyCount()
{
    int count = 0;
    for (int i = 0; i < getRosterCount(); i++) {
        if (!isTemporary(i)) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("online/lobbyman", getTemporaryCount__8BuddyMan);
#ifdef SKIP_ASM
// The number of temporary buddies.
int BuddyMan::getTemporaryCount()
{
    int count = 0;
    for (int i = 0; i < getRosterCount(); i++) {
        if (isTemporary(i)) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("online/lobbyman", isBuddy__8BuddyManPCc);
#ifdef SKIP_ASM
bool BuddyMan::isBuddy(const char* name)
{
    return isBuddy(findBuddy(name));
}
#endif

INCLUDE_ASM("online/lobbyman", isBuddy__8BuddyMani);
#ifdef SKIP_ASM
bool BuddyMan::isBuddy(int index)
{
    return getBuddy(index) != 0;
}
#endif

INCLUDE_ASM("online/lobbyman", isBlocked__8BuddyManPCc);
#ifdef SKIP_ASM
bool BuddyMan::isBlocked(const char* name)
{
    return isBlocked(findBuddy(name));
}
#endif

INCLUDE_ASM("online/lobbyman", isBlocked__8BuddyMani);
#ifdef SKIP_ASM
bool BuddyMan::isBlocked(int index)
{
    return getBlocked(index) != 0;
}
#endif

INCLUDE_ASM("online/lobbyman", isTemporary__8BuddyMani);
#ifdef SKIP_ASM
int BuddyMan::isTemporary(int index)
{
    tBuddy* buddy = getRosterEntry(index);
    if (buddy) {
        return (buddy->Flags >> 20) & 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("online/lobbyman", isTemporary__8BuddyManPCc);
#ifdef SKIP_ASM
int BuddyMan::isTemporary(const char* name)
{
    return isTemporary(findBuddy(name));
}
#endif

INCLUDE_ASM("online/lobbyman", findBuddy__8BuddyManPCc);
#ifdef SKIP_ASM
int BuddyMan::findBuddy(const char* name)
{
    int count = getRosterCount();
    for (int i = 0; i < count; i++) {
        tBuddy* buddy = getRosterEntry(i);
        if (buddy && strcmp(buddy->Name, name) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("online/lobbyman", findBuddy__8BuddyManPC9cBXString);
#ifdef SKIP_ASM
int BuddyMan::findBuddy(const cBXString* name)
{
    if (name == 0) {
        return -1;
    }
    int count = getRosterCount();
    for (int i = 0; i < count; i++) {
        tBuddy* buddy = getRosterEntry(i);
        if (buddy && strcasecmp(*name, buddy->Name) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("online/lobbyman", getRosterCount__8BuddyMan);
#ifdef SKIP_ASM
int BuddyMan::getRosterCount()
{
    if (UnknownCC == 0) {
        return 0;
    }
    return DispListCount(UnknownCC);
}
#endif

INCLUDE_ASM("online/lobbyman", getRosterEntry__8BuddyMani);
#ifdef SKIP_ASM
tBuddy* BuddyMan::getRosterEntry(int index)
{
    if (index < 0 || getRosterCount() < index) {
        return 0;
    }
    return static_cast<tBuddy*>(DispListIndex(UnknownCC, index));
}
#endif

INCLUDE_ASM("online/lobbyman", getBuddy__8BuddyMani);
#ifdef SKIP_ASM
tBuddy* BuddyMan::getBuddy(int index)
{
    tBuddy* buddy = getRosterEntry(index);
    if (buddy && (buddy->Flags & 4)) {
        return buddy;
    }
    return 0;
}
#endif

INCLUDE_ASM("online/lobbyman", getBlocked__8BuddyMani);
#ifdef SKIP_ASM
tBuddy* BuddyMan::getBlocked(int index)
{
    tBuddy* buddy = getRosterEntry(index);
    if (buddy && (buddy->Flags & 0x200)) {
        return buddy;
    }
    return 0;
}
#endif

INCLUDE_ASM("online/lobbyman", sendMessage__8BuddyManPCcT1);
#ifdef SKIP_ASM
void BuddyMan::sendMessage(const char* player, const char* message)
{
    char request[0x1000];
    request[0] = 0;
    TagFieldSetString(request, sizeof(request), "TYPE", "C");
    TagFieldSetString(request, sizeof(request), "SUBJ", "");
    TagFieldSetString(request, sizeof(request), "USER", player);
    tagFieldSetEscaped(request, sizeof(request), "BODY", message);
    TagFieldSetNumber(request, sizeof(request), "SECS", UnknownA4);
    BuddyApiSend(UnknownC8, request, BuddyFunctor<&BuddyMan::onBuddySend>::invoke, this, UnknownA4);
}
#endif

INCLUDE_ASM("online/lobbyman", setPresence__8BuddyManiiPCcN23);
#ifdef SKIP_ASM
void BuddyMan::setPresence(int state, int detail, const char* text0, const char* text1, const char* text2)
{
    if (UnknownC8) {
        char fields[0x50];
        fields[0] = 0;
        TagFieldSetString(fields, sizeof(fields), "S", UnknownEC);
        TagFieldSetNumber(fields, sizeof(fields), "SSXID", 3);
        TagFieldSetNumber(fields, sizeof(fields), "LOCID", detail);
        if (text0) {
            TagFieldSetString(fields, sizeof(fields), "SZ1", text0);
            if (text1) {
                TagFieldSetString(fields, sizeof(fields), "SZ2", text1);
                if (text2) {
                    TagFieldSetString(fields, sizeof(fields), "SZ3", text2);
                }
            }
        }
        BuddyApiPresInit(UnknownC8);
        BuddyApiPresSame(UnknownC8, fields);
        BuddyApiPresDiff(UnknownC8, "is playing SSX 3", D_004A2F18);
        const char* resource = UnknownEC;
        BuddyApiPresSend(UnknownC8, resource, getPresenceState(state), 2000);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", getPresenceState__8BuddyMani);
#ifdef SKIP_ASM
int BuddyMan::getPresenceState(int kind)
{
    if (UnknownC8 == 0) {
        return -1;
    }
    switch (kind) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    }
    return -1;
}
#endif

INCLUDE_ASM("online/lobbyman", getMessageCount__8BuddyMan);
#ifdef SKIP_ASM
int BuddyMan::getMessageCount()
{
    return mMessages.size();
}
#endif

INCLUDE_ASM("online/lobbyman", getMessageCount__8BuddyMani);
#ifdef SKIP_ASM
// The number of messages from the buddy at index, or -1.
int BuddyMan::getMessageCount(int index)
{
    tBuddy* buddy = getRosterEntry(index);
    if (buddy == 0) {
        return -1;
    }
    int count = 0;
    for (unsigned int i = 0; i < mMessages.size(); i++) {
        cPrivateMessage* message = getMessage(i);
        if (message && strcmp(message->Unknown00, buddy->Name) == 0) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("online/lobbyman", getMessageCount__8BuddyManPCc);
#ifdef SKIP_ASM
int BuddyMan::getMessageCount(const char* name)
{
    return getMessageCount(findBuddy(name));
}
#endif

INCLUDE_ASM("online/lobbyman", hasMessageFrom__8BuddyManPCc);
#ifdef SKIP_ASM
bool BuddyMan::hasMessageFrom(const char* name)
{
    for (const cPrivateMessage** it = mMessages.begin(); it != mMessages.end(); it++) {
        if (strcmp((*it)->Unknown00, name) == 0) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("online/lobbyman", hasMessageFrom__8BuddyManRC9cBXString);
#ifdef SKIP_ASM
// Unnamed and uncalled: true when there is a message. It compares the first sender with name but ignores the
// result.
bool BuddyMan::hasMessageFrom(const cBXString& name)
{
    for (const cPrivateMessage** it = mMessages.begin(); it != mMessages.end(); it++) {
        strcmp((*it)->Unknown00, name);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("online/lobbyman", addChallenger__8BuddyManPCciiibN25iT5T1iiii);
#ifdef SKIP_ASM
// Takes a challenge from another player (not from ourselves). An earlier challenge from the same player is
// dropped first. A challenger who isn't a buddy is added as a temporary one (when that list is full, a
// temporary buddy is removed to make room and event 0x108 posted); a buddy for whom isBlocked is set is
// ignored. Then the challenge is stored and event 0xEC posted.
void BuddyMan::addChallenger(const char* player, int value0, int value1, int value2, bool flag3, bool flag4,
                             bool flag5, int value6, bool flag7, const char* text, int value8, int value9,
                             int value10, int value11)
{
    if (strcasecmp(LobbyMan::mLobbyMan->Unknown80, player) == 0) {
        return;
    }
    while (hasChallenged(player)) {
        removeChallenger(player);
    }
    int result;
    int index = findBuddy(player);
    if (index < 0) {
        addRosterEntry(player, 2, &result, 0);
        if (result == 2) {
            for (int i = 0; i < getRosterCount(); i++) {
                if (isTemporary(i)) {
                    removeTemporary(i);
                    break;
                }
            }
            addRosterEntry(player, 2, &result, 0);
            int event = 0x108;
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(event));
        }
    } else if (isBlocked(index)) {
        return;
    }
    cChallenger* challenger = new ("cChallenger", 0x20000000, 0) cChallenger(player, text);
    challenger->Location = value0;
    challenger->GameMode = value1;
    challenger->GameEvent = value2;
    challenger->Ranked = flag3;
    challenger->Unknown18 = flag4;
    challenger->Unknown1C = flag5;
    challenger->NumberAI = value6;
    challenger->Unknown24 = flag7;
    challenger->Stats.Wins = value8;
    challenger->Stats.NumGames = value9;
    challenger->Stats.Disconnects = value10;
    challenger->Stats.Rank = value11;
    const cChallenger* entry = challenger;
    mChallengers.push_back(entry);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xEC));
}
#endif

INCLUDE_ASM("online/lobbyman", findChallenger__8BuddyManPCc);
#ifdef SKIP_ASM
int BuddyMan::findChallenger(const char* player)
{
    for (unsigned int i = 0; i < mChallengers.size(); i++) {
        const cChallenger* challenger = mChallengers[i];
        if (challenger && strcasecmp(challenger->Unknown00, player) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("online/lobbyman", removeTemporary__8BuddyMani);
#ifdef SKIP_ASM
// Removes the temporary buddy at index, with their messages and challenge.
void BuddyMan::removeTemporary(int index)
{
    if (isTemporary(index)) {
        tBuddy* buddy = getRosterEntry(index);
        if (buddy) {
            cBXString name(buddy->Name);
            BuddyApiDel(UnknownC8, buddy, BuddyFunctor<&BuddyMan::onBuddyDelete>::invoke, this, 600);
            if (hasMessageFrom((const char*)name)) {
                for (int i = getMessageCount() - 1; i >= 0; i--) {
                    cPrivateMessage* message = getMessage(i);
                    if (message && strcasecmp(message->Unknown00, name) == 0) {
                        removeMessage(i);
                    }
                }
            }
            if (hasChallenged((const char*)name)) {
                LobbyMan::mLobbyMan->declineChallenge(name);
                int challenge = findChallenger(name);
                mChallengers.erase(mChallengers.begin() + challenge);
            }
        }
    }
}
#endif

INCLUDE_ASM("online/lobbyman", removeChallenger__8BuddyManPCc);
#ifdef SKIP_ASM
void BuddyMan::removeChallenger(const char* player)
{
    int index = findChallenger(player);
    if (index >= 0) {
        LobbyMan::mLobbyMan->declineChallenge(player);
        const cChallenger** it = mChallengers.begin() + index;
        const cChallenger* challenger = *it;
        mChallengers.erase(it);
        delete challenger;
        if (isTemporary(player) && !hasMessageFrom(player)) {
            tBuddy* buddy = getRosterEntry(findBuddy(player));
            if (buddy) {
                BuddyApiDel(UnknownC8, buddy, BuddyFunctor<&BuddyMan::onBuddyDelete>::invoke, this, 600);
            }
        }
    }
}
#endif

INCLUDE_ASM("online/lobbyman", hasChallenged__8BuddyManPCc);
#ifdef SKIP_ASM
bool BuddyMan::hasChallenged(const char* name)
{
    if (mChallengers.size() == 0) {
        return false;
    }
    for (const cChallenger** it = mChallengers.begin(); it != mChallengers.end(); it++) {
        const cChallenger* challenger = *it;
        cBXString unused(name);
        if (strcmp(challenger->Unknown00, name) == 0) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("online/lobbyman", hasChallenged__8BuddyManRC9cBXString);
#ifdef SKIP_ASM
// Unnamed and uncalled: true when this player has challenged (hasChallenged with a cBXString).
bool BuddyMan::hasChallenged(const cBXString& name)
{
    if (mChallengers.size() == 0) {
        return false;
    }
    for (const cChallenger** it = mChallengers.begin(); it != mChallengers.end(); it++) {
        if (strcmp((*it)->Unknown00, name) == 0) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("online/lobbyman", getChallenger__8BuddyManPCc);
#ifdef SKIP_ASM
cChallenger* BuddyMan::getChallenger(const char* player)
{
    if (mChallengers.size() == 0) {
        return 0;
    }
    for (const cChallenger** it = mChallengers.begin(); it != mChallengers.end(); it++) {
        const cChallenger* challenger = *it;
        if (strcmp(challenger->Unknown00, player) == 0) {
            return const_cast<cChallenger*>(challenger);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("online/lobbyman", getChallengerName__8BuddyMani);
#ifdef SKIP_ASM
const cBXString* BuddyMan::getChallengerName(int index)
{
    if (static_cast<unsigned int>(index) >= mChallengers.size()) {
        return 0;
    }
    return &mChallengers[index]->Unknown00;
}
#endif

INCLUDE_ASM("online/lobbyman", func_00263338__8BuddyMani);
#ifdef SKIP_ASM
int BuddyMan::func_00263338(int index)
{
    if (index < 0 || getRosterCount() < index) {
        return 0;
    }
    tBuddy* buddy = getRosterEntry(index);
    if (buddy == 0) {
        return 0;
    }
    int result = 0;
    if ((buddy->UnknownA7 & 1) || (buddy->Flags & 0x100000)) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("online/lobbyman", func_002633C8__8BuddyManPCc);
#ifdef SKIP_ASM
int BuddyMan::func_002633C8(const char* name)
{
    return func_00263338(findBuddy(name));
}
#endif

INCLUDE_ASM("online/lobbyman", isUsingSameResource__8BuddyMani);
#ifdef SKIP_ASM
bool BuddyMan::isUsingSameResource(int index)
{
    char text[0x10];
    if (index < 0 || getRosterCount() < index) {
        return false;
    }
    tBuddy* buddy = getRosterEntry(index);
    if (buddy == 0) {
        return false;
    }
    TagFieldGetString(TagFieldFind(buddy->Unknown54, "S"), text, sizeof(text), "");
    return strcmp(UnknownEC, text) == 0;
}
#endif

INCLUDE_ASM("online/lobbyman", isUsingSameResource__8BuddyManPCc);
#ifdef SKIP_ASM
bool BuddyMan::isUsingSameResource(const char* name)
{
    return isUsingSameResource(findBuddy(name));
}
#endif

INCLUDE_ASM("online/lobbyman", compareBuddyNames__FPvN30);
#ifdef SKIP_ASM
int compareBuddyNames(void* ref, void* arg, void* reca, void* recb)
{
    const char* a = static_cast<char*>(reca);
    const char* b = static_cast<char*>(recb);
    if (a == 0) {
        return b != 0;
    }
    if (b == 0) {
        return -1;
    }
    return strcasecmp(a, b);
}
#endif

INCLUDE_ASM("online/lobbyman", removeMessage__8BuddyManPC15cPrivateMessage);
#ifdef SKIP_ASM
// Unnamed and uncalled: removes and deletes the message. The search starts at end() itself, one past the last.
void BuddyMan::removeMessage(const cPrivateMessage* message)
{
    for (const cPrivateMessage** it = mMessages.end(); it != mMessages.begin(); it--) {
        const cPrivateMessage* entry = *it;
        if (entry == message) {
            mMessages.erase(it);
            delete entry;
            return;
        }
    }
}
#endif

INCLUDE_ASM("online/lobbyman", removeMessage__8BuddyMani);
#ifdef SKIP_ASM
void BuddyMan::removeMessage(int index)
{
    const cPrivateMessage** it = mMessages.begin() + index;
    const cPrivateMessage* message = *it;
    mMessages.erase(it);
    delete message;
}
#endif

INCLUDE_ASM("online/lobbyman", getMessage__8BuddyMani);
#ifdef SKIP_ASM
cPrivateMessage* BuddyMan::getMessage(int index)
{
    if (static_cast<unsigned int>(index) >= mMessages.size()) {
        return 0;
    }
    return const_cast<cPrivateMessage*>(mMessages[index]);
}
#endif

INCLUDE_ASM("online/lobbyman", __8cConnMan);
#ifdef SKIP_ASM
cConnMan::cConnMan() : Unknown0(0) {}
#endif

INCLUDE_ASM("online/lobbyman", _$_8cConnMan);
#ifdef SKIP_ASM
cConnMan::~cConnMan() {}
#endif

INCLUDE_ASM("online/lobbyman", connect__8cConnMani);
#ifdef SKIP_ASM
void cConnMan::connect(int netConn)
{
    cCommSystem::mCommSystem->netConnConnect(netConn);
    float timeout;
    if (cCommSystem::mCommSystem->mBroadBand) {
        timeout = kLobbyTimeoutBroadband;
    } else {
        timeout = kLobbyTimeoutDefault;
    }
    Unknown4 = timeout;
    Unknown0 = 1;
}
#endif

INCLUDE_ASM("online/lobbyman", disconnect__8cConnMani);
#ifdef SKIP_ASM
void cConnMan::disconnect(int error)
{
    BuddyMan::func_unknownInstance()->disconnect();
    LobbyMan::mLobbyMan->disconnect();
    bool idle = cCommSystem::mCommSystem->mNetConnState == 1;
    if (!idle) {
        cCommSystem::mCommSystem->netConnDisconnect();
        if (error) {
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            lobby->mEvents.push_back(new ("NetErrorEvent", 0x20000000, 0) online::NetErrorEvent(error));
        }
        Unknown0 = 0;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", update__8cConnMan);
#ifdef SKIP_ASM
// Updates the connection manager once per front-end frame (cConnMan_update in the DevvyDont decomp; name kept
// func_). Connecting: a connected network posts a NetEvent of type 261 and moves to 2, a failed one disconnects with
// its error, otherwise the timeout counts down by the frame time and disconnects once it has run out. Connected: a
// failed network disconnects with its error.
static inline bool isNetState(int state)
{
    return cCommSystem::mCommSystem->mNetConnState == state;
}

void cConnMan::update()
{
    switch (Unknown0) {
    case 0:
        break;
    case 1:
        if (isNetState(5)) {
            Unknown0 = 2;
            LobbyMan* lobbyMan = LobbyMan::mLobbyMan;
            lobbyMan->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(261));
        } else if (isNetState(6)) {
            disconnect(cCommSystem::mCommSystem->mNetConnError);
        } else {
            int expired = Unknown4 < 0.0f;
            if (expired) {
                disconnect(0x2D3F3F3F);
            } else {
                Unknown4 -= SSXApp->TimerPeriod;
            }
        }
        break;
    case 2:
        if (isNetState(6)) {
            disconnect(cCommSystem::mCommSystem->mNetConnError);
        }
        break;
    }
}
#endif

INCLUDE_ASM("online/lobbyman", __12cGameConnMan);
#ifdef SKIP_ASM
cGameConnMan::cGameConnMan()
{
    Unknown0 = 0;
}
#endif

INCLUDE_ASM("online/lobbyman", _$_12cGameConnMan);
#ifdef SKIP_ASM
cGameConnMan::~cGameConnMan() {}
#endif

INCLUDE_ASM("online/lobbyman", openRaceConnection__FPvibii);
#ifdef SKIP_ASM
// Sets up a two-player online race and opens the peer-to-peer channel to the opponent: two humans, player 0 on the given
// controller and player 1 on 0, the network options (network game, latency 1/60, port 3658, host flag), the channel to
// the dotted address and the voice chat when it is on. Ends with the race timeout and state 1.
void openRaceConnection(void* object, int address, bool isHost, int controllerId, int cancelFlag)
{
    cGameConnMan* self = static_cast<cGameConnMan*>(object);
    char host[256];
    self->Unknown0C = cancelFlag;
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    race->setNumberHumans(2);
    race->submit();
    player->setPlayerCtrlID(0, controllerId);
    player->setPlayerCtrlID(1, 0);
    player->submit();
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    cBENetworkInterface::networkOpt.bIsNetworkGame = true;
    cBENetworkInterface::networkOpt.fLatency = kNetworkLatency;
    cBENetworkInterface::networkOpt.iPort = 3658;
    cBENetworkInterface::networkOpt.bIsHost = isHost;
    network->submit();
    network->submit();
    self->Unknown08 = isHost;
    unsigned int ip = address;
    sprintf(host, "%d.%d.%d.%d", ip >> 24, (ip >> 16) & 0xFF, (ip >> 8) & 0xFF, ip & 0xFF);
    self->Unknown04 = cCommSystem::mCommSystem->openDSockChannel(host, cBENetworkInterface::networkOpt.iPort, isHost);
    if (static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))->getUseVOIP()) {
        voipStart(VoipMan, ip);
        voipStartSession(VoipMan);
    }
    self->Unknown10 = kRaceConnectTimeout;
    self->Unknown0 = 1;
}
#endif

INCLUDE_ASM("online/lobbyman", closeRaceConnection__FPvi);
#ifdef SKIP_ASM
// Shuts the game connection down: closes its channel and the voice chat, destroys the setup manager, leaves the
// lobby game and posts an event for the reason (1: 268, 0: 274, otherwise none; callers pass 2).
void closeRaceConnection(void* object, int reason)
{
    cGameConnMan* self = static_cast<cGameConnMan*>(object);
    if (self->Unknown0 != 0 && cCommSystem::mCommSystem->isChannelOpen(self->Unknown04) != 0) {
        cCommSystem::mCommSystem->closeChannel(self->Unknown04);
        voipStopSession(VoipMan);
        voipStop(VoipMan);
    }
    if (cSetupMan::mSetupMan != 0) {
        cSetupMan::destroy();
    }
    LobbyMan::mLobbyMan->withdrawChallenge(0);
    self->Unknown0 = 0;
    if (reason == 1) {
        LobbyMan* lobbyMan = LobbyMan::mLobbyMan;
        lobbyMan->postEvent(268);
    } else if (reason == 0) {
        LobbyMan* lobbyMan = LobbyMan::mLobbyMan;
        lobbyMan->postEvent(274);
    }
}
#endif

INCLUDE_ASM("online/lobbyman", update__12cGameConnMan);
#ifdef SKIP_ASM
// Runs the race connection each front-end frame (cRealFE::update). State 1 waits for the channel: then it shuts down
// (reason 1) when cancelled, or creates the setup manager, sends this player's rank and goes to state 2; a channel
// error or the timeout shuts it down (reason 0). State 2 runs the setup manager: a channel error posts event 0x113
// (unless setup failed, state 11) and shuts down (reason 2); setup state 11 shuts down, and state 13 starts the race:
// the lobby disconnects, the front end will restart at state 0x34, the buddy presence shows the race, player 0 takes
// the chosen character, a new cGameComm is made on the channel and the pre-game load screen comes next.
void cGameConnMan::update()
{
    switch (Unknown0) {
    case 0:
        break;
    case 1:
        if (cCommSystem::mCommSystem->isChannelConnected(Unknown04)) {
            if (Unknown0C) {
                closeRaceConnection(this, 1);
                return;
            }
            cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
            cSetupMan::construct(Unknown04, Unknown08, network->getIsRankedGame());
            cSetupMan::mSetupMan->sendRank(LobbyMan::mLobbyMan->Unknown88.Unknown04.Str);
            Unknown0 = 2;
        } else if (cCommSystem::mCommSystem->getError(Unknown04) || func_unknownTimedOut()) {
            closeRaceConnection(this, 0);
            return;
        } else {
            Unknown10 -= SSXApp->TimerPeriod;
        }
        break;
    case 2:
        if (cCommSystem::mCommSystem->getError(Unknown04)) {
            int failed = cSetupMan::mSetupMan->mState == 11;
            if (!failed) {
                LobbyMan* lobbyMan = LobbyMan::mLobbyMan;
                lobbyMan->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0x113));
            }
            closeRaceConnection(this, 2);
            return;
        }
        cSetupMan::mSetupMan->update();
        int start = 0;
        int state = cSetupMan::mSetupMan->mState;
        if (state == 13) {
            start = 1;
        } else if (state == 11) {
            closeRaceConnection(this, 2);
        }
        if (start) {
            cSetupMan::destroy();
            LobbyMan::mLobbyMan->disconnect();
            cRealFE::setStartState(0x34);
            BuddyMan::func_unknownInstance()->setPresence(1, 9, LobbyMan::mLobbyMan->Unknown98.Str, 0, 0);
            cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
            cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(SSXApp->BE->getInterface(kInt_Newplayer));
            player->setRiderCharID(0, network->getMyCharacterID());
            player->submit();
            network->backupCharProfile(0);
            if (cGameComm::mGameComm) {
                cGameComm::destroy();
            }
            cGameComm::construct(Unknown04, Unknown08);
            SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
            Unknown0 = 0;
        }
        break;
    }
}
#endif

INCLUDE_RODATA("online/lobbyman", D_00480610);

INCLUDE_RODATA("online/lobbyman", D_00480620);

INCLUDE_RODATA("online/lobbyman", D_00480660);

INCLUDE_RODATA("online/lobbyman", D_00480670);

INCLUDE_RODATA("online/lobbyman", D_00480680);

INCLUDE_RODATA("online/lobbyman", D_004807D8);

INCLUDE_RODATA("online/lobbyman", D_004807E8);

INCLUDE_RODATA("online/lobbyman", D_004807F8);

INCLUDE_RODATA("online/lobbyman", D_00480808);

INCLUDE_RODATA("online/lobbyman", D_00480818);

INCLUDE_RODATA("online/lobbyman", D_00480828);

INCLUDE_RODATA("online/lobbyman", D_00480838);

INCLUDE_RODATA("online/lobbyman", D_00480848);

INCLUDE_RODATA("online/lobbyman", D_00480870);

INCLUDE_RODATA("online/lobbyman", D_00480880);

INCLUDE_RODATA("online/lobbyman", D_00480890);

INCLUDE_RODATA("online/lobbyman", D_004808A0);

INCLUDE_RODATA("online/lobbyman", D_004808B0);

INCLUDE_RODATA("online/lobbyman", D_004808C0);

INCLUDE_RODATA("online/lobbyman", D_004808D0);

INCLUDE_RODATA("online/lobbyman", D_004808E0);

INCLUDE_RODATA("online/lobbyman", D_00480910);

INCLUDE_RODATA("online/lobbyman", D_00480920);

INCLUDE_RODATA("online/lobbyman", D_00480930);

INCLUDE_RODATA("online/lobbyman", D_00480940);

INCLUDE_RODATA("online/lobbyman", D_00480950);

INCLUDE_RODATA("online/lobbyman", D_00480960);

INCLUDE_RODATA("online/lobbyman", D_00480970);

INCLUDE_RODATA("online/lobbyman", D_00480980);

INCLUDE_RODATA("online/lobbyman", D_00480990);

INCLUDE_RODATA("online/lobbyman", D_004809A0);

INCLUDE_RODATA("online/lobbyman", D_004809B0);

INCLUDE_RODATA("online/lobbyman", D_004809C0);

INCLUDE_RODATA("online/lobbyman", D_004809D0);

INCLUDE_RODATA("online/lobbyman", D_004809E0);

INCLUDE_RODATA("online/lobbyman", D_004809F0);

INCLUDE_RODATA("online/lobbyman", D_00480A00);

INCLUDE_RODATA("online/lobbyman", D_00480A10);

INCLUDE_RODATA("online/lobbyman", D_00480A20);

INCLUDE_RODATA("online/lobbyman", D_00480A30);

INCLUDE_RODATA("online/lobbyman", D_00480A40);

INCLUDE_RODATA("online/lobbyman", D_00480A50);

INCLUDE_RODATA("online/lobbyman", D_00480A60);

INCLUDE_RODATA("online/lobbyman", D_00480A70);

INCLUDE_RODATA("online/lobbyman", D_00480A80);

INCLUDE_RODATA("online/lobbyman", D_00480A90);

INCLUDE_RODATA("online/lobbyman", D_00480AA0);

INCLUDE_RODATA("online/lobbyman", D_00480AB0);

INCLUDE_RODATA("online/lobbyman", D_00480AC0);

INCLUDE_RODATA("online/lobbyman", D_00480AD0);

INCLUDE_RODATA("online/lobbyman", D_00480AE0);

INCLUDE_RODATA("online/lobbyman", D_00480AF0);

INCLUDE_RODATA("online/lobbyman", D_00480B00);

INCLUDE_RODATA("online/lobbyman", D_00480B10);

INCLUDE_RODATA("online/lobbyman", D_00480B20);

INCLUDE_RODATA("online/lobbyman", D_00480B30);

INCLUDE_RODATA("online/lobbyman", D_00480B40);

INCLUDE_RODATA("online/lobbyman", D_00480B50);

INCLUDE_RODATA("online/lobbyman", D_00480B60);

INCLUDE_RODATA("online/lobbyman", D_00480B70);

INCLUDE_RODATA("online/lobbyman", D_00480B80);

INCLUDE_RODATA("online/lobbyman", D_00480B90);

INCLUDE_RODATA("online/lobbyman", D_00480BA0);

INCLUDE_RODATA("online/lobbyman", D_00480BB0);

INCLUDE_RODATA("online/lobbyman", D_00480BC0);

INCLUDE_RODATA("online/lobbyman", D_00480BD0);

INCLUDE_RODATA("online/lobbyman", D_00480BE0);

INCLUDE_RODATA("online/lobbyman", D_00480BF0);

INCLUDE_RODATA("online/lobbyman", D_00480C00);

INCLUDE_RODATA("online/lobbyman", D_00480C10);

INCLUDE_RODATA("online/lobbyman", D_00480C20);

INCLUDE_RODATA("online/lobbyman", D_00480C30);

INCLUDE_RODATA("online/lobbyman", D_00480C40);

INCLUDE_RODATA("online/lobbyman", D_00480C50);

INCLUDE_RODATA("online/lobbyman", D_00480C60);

INCLUDE_RODATA("online/lobbyman", D_00480C70);

INCLUDE_RODATA("online/lobbyman", D_00480C80);

INCLUDE_RODATA("online/lobbyman", D_00480C90);

INCLUDE_RODATA("online/lobbyman", D_00480CA0);

INCLUDE_RODATA("online/lobbyman", D_00480CB0);

INCLUDE_RODATA("online/lobbyman", D_00480CC0);

INCLUDE_RODATA("online/lobbyman", D_00480CD0);

INCLUDE_RODATA("online/lobbyman", D_00480CE0);

INCLUDE_RODATA("online/lobbyman", D_00480CF0);

INCLUDE_RODATA("online/lobbyman", D_00480D00);

INCLUDE_RODATA("online/lobbyman", D_00480D10);

INCLUDE_RODATA("online/lobbyman", D_00480D20);

INCLUDE_RODATA("online/lobbyman", D_00480D30);

INCLUDE_RODATA("online/lobbyman", D_00480D40);

INCLUDE_RODATA("online/lobbyman", D_00480D50);

INCLUDE_RODATA("online/lobbyman", D_00480D60);

INCLUDE_RODATA("online/lobbyman", D_00480D70);

INCLUDE_RODATA("online/lobbyman", D_00480D80);

INCLUDE_RODATA("online/lobbyman", D_00480D90);

INCLUDE_RODATA("online/lobbyman", D_00480DA0);

INCLUDE_RODATA("online/lobbyman", D_00480DB0);

INCLUDE_RODATA("online/lobbyman", D_00480DC0);

INCLUDE_RODATA("online/lobbyman", D_00480DD0);

INCLUDE_RODATA("online/lobbyman", D_00480DE0);

INCLUDE_RODATA("online/lobbyman", D_00480DF0);

INCLUDE_RODATA("online/lobbyman", D_00480E00);

INCLUDE_RODATA("online/lobbyman", D_00480E10);

INCLUDE_RODATA("online/lobbyman", D_00480E20);

INCLUDE_RODATA("online/lobbyman", D_00480E48);

INCLUDE_RODATA("online/lobbyman", D_00480E58);

INCLUDE_RODATA("online/lobbyman", D_00480E68);

INCLUDE_RODATA("online/lobbyman", D_00480E78);

INCLUDE_RODATA("online/lobbyman", D_00480E98);

INCLUDE_RODATA("online/lobbyman", D_00480EA8);

INCLUDE_RODATA("online/lobbyman", D_00480EC0);

INCLUDE_RODATA("online/lobbyman", D_00480ED0);

INCLUDE_RODATA("online/lobbyman", D_00480EE0);

INCLUDE_RODATA("online/lobbyman", D_00480EF0);

