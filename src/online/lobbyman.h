#ifndef ONLINE_LOBBYMAN_H
#define ONLINE_LOBBYMAN_H

#pragma interface

#include "common.h"
#include "dirtysock/lobbyapi.h"
#include "dirtysock/displist.h"
#include "netgameutil.h"
#include "bx/bxstring.h"
#include "bx/bxlist.h"
#include "bx/bxvector.h"
#include "online/event.h"

struct BuddyApiMsgT;
struct BuddyApiRefT;

// A message from another player (allocation tag "cPrivateMessage", July 17 name). Its first string is the
// sender; only what decompiled code uses is declared.
class cPrivateMessage {
public:
    cPrivateMessage(const char* sender, const char* text, const char* time)
        : Unknown00(sender), Unknown04(text), Unknown08(time)
    {
    }
    /* 0x0 */ cBXString Unknown00; // the sender
    /* 0x4 */ cBXString Unknown04;
    /* 0x8 */ cBXString Unknown08;
    virtual ~cPrivateMessage(); // vtable pointer at 0xC
};

class cChallenger;

// An entry of the buddy roster's display list (DirtySock's roster record; only what is read is declared).
struct tUnknownBuddy {
    /* 0x00 */ char Name[0x20];
    /* 0x20 */ char Unknown20[0x20]; // text; emptied in a new record
    /* 0x40 */ char Unknown40[0x14]; // text; a new record gets BuddyMan's UnknownEC
    /* 0x54 */ char Unknown54[0x50]; // tag fields; its "S" field is compared with BuddyMan's UnknownEC
    /* 0xA4 */ char UnknownA4[0x3];
    /* 0xA7 */ unsigned char UnknownA7; // bit 0 is read by func_00263338
    // Bit 2 (4): a buddy; bit 9 (0x200): blocked; bits 20 and 23 (0x900000): a temporary buddy.
    /* 0xA8 */ int Flags;
    /* 0xAC */ char UnknownAC[0x14]; // the size (0xC0) is from func_002620D8's frame
};

// The buddy list (names from the July 17 prototype). Only the methods used by decompiled code are declared.
class BuddyMan {
public:
    // The instance (the July 17 prototype asserts "!mBuddyMan" before creating it).
    static BuddyMan* mBuddyMan;

    // Members found by their callers passing the instance or their own this (argument types provisional, from
    // the registers read).
    void func_00261530();
    void func_002610D0(); // unnamed; onrosterupdate calls it when the first roster has arrived
    int func_002628C0(int kind); // unnamed; kind (0 to 3) when the buddy API exists, otherwise -1
    // Unnamed: stores a received message (sender, text, time text).
    void func_00261CD0(const char* sender, const char* text, const char* time);
    int func_00262A08(const char* name); // unnamed; onReceiveMessage compares the result with 31
    int func_00262950(int index);        // unnamed; func_00262A08 for the buddy at index
    void func_00261070();
    void func_00261490();
    // The challenge received from the named player, or null.
    cChallenger* func_00263270(const char* player);
    int func_002633C8(const char* name);  // func_00263338 of the buddy with this name
    bool func_00263490(const char* name); // func_002633F8 of the buddy with this name
    bool func_unknownIsConnecting() const { return UnknownD8 == 1; } // inline in retail; no name known
    // The constructor is inline in func_00260F80; the destructor is out of line at 0x2689B8.
    ~BuddyMan(); // defined in inline/lobbyman_268890 (BuddyMan::func_00261008 calls it out of line)
    BuddyMan()
        : Unknown40(-1), UnknownA4(86400), UnknownC8(0), UnknownCC(0), UnknownD0(0), UnknownD8(0), UnknownDC(0),
          UnknownE0(0), UnknownE4(0), UnknownE8(0)
    {
    }
    // Creates the instance (allocation tag "BuddyMan", 0xF0 bytes) and stores it in BuddyMan::mBuddyMan; the constructor is
    // inline (unnamed).
    static void func_00260F80();
    // Shuts down and deletes the instance (BuddyMan::mBuddyMan), then clears it (unnamed).
    static void func_00261008();
    // The instance, made and reconnected when needed (inline in retail; no name known).
    static BuddyMan* func_unknownInstance();
    long func_00261460(); // 64-bit result (retail builds it in a 64-bit register); // nonzero 0xC8 and 0xE0 with 0xD8 not 1 (unnamed)
    // Unnamed: connects to the buddy server the lobby named (onRanklistRetrieved passes the server, port, room
    // name, an account text and the resource name).
    void func_00261248(const char* server, int port, const char* unknown3, const char* unknown4, const char* resource);
    void func_002613C8(); // unnamed
    void func_002614E8(const char* resource); // unnamed; creates the buddy API and sets its message callback
    void func_00262690(const char* player, const char* message); // unnamed; sends a message
    void func_00263018(const char* player); // unnamed; drops the player's challenge (and a temporary buddy with no messages)
    int func_00262E20(const char* player);  // unnamed; the index of the player's challenge, or -1
    void func_00261058(); // unnamed; handleEvent calls it before func_00261408 on event 0x115
    void func_00261408(); // unnamed; resets the buddy connection state (func_00262768, func_00261530)
    bool func_00262A38(const char* name); // unnamed; true when name is in the list at 0xAC
    bool func_00262AB0(const cBXString& name); // unnamed and uncalled
    bool func_002631E0(const cBXString& name); // unnamed and uncalled
    void func_00263500(const cPrivateMessage* message); // unnamed and uncalled; removes a message
    // Unnamed: makes the named player a buddy (kind 0), blocked (1; a blocked player becomes a temporary buddy
    // instead) or a temporary buddy (2), replacing the roster record they have. *result is func_002620D8's.
    void func_00261EF8(const char* name, int kind, int* result);
    // Sets the buddy presence (unnamed): two numbers and up to three strings go into a tag field sent to the
    // buddy server when connected. The online screens pass (1, 0) or (0, 1), the chat room (1, 3, room name).
    void func_00262768(int state, int detail, const char* text0, const char* text1, const char* text2);
    // Unnamed (see docs/unnamed_symbols.md). The buddy list is a DirtySock display list.
    int func_00262598();                       // the number of buddies
    tUnknownBuddy* func_002625C8(int index);   // the buddy at index, or 0
    int func_00262400(int index);              // flag bit 20 of the buddy at index (a temporary buddy)
    int func_00262438(const char* name);       // func_00262400 of the buddy with this name
    tUnknownBuddy* func_00262620(int index);   // the buddy at index when its flag 4 is set, or 0
    tUnknownBuddy* func_00262658(int index);   // the buddy at index when its flag 0x200 is set, or 0
    int func_002624F8(const cBXString* name);  // the index of the buddy with this name, or -1
    bool func_00263128(const char* name);      // true when this player has challenged
    bool func_002623B0(const char* name);      // true when this name is blocked
    int func_00262938();                       // the number of messages
    const cBXString* func_00263308(int index); // the name of the challenger at index, or 0
    int func_00263338(int index);              // 1 when the buddy at index has UnknownA7 bit 0 or is temporary
    bool func_002633F8(int index);             // true when the "S" field of the buddy at index is UnknownEC
    int func_00262468(const char* name);       // the index of the buddy with this name, or -1
    cPrivateMessage* func_00263630(int index); // the message at index, or 0
    void func_002635A8(int index);             // deletes the message at index
    bool func_00262360(const char* name); // unnamed; func_00262390 of the buddy with this name
    bool func_00262390(int index);        // unnamed; true when the buddy at index has flag 4
    // Unnamed (see docs/unnamed_symbols.md).
    // Adds the named player to the roster as a buddy (kind 0), a blocked player (1) or a temporary buddy (2).
    // *result: 0 sent, 1 the list is full (40), 2 no room for a temporary buddy (10), 3 the name is our own.
    // existing is the player's current record, or 0.
    int func_002620D8(const char* name, int kind, int* result, tUnknownBuddy* existing);
    int func_00262280(); // unnamed; the number of roster entries that aren't temporary buddies (at most 40)
    int func_002622F0(); // unnamed; the number of temporary buddies (at most 10)
    void func_00262EC0(int index);  // removes the buddy at index when func_00262400 is set for it
    bool func_002623E0(int index);  // true when the buddy at index has flag 0x200 (blocked)
    void func_unknownDropMessageFrom(const char* name); // inline in onReceiveMessage
    // Unnamed: takes a received challenge: the challenger, the twelve numbers of the "challenge" message (four of
    // them as flags) and the message text.
    void func_00262AF0(const char* player, int value0, int value1, int value2, bool flag3, bool flag4, bool flag5,
                       int value6, bool flag7, const char* text, int value8, int value9, int value10, int value11);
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

    /* 0x00 */ char Unknown00[0x40]; // text (func_00261058 empties the three buffers)
    /* 0x40 */ int Unknown40; // -1 until set
    /* 0x44 */ char Unknown44[0x20];
    /* 0x64 */ char Unknown64[0x40];
    /* 0xA4 */ int UnknownA4; // the lobby's BUDDYMSGTIMEOUT value
    // The received messages (func_00262938 counts them). Retail has two copies of this vector's _M_insert_aux:
    // the July 17 name (BXAllocator<cBXString*>) is on the messenger screen's copy, so the allocator type here
    // is a guess that keeps the two symbols apart.
    /* 0xA8 */ vector<const cPrivateMessage*, BXAllocator<cPrivateMessage*> > mMessages;
    // The challenges received, one per challenger.
    /* 0xB8 */ vector<const cChallenger*, BXAllocator<cChallenger*> > mChallengers;
    /* 0xC8 */ BuddyApiRefT* UnknownC8; // the buddy API
    /* 0xCC */ DispListT* UnknownCC;    // the roster's display list
    /* 0xD0 */ int UnknownD0;           // the connection's error: the 'auth' code, or 1
    /* 0xD4 */ float UnknownD4; // 30.0f when connecting
    /* 0xD8 */ int UnknownD8;
    /* 0xDC */ int UnknownDC; // set when the connection fails or closes
    /* 0xE0 */ int UnknownE0;
    /* 0xE4 */ int UnknownE4;
    /* 0xE8 */ int UnknownE8;
    /* 0xEC */ cBXString UnknownEC; // the resource name; copied into each new roster record
};

// One online account's details as the create screens edit them (no source name). Size 0x50.
struct tUnknownNetAccount {
    // Defined in inline/lobbyman_268890, not here: LobbyMan's constructor calls it out of line, and a header body gets
    // inlined there.
    tUnknownNetAccount();

    /* 0x00 */ cBXString Unknown00; // shown in EnterAccountName
    /* 0x04 */ cBXString Unknown04; // shown masked in EnterPassword
    /* 0x08 */ cBXString Unknown08; // shown masked in EnterConfirmPassword
    /* 0x0C */ cBXString Unknown0C; // e-mail
    /* 0x10 */ cBXString Unknown10;
    /* 0x14 */ cBXString Unknown14[4]; // the account names offered in place of a taken one
    /* 0x24 */ int Unknown24;          // how many of them
    /* 0x28 */ int Unknown28; // the LBMonth entry's data
    /* 0x2C */ int Unknown2C; // the LBDay entry's data
    /* 0x30 */ int Unknown30; // the LBYear entry
    /* 0x34 */ int Unknown34; // the LBGender entry's data
    /* 0x38 */ int Unknown38; // LBInformYesNo
    /* 0x3C */ int Unknown3C; // LBShareInfoYesNo
    /* 0x40 */ int Unknown40; // LBLegalYesNo
    /* 0x44 */ int Unknown44; // set when the matching detail has changed
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
};

// The online lobby (names from the July 17 prototype). Only the members and methods used by decompiled code
// are declared.
// The object at SSXApp->[0x7C] + 0xB5ABC and a call on it with a mode (2 on a lobby disconnect). Unnamed; see
// docs/unnamed_symbols.md.
struct tRiderStats;
class cGameConnMan;
cGameConnMan* func_002591D0();
class LobbyMan;
// Unnamed (fe/debugfe): handles each event LobbyMan queues; the debug lobby page sees it first.
void func_0017D260(LobbyMan* lobby, online::Event* event);
void func_00263BA8(void* object, int mode);
// Unnamed: reads a tag field's text into buffer (see docs/unnamed_symbols.md).
void func_00259310(const char* field, char* buffer, int length, const char* defval);
void func_00259098(void* object, int unknown1, int unknown2); // unnamed; onplaymsg passes LobbyMan's UnknownA4 and 0

// A player's lobby record (no source name). Size 0x14.
struct tUnknownPlayerStats {
    /* 0x00 */ int Rank;
    /* 0x04 */ int Wins;
    /* 0x08 */ int NumGames;
    /* 0x0C */ int Disconnects;
    /* 0x10 */ int Unknown10;
};

// A challenge received from another player (allocation tag "cChallenger", July 17 name). Size 0x40.
class cChallenger {
public:
    cChallenger(const char* name, const char* text) : Unknown00(name), Unknown04(text) {}
    /* 0x00 */ cBXString Unknown00; // the challenger
    /* 0x04 */ cBXString Unknown04; // the text of the "challenge" message
    /* 0x08 */ int Location;
    /* 0x0C */ int GameMode;
    /* 0x10 */ int GameEvent;
    /* 0x14 */ bool Ranked;
    /* 0x18 */ bool Unknown18; // rule bit 6
    /* 0x1C */ bool Unknown1C; // rule bit 8
    /* 0x20 */ int NumberAI;
    /* 0x24 */ bool Unknown24; // rule bit 7
    /* 0x28 */ tUnknownPlayerStats Stats; // the challenger's record
    virtual ~cChallenger(); // vtable pointer at 0x3C
};

// What LobbyMan::func_0025F288 fills in about one player of the room's list (no source name).
struct tUnknownRoomPlayer {
    /* 0x00 */ int Rank;
    /* 0x04 */ int Wins;
    /* 0x08 */ int NumGames;
    /* 0x0C */ int Disconnects;
    /* 0x10 */ int Unknown10; // the connection quality
    /* 0x14 */ char Unknown14[0xC];
};

// A room record of the lobby's room list (no source name).
struct tUnknownRoom {
    /* 0x00 */ char Unknown00[0xA];
    /* 0x0A */ short Flags; // bit 0: locked
    /* 0x0C */ char Unknown0C[0x10];
    /* 0x1C */ char Name[1];
};

// A player record of the room's player list (no source name).
struct tUnknownLobbyUser {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Flags; // bit 21 is read by func_0025F1E0 and func_0025F248
    /* 0x08 */ char Name[0x20];
    /* 0x28 */ char Unknown28[0x8]; // a number as text (the connection quality)
    /* 0x30 */ unsigned int Unknown30; // the address the lobby sent (func_0025DD68 pings it)
    /* 0x34 */ int Unknown34; // the rank
    /* 0x38 */ char Stat[1]; // the record's numbers as text (TagFieldGetStructure "l*")
};

// An entry of the current list of the lobby manager, as the results screen reads it (no source name).
struct tUnknownListEntry {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Rank;
    /* 0x08 */ char Name[0x20]; // the player name
    /* 0x28 */ char Stat[1]; // its numbers as text (TagFieldGetStructure "l*")
};

// DispList sort and filter callbacks (unnamed).
int func_00259398(void* ref, void* arg, void* reca, void* recb);
int func_002593B8(void* ref, void* arg, void* reca, void* recb);
int func_002593D8(void* ref, void* arg, void* rec);
int func_002593F0(void* ref, void* arg, void* reca, void* recb);
int func_00259468(void* ref, void* arg, void* reca, void* recb); // unnamed and uncalled
int func_00259400(void* ref, void* arg, void* reca, void* recb);
void func_00259390(); // empty; passed to LobbyApiCreate

// Unnamed: hands a lobby event to the state on top of the UI state stack.
void func_00259230(online::Event* event);

// The challenge race's four strings in LobbyMan (no source name; DevvyDont's sMatchStrings). One sub-object: the
// LobbyMan destructor destroys the four from one base address. Size 0x10.
struct tUnknownMatchStrings {
    /* 0x0 */ cBXString Unknown00; // its NAME (the debug lobby shows it)
    /* 0x4 */ cBXString Unknown04; // the challenger's text (cFEStateChallengeReceivedPopup)
    /* 0x8 */ cBXString Unknown08; // its HOST player
    /* 0xC */ cBXString Unknown0C; // its OPPO player
};

class LobbyMan {
public:
    // Members found by their callers passing the instance or their own this (argument types provisional, from
    // the registers read).
    void func_0025BC48(LobbyApiMsgT* msg); // unnamed; takes the offered account names (OPTS)
    // Unnamed: onplaymsg passes a player's name and the address the lobby sent for them; returns the address to use.
    unsigned int func_0025A730(const char* player, unsigned int address);
    // Unnamed: the text for a lobby error code (two codes have their own text, the rest print the code).
    cBXString func_00260E50(int error);
    void func_0025A650();
    void func_0025E420(int start, int range, int cancel); // unnamed; asks for part of the current rank list
    void func_0025FA48(const char* player); // unnamed; a "lockChal" from the challenged player in state 0x16
    void func_0025FAD0(const char* player); // unnamed; a "lockChal" in state 0x17
    void func_0025F858();
    void func_0025AB40(const char* player, const char* text); // unnamed; takes a chat line
    void func_0025FB80(const char* player, const char* reply); // unnamed; answers a private message ("ignore", "abortChal", "badversion")
    ~LobbyMan(); // calls func_0025B800
    // Posts a new event of the given type (no source name). An inline: its type stays in a saved register across
    // the allocation, where a constant written straight into the constructor call is rebuilt after it. Defined in
    // lobbyman.cpp (its string literal would otherwise be emitted by every unit that includes this header).
    inline void postEvent(int type);
    // The current rank list's update handle, or 0 when not connected (no source name; an inline, from
    // func_0025F338's branch shape).
    DispListT* getCurrentRankList()
    {
        if (Unknown00 == 0) {
            return 0;
        }
        return Unknown1EC[UnknownF8];
    }
    void func_0025DD08(const char* player, int address); // unnamed; pings the player
    void func_0025DF00(const char* player); // unnamed; reports the player
    void func_0025E348(int list); // unnamed; switches rank list
    void func_0025E0C8(int unknown); // unnamed; the news screen calls it with 1
    void func_0025EE20(void** options, int controller); // unnamed; asks for a quick match
    void func_0025EED8(); // unnamed; asks for a quick match ('quik'), then state 1 and event 0xE7
    void func_0025F288(int player, tUnknownRoomPlayer* info); // unnamed; the shown player at index
    int func_0025F338(); // unnamed; the number of entries in the current list (0 with no connection)
    // Unnamed: the entry at index of the current list, or null. Stores its first field in *value and its
    // field at 4 in *rank.
    tUnknownListEntry* func_0025F388(int index, int* value, int* rank);
    int func_0025F430(); // unnamed; nonzero once the lobby is in a room
    // Unnamed (DevvyDont: reportRaceResult): reports the finished online race ('rank'); see lobbyman.cpp.
    void func_0025FD50(int sendAuth, int myIndex, int otherIndex, const tRiderStats* myStats, const tRiderStats* otherStats);
    LobbyMan();
    // Creates the instance (allocation tag "LobbyMan", 0x300 bytes) and stores it in LobbyMan::mLobbyMan (unnamed).
    static void func_0025B650();
    // Resets and deletes the instance (LobbyMan::mLobbyMan), then destroys cGameComm if it exists (unnamed).
    static void func_0025B688();
    void func_0025B800(); // unnamed; resets the connection state
    void func_0025B9C8(tUnknownNetAccount* account); // unnamed; submits the account
    void func_0025BF18(tUnknownNetAccount* account); // unnamed; submits an edited account
    void func_0025A6F8(); // unnamed
    void func_0025AAE0(const char* message); // unnamed; sends a message ("mesg")
    void func_0025AC50(); // unnamed; the per-frame update
    // Releases the server name lookup, if any (inline in retail; no name known).
    void func_unknownFreeLookup()
    {
        if (Unknown58) {
            Unknown58->Free(Unknown58);
            Unknown58 = 0;
        }
    }
    void func_0025C610(); // unnamed; sends the account texts
    void func_0025CD28(int persona); // unnamed
    void func_0025D1B8(const char* persona); // unnamed
    void func_0025DAC0(const char* unknown, const char* name, const char* password); // unnamed; creates a room
    void func_0025D428(int persona); // unnamed
    // Unnamed: backs out of a challenge (states 0x15, 0x16, 0x18: cancels the request, telling the other player
    // when notify is set) or of a game (0x19), and posts event 0xEE when post is set.
    void func_0025F628(int post, int notify);
    void func_0025FC48(); // unnamed
    void func_0025A948(); // unnamed; creates the lobby API
    void func_0025F4C0(const char* player, int controller); // unnamed; sends the challenge
    void func_0025C878(); // unnamed and uncalled
    void func_0025EAA0(const char* persona); // unnamed and uncalled
    void func_0025F478(int index, int controller); // unnamed and uncalled
    void func_0025DD68(int index); // unnamed and uncalled
    void func_0025FB58(const char* player, int unknown); // unnamed
    void func_0025FC28(const char* player); // unnamed
    void func_0025D770(int room); // unnamed; asks about the room at index ('peek'; -1 sends an empty name)
    bool func_0025F180(int room); // unnamed; true for a locked room
    void func_0025D800(int room, const char* password); // unnamed; joins the room at index (-1: an empty name)
    void func_0025D860(const char* room, const char* password); // unnamed; joins a room
    const char* func_0025F150(int room); // unnamed; the name of the room at index
    void func_0025CD50(const char* persona); // unnamed
    void func_0025A8B0(); // unnamed; frees the lobby lists and the name lookup
    void func_0025A850(); // unnamed; frees the rank lists
    void func_00260C68(LobbyApiMsgT* msg); // unnamed; a reply: posts its error (except 'rank' in an unranked game), then event 0x101
    void func_0025A778(); // unnamed; makes the room, player and third lists
    void func_0025F8A0(LobbyApiMsgT* msg); // unnamed; the reply to a 'chal' request (its MODE: chal, idle or play)
    void func_0025FC20(LobbyApiMsgT* msg); // unnamed; empty: the reply to a private 'mesg' (func_0025FB80) is ignored
    void func_0025FC70(const char* player, int state); // unnamed; sends "lockChal", sets the state, posts event 0x110
    void func_0025AA98(); // unnamed; called while LobbyApi is set
    void func_0025F740(int event); // unnamed; in state 0x19 sends 'chal' with PERS=* and goes to state 1; posts event when nonzero
    int func_0025F120(); // unnamed; the number of rooms
    int func_0025F248(int player); // unnamed
    int func_0025F1B0();  // unnamed; the number of players shown in the room's list
    // Unnamed; the name of the shown player at index. When flag is given it gets one of the player's flag bits.
    const char* func_0025F1E0(int index, int* flag);
    void func_0025E6D0(const char* name); // unnamed; asks for a player's details ('user'); event 0x10E for our own name
    void func_00260F10(); // unnamed
    // Unnamed requests the account screens send.
    void func_0025B6D8(int address); // unnamed; connects to the lobby (by address when nonzero, else looks the name up)
    // Sends a lobby request: sets the state (Unknown00) and the timeout, and keeps the request's id.
    void func_0025B608(int state, int tag, const char* request, LobbyApiCallbackT callback, float timeout);
    void func_0025C1E0(const char* email);
    void func_0025C3F8(const char* accountName);
    const char* func_0025DA90(); // Unknown84 when the lobby API is up and it is not empty, else 0 (unnamed)
    void onincomingmsg(LobbyApiMsgT* msg);
    void onuserlistupdate(LobbyApiMsgT* msg);
    void onroomlistupdate(LobbyApiMsgT* msg);
    void onranklistupdate(LobbyApiMsgT* msg);
    void onchatmsg(LobbyApiMsgT* msg);
    void onconnectionmsg(LobbyApiMsgT* msg);
    void func_0025CFE0(); // sends the current room name (Unknown80) in a tag-field request; see docs/unnamed_symbols.md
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

    // The instance (the July 17 prototype asserts "!mLobbyMan" before creating it).
    static LobbyMan* mLobbyMan;

    /* 0x00 */ int Unknown00;
    /* 0x04 */ unsigned int Unknown04; // server address (cOVState_PAUSE_ONLINE_ERROR::onCreateScreen pings it)
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10; // set when the lobby disconnects
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18; // set when the login reply had a CPAT field
    /* 0x1C */ char Unknown1C[0x24]; // the decoded CPAT field (up to 0x21 bytes)
    /* 0x40 */ int mRequestId; // what the lobby library returned for the last request (func_0025B608)
    /* 0x44 */ int Unknown44; // cleared when a find-player reply arrives
    /* 0x48 */ cBXString Unknown48; // the debug lobby's two account texts
    /* 0x4C */ cBXString Unknown4C;
    /* 0x50 */ int Unknown50; // the persona func_0025D428 logs in with (an index into Unknown70)
    /* 0x54 */ LobbyApiRefT* LobbyApi;
    /* 0x58 */ HostentT* Unknown58; // the lookup of the lobby server's name (UnknownE8)
    /* 0x5C */ DispListT* Unknown5C; // the rooms
    /* 0x60 */ DispListT* Unknown60; // the players shown in the room
    /* 0x64 */ DispListT* Unknown64;
    /* 0x68 */ char Unknown68[0x4];
    /* 0x6C */ int Unknown6C; // the number of personas
    /* 0x70 */ cBXString Unknown70[4]; // their names
    /* 0x80 */ cBXString Unknown80; // the current room's name
    /* 0x84 */ cBXString Unknown84; // the NAME of the last room reply (onPingReceived, onRoomCreated)
    // The challenge race, from the lobby's play message (onplaymsg):
    /* 0x88 */ tUnknownMatchStrings Unknown88;
    /* 0x98 */ cBXString Unknown98; // the other player (the one being challenged); also the buddy presence text
    /* 0x9C */ cBXString Unknown9C; // its AUTH text
    /* 0xA0 */ int UnknownA0; // its WHEN time
    /* 0xA4 */ int UnknownA4;
    /* 0xA8 */ unsigned int UnknownA8; // the challenge's two IP addresses (the host connects to 0xAC)
    /* 0xAC */ unsigned int UnknownAC;
    /* 0xB0 */ int UnknownB0; // the challenge race's seed (the debug lobby shows it)
    /* 0xB4 */ bool UnknownB4; // this machine hosts the challenge race
    /* 0xB8 */ tUnknownPlayerStats UnknownB8; // this player's record
    /* 0xCC */ tUnknownPlayerStats UnknownCC; // the challenged player's record (fillPlayerInfo)
    /* 0xE0 */ float mRequestTimeout; // seconds (func_0025B608)
    /* 0xE4 */ float UnknownE4; // counts down by the frame time (func_0025AC50)
    /* 0xE8 */ cBXString UnknownE8;
    // The events the online screens read (each handler pushes a new online::Event; tag "NetEvent").
    /* 0xEC */ list<const online::Event*, BXAllocator<online::Event*> > mEvents; // const, as in cFEStateNet (retail's clear)
    /* 0xF4 */ NetGameUtilRefT* UnknownF4; // made once the persona is known; advertises it (func_0025A650)
    /* 0xF8 */ int UnknownF8; // the rank list in use: the index into the three arrays below, sent as INDEX and SEQN
    /* 0xFC */ int UnknownFC;
    /* 0x100 */ int Unknown100;
    /* 0x104 */ unsigned int Unknown104[29]; // by the reply's SEQN: its START plus RANGE (onPlayerFound)
    /* 0x178 */ unsigned int Unknown178[29]; // the id of each list's last 'snap' request
    /* 0x1EC */ DispListT* Unknown1EC[29]; // each list's update-callback handle (LobbyApiListAlloc)
    /* 0x260 */ tUnknownNetAccount Unknown260;
    /* 0x2B0 */ tUnknownNetAccount Unknown2B0; // size of the instance is 0x300
};

// Unnamed (see docs/unnamed_symbols.md): a pointer into the lobby unit's data, nonzero at its start after a
// disconnect, and the function that takes it.
struct tUnknownConnMan;
tUnknownConnMan* func_002591B8(); // the front end's connection manager

// Sets a text field, with a leading "'" made a "`" first (unnamed).
void func_00259288(char* record, int reclen, const char* name, const char* value);

// The buddy list's sort function (unnamed).
int func_002634C0(void* ref, void* arg, void* reca, void* recb);

// The lobby and buddy managers' instances (unnamed globals).

inline BuddyMan* BuddyMan::func_unknownInstance()
{
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::func_00260F80();
    }
    if (!BuddyMan::mBuddyMan->func_00261460()) {
        BuddyMan::mBuddyMan->func_002613C8();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->func_0025B800();
    }
    return BuddyMan::mBuddyMan;
}


// Out-of-line copies in inline/fe_1DCAC0 (#pragma implementation).

inline cPrivateMessage::~cPrivateMessage()
{
}

#endif /* ONLINE_LOBBYMAN_H */
