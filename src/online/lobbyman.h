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
        : Sender(sender), Text(text), Time(time)
    {
    }
    /* 0x0 */ cBXString Sender; // the sender; descriptive name
    /* 0x4 */ cBXString Text; // descriptive name
    /* 0x8 */ cBXString Time; // descriptive name
    virtual ~cPrivateMessage(); // vtable pointer at 0xC
};

class cChallenger;

// An entry of the buddy roster's display list (DirtySock's roster record; only what is read is declared).
struct tBuddy {
    /* 0x00 */ char Name[0x20];
    /* 0x20 */ char Unknown20[0x20]; // text; emptied in a new record
    /* 0x40 */ char Unknown40[0x14]; // text; a new record gets BuddyMan's resourcename
    /* 0x54 */ char Unknown54[0x50]; // tag fields; its "S" field is compared with BuddyMan's resourcename
    /* 0xA4 */ char UnknownA4[0x3];
    /* 0xA7 */ unsigned char UnknownA7; // bit 0 is read by isOnline
    // Bit 2 (4): a buddy; bit 9 (0x200): blocked; bits 20 and 23 (0x900000): a temporary buddy.
    /* 0xA8 */ int Flags;
    /* 0xAC */ char UnknownAC[0x14]; // the size (0xC0) is from addRosterEntry's frame
};

// The buddy list (names from the July 17 prototype). Only the methods used by decompiled code are declared.
class BuddyMan {
public:
    // The instance (the July 17 prototype asserts "!mBuddyMan" before creating it).
    static BuddyMan* mBuddyMan;

    // Members found by their callers passing the instance or their own this (argument types provisional, from
    // the registers read).
    void destroyBuddyApi(); // descriptive name
    void addMessageSenders(); // unnamed; onrosterupdate calls it when the first roster has arrived
    int getPresenceState(int kind); // unnamed; kind (0 to 3) when the buddy API exists, otherwise -1
    // Unnamed: stores a received message (sender, text, time text).
    void addMessage(const char* sender, const char* text, const char* time); // descriptive name
    int getMessageCount(const char* name); // unnamed; onReceiveMessage compares the result with 31
    int getMessageCount(int index);        // unnamed; getMessageCount for the buddy at index
    void purgeMessages(); // descriptive name
    void update(); // descriptive name
    // The challenge received from the named player, or null.
    cChallenger* getChallenger(const char* player); // descriptive name
    int isOnline(const char* name);  // descriptive name; isOnline of the buddy with this name
    bool isUsingSameResource(const char* name); // isUsingSameResource of the buddy with this name
    bool func_unknownIsConnecting() const { return state == 1; } // inline in retail; no name known
    // The constructor is inline in construct; the destructor is out of line at 0x2689B8.
    ~BuddyMan(); // defined in inline/lobbyman_268890 (BuddyMan::destroy calls it out of line)
    BuddyMan()
        : Unknown40(-1), msgtimeout(86400), buddyapi(0), roster(0), UnknownD0(0), state(0), UnknownDC(0),
          UnknownE0(0), UnknownE4(0), UnknownE8(0)
    {
    }
    // Creates the instance (allocation tag "BuddyMan", 0xF0 bytes) and stores it in BuddyMan::mBuddyMan; the constructor is
    // inline (unnamed).
    static void construct(); // descriptive name
    // Shuts down and deletes the instance (BuddyMan::mBuddyMan), then clears it (unnamed).
    static void destroy(); // descriptive name
    // The instance, made and reconnected when needed (inline in retail; no name known).
    static BuddyMan* func_unknownInstance();
    long isConnected(); // 64-bit result (retail builds it in a 64-bit register); // nonzero 0xC8 and 0xE0 with 0xD8 not 1 (unnamed)
    // Unnamed: connects to the buddy server the lobby named (onRanklistRetrieved passes the server, port, room
    // name, an account text and the resource name).
    void connect(const char* server, int port, const char* unknown3, const char* unknown4, const char* resource); // descriptive name
    void reconnect(); // unnamed
    void createBuddyApi(const char* resource); // unnamed; creates the buddy API and sets its message callback
    void sendMessage(const char* player, const char* message); // unnamed; sends a message
    void removeChallenger(const char* player); // unnamed; drops the player's challenge (and a temporary buddy with no messages)
    int findChallenger(const char* player);  // unnamed; the index of the player's challenge, or -1
    void resetServer(); // unnamed; handleEvent calls it before disconnect on event 0x115
    void disconnect(); // unnamed; resets the buddy connection state (setPresence, destroyBuddyApi)
    bool hasMessageFrom(const char* name); // unnamed; true when name is in the list at 0xAC
    bool hasMessageFrom(const cBXString& name); // unnamed and uncalled
    bool hasChallenged(const cBXString& name); // unnamed and uncalled
    void removeMessage(const cPrivateMessage* message); // unnamed and uncalled; removes a message
    // Unnamed: makes the named player a buddy (kind 0), blocked (1; a blocked player becomes a temporary buddy
    // instead) or a temporary buddy (2), replacing the roster record they have. *result is addRosterEntry's.
    void addToRoster(const char* name, int kind, int* result);
    // Sets the buddy presence (unnamed): two numbers and up to three strings go into a tag field sent to the
    // buddy server when connected. The online screens pass (1, 0) or (0, 1), the chat room (1, 3, room name).
    void setPresence(int state, int detail, const char* text0, const char* text1, const char* text2); // descriptive name
    // Unnamed (see docs/unnamed_symbols.md). The buddy list is a DirtySock display list.
    int getRosterCount();                       // the number of buddies
    tBuddy* getRosterEntry(int index);   // the buddy at index, or 0
    int isTemporary(int index);              // flag bit 20 of the buddy at index (a temporary buddy)
    int isTemporary(const char* name);       // isTemporary of the buddy with this name
    tBuddy* getBuddy(int index);   // the buddy at index when its flag 4 is set, or 0
    tBuddy* getBlocked(int index);   // the buddy at index when its flag 0x200 is set, or 0
    int findBuddy(const cBXString* name);  // the index of the buddy with this name, or -1
    bool hasChallenged(const char* name);      // true when this player has challenged
    bool isBlocked(const char* name);      // true when this name is blocked
    int getMessageCount();                       // the number of messages
    const cBXString* getChallengerName(int index); // the name of the challenger at index, or 0
    int isOnline(int index);              // descriptive name; 1 when the buddy at index has UnknownA7 bit 0 or is temporary
    bool isUsingSameResource(int index);             // true when the "S" field of the buddy at index is resourcename
    int findBuddy(const char* name);       // the index of the buddy with this name, or -1
    cPrivateMessage* getMessage(int index); // the message at index, or 0
    void removeMessage(int index);             // deletes the message at index
    bool isBuddy(const char* name); // unnamed; isBuddy of the buddy with this name
    bool isBuddy(int index);        // unnamed; true when the buddy at index has flag 4
    // Unnamed (see docs/unnamed_symbols.md).
    // Adds the named player to the roster as a buddy (kind 0), a blocked player (1) or a temporary buddy (2).
    // *result: 0 sent, 1 the list is full (40), 2 no room for a temporary buddy (10), 3 the name is our own.
    // existing is the player's current record, or 0.
    int addRosterEntry(const char* name, int kind, int* result, tBuddy* existing);
    int getBuddyCount(); // unnamed; the number of roster entries that aren't temporary buddies (at most 40)
    int getTemporaryCount(); // unnamed; the number of temporary buddies (at most 10)
    void removeTemporary(int index);  // removes the buddy at index when isTemporary is set for it
    bool isBlocked(int index);  // true when the buddy at index has flag 0x200 (blocked)
    void func_unknownDropMessageFrom(const char* name); // inline in onReceiveMessage
    // Unnamed: takes a received challenge: the challenger, the twelve numbers of the "challenge" message (four of
    // them as flags) and the message text.
    void addChallenger(const char* player, int value0, int value1, int value2, bool flag3, bool flag4, bool flag5,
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

    /* 0x00 */ char Unknown00[0x40]; // text (resetServer empties the three buffers)
    /* 0x40 */ int Unknown40; // -1 until set
    /* 0x44 */ char Unknown44[0x20];
    /* 0x64 */ char Unknown64[0x40];
    /* 0xA4 */ int msgtimeout; // the lobby's BUDDYMSGTIMEOUT value; descriptive name
    // The received messages (getMessageCount counts them). Retail has two copies of this vector's _M_insert_aux:
    // the July 17 name (BXAllocator<cBXString*>) is on the messenger screen's copy, so the allocator type here
    // is a guess that keeps the two symbols apart.
    /* 0xA8 */ vector<const cPrivateMessage*, BXAllocator<cPrivateMessage*> > mMessages;
    // The challenges received, one per challenger.
    /* 0xB8 */ vector<const cChallenger*, BXAllocator<cChallenger*> > mChallengers;
    // buddyapi, roster and resourcename are descriptive names in the class's style (lobbyapi, state).
    /* 0xC8 */ BuddyApiRefT* buddyapi; // the buddy API
    /* 0xCC */ DispListT* roster;    // the roster's display list
    /* 0xD0 */ int UnknownD0;           // the connection's error: the 'auth' code, or 1
    /* 0xD4 */ float UnknownD4; // 30.0f when connecting
    /* 0xD8 */ int state; // July 17 assert name ("state == idle", "state == connecting": 1)
    /* 0xDC */ int UnknownDC; // set when the connection fails or closes
    /* 0xE0 */ int UnknownE0;
    /* 0xE4 */ int UnknownE4;
    /* 0xE8 */ int UnknownE8;
    /* 0xEC */ cBXString resourcename; // the resource name; copied into each new roster record
};

// One online account's details as the create screens edit them (no source name). Size 0x50.
struct tNetAccount {
    // Defined in inline/lobbyman_268890, not here: LobbyMan's constructor calls it out of line, and a header body gets
    // inlined there.
    tNetAccount();

    // Descriptive names, from the tag fields createAccount and editAccount send (NAME, PASS, MAIL, PMAIL, BORN,
    // GEND, SPAM, CHNG) and the create screens' widgets.
    /* 0x00 */ cBXString Name; // shown in EnterAccountName
    /* 0x04 */ cBXString Password; // shown masked in EnterPassword
    /* 0x08 */ cBXString ConfirmPassword; // shown masked in EnterConfirmPassword
    /* 0x0C */ cBXString Mail;
    /* 0x10 */ cBXString ParentMail; // the parent's e-mail, asked for when the lobby replies 'pmal'
    /* 0x14 */ cBXString NameOptions[4]; // the account names offered in place of a taken one (readNameOptions)
    /* 0x24 */ int NumNameOptions;          // how many of them
    /* 0x28 */ int BirthMonth; // the LBMonth entry's data
    /* 0x2C */ int BirthDay; // the LBDay entry's data
    /* 0x30 */ int BirthYear; // the LBYear entry
    /* 0x34 */ int Gender; // the LBGender entry's data; nonzero is 'F'
    /* 0x38 */ int Inform; // LBInformYesNo; the first SPAM letter
    /* 0x3C */ int ShareInfo; // LBShareInfoYesNo; the second SPAM letter
    /* 0x40 */ int Legal; // LBLegalYesNo
    // Set when the matching detail has changed (editAccount sends only those).
    /* 0x44 */ int PasswordChanged; // CHNG
    /* 0x48 */ int SpamChanged; // SPAM
    /* 0x4C */ int MailChanged; // MAIL
};

// The online lobby (names from the July 17 prototype). Only the members and methods used by decompiled code
// are declared.
// The object at SSXApp->[0x7C] + 0xB5ABC and a call on it with a mode (2 on a lobby disconnect). Unnamed; see
// docs/unnamed_symbols.md.
struct tRiderStats;
class cGameConnMan;
cGameConnMan* getGameConnMan();
class LobbyMan;
// Unnamed (fe/debugfe): handles each event LobbyMan queues; the debug lobby page sees it first.
void dispatchLobbyEvent(LobbyMan* lobby, online::Event* event);
void closeRaceConnection(void* object, int mode);
// Unnamed: reads a tag field's text into buffer (see docs/unnamed_symbols.md).
void tagFieldGetEscaped(const char* field, char* buffer, int length, const char* defval);
void startLobbyRace(void* object, int unknown1, int unknown2); // unnamed; onplaymsg passes LobbyMan's racecontroller and 0

// A player's lobby record (no source name). Size 0x14.
struct tLobbyPlayerStats {
    /* 0x00 */ int Rank;
    /* 0x04 */ int Wins;
    /* 0x08 */ int NumGames;
    /* 0x0C */ int Disconnects;
    /* 0x10 */ int Unknown10;
};

// A challenge received from another player (allocation tag "cChallenger", July 17 name). Size 0x40.
class cChallenger {
public:
    cChallenger(const char* name, const char* text) : Name(name), Text(text) {}
    /* 0x00 */ cBXString Name; // the challenger; descriptive name
    /* 0x04 */ cBXString Text; // the text of the "challenge" message; descriptive name
    /* 0x08 */ int Location;
    /* 0x0C */ int GameMode;
    /* 0x10 */ int GameEvent;
    /* 0x14 */ bool Ranked;
    /* 0x18 */ bool Multipliers; // rule bit 6; descriptive name
    /* 0x1C */ bool PowerUps; // rule bit 8; descriptive name
    /* 0x20 */ int NumberAI;
    /* 0x24 */ bool PointIcons; // rule bit 7; descriptive name
    /* 0x28 */ tLobbyPlayerStats Stats; // the challenger's record
    virtual ~cChallenger() {} // vtable pointer at 0x3C
};

// What LobbyMan::getUserInfo fills in about one player of the room's list (no source name).
struct tRoomPlayer {
    /* 0x00 */ int Rank;
    /* 0x04 */ int Wins;
    /* 0x08 */ int NumGames;
    /* 0x0C */ int Disconnects;
    /* 0x10 */ int Quality; // the connection quality; descriptive name
    /* 0x14 */ char Unknown14[0xC];
};

// A room record of the lobby's room list (no source name).
struct tRoom {
    /* 0x00 */ char Unknown00[0xA];
    /* 0x0A */ short Flags; // bit 0: locked
    /* 0x0C */ char Unknown0C[0x10];
    /* 0x1C */ char Name[1];
};

// A player record of the room's player list (no source name).
struct tLobbyUser {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Flags; // bit 21 is read by getUserName and isPlayerInGame
    /* 0x08 */ char Name[0x20];
    /* 0x28 */ char Quality[0x8]; // a number as text (the connection quality); descriptive name
    /* 0x30 */ unsigned int Address; // the address the lobby sent (pingPlayer pings it); descriptive name
    /* 0x34 */ int Rank; // the rank; descriptive name
    /* 0x38 */ char Stat[1]; // the record's numbers as text (TagFieldGetStructure "l*")
};

// An entry of the current list of the lobby manager, as the results screen reads it (no source name).
struct tListEntry {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Rank;
    /* 0x08 */ char Name[0x20]; // the player name
    /* 0x28 */ char Stat[1]; // its numbers as text (TagFieldGetStructure "l*")
};

// DispList sort and filter callbacks (unnamed).
int compareRoomNames(void* ref, void* arg, void* reca, void* recb);
int compareUserNames(void* ref, void* arg, void* reca, void* recb);
int isUserNotInGame(void* ref, void* arg, void* rec);
int compareRankValues(void* ref, void* arg, void* reca, void* recb);
int compareUserPing(void* ref, void* arg, void* reca, void* recb); // unnamed and uncalled
int compareRankStats(void* ref, void* arg, void* reca, void* recb);
void func_00259390(); // empty; passed to LobbyApiCreate

// Unnamed: hands a lobby event to the state on top of the UI state stack.
void postFEEvent(online::Event* event);

// The challenge race's four strings in LobbyMan (no source name; DevvyDont's sMatchStrings). One sub-object: the
// LobbyMan destructor destroys the four from one base address. Size 0x10.
struct tMatchStrings {
    /* 0x0 */ cBXString Name; // its NAME (the debug lobby shows it); descriptive name
    /* 0x4 */ cBXString Text; // the challenger's text (cFEStateChallengeReceivedPopup); descriptive name
    /* 0x8 */ cBXString Host; // its HOST player; descriptive name
    /* 0xC */ cBXString Oppo; // its OPPO player; descriptive name
};

class LobbyMan {
public:
    // Members found by their callers passing the instance or their own this (argument types provisional, from
    // the registers read).
    void readNameOptions(LobbyApiMsgT* msg); // unnamed; takes the offered account names (OPTS)
    // Unnamed: onplaymsg passes a player's name and the address the lobby sent for them; returns the address to use.
    unsigned int lookupPlayerAddress(const char* player, unsigned int address); // descriptive name
    // Unnamed: the text for a lobby error code (two codes have their own text, the rest print the code).
    cBXString getErrorString(int error); // descriptive name
    void createGameUtil(); // descriptive name
    void requestRankList(int start, int range, int cancel); // unnamed; asks for part of the current rank list
    void hostChallenge(const char* player); // unnamed; a "lockChal" from the challenged player in state 0x16
    void joinChallenge(const char* player); // unnamed; a "lockChal" in state 0x17
    void clearChallenge(); // descriptive name
    void addChatEvent(const char* player, const char* text); // unnamed; takes a chat line
    void sendPrivateMessage(const char* player, const char* reply); // unnamed; answers a private message ("ignore", "abortChal", "badversion")
    ~LobbyMan(); // calls disconnect
    // Posts a new event of the given type (no source name). An inline: its type stays in a saved register across
    // the allocation, where a constant written straight into the constructor call is rebuilt after it. Defined in
    // lobbyman.cpp (its string literal would otherwise be emitted by every unit that includes this header).
    inline void postEvent(int type);
    // The current rank list's update handle, or 0 when not connected (no source name; an inline, from
    // getRankCount's branch shape).
    DispListT* getCurrentRankList()
    {
        if (state == 0) {
            return 0;
        }
        return ranklists[rankindex];
    }
    void pingPlayer(const char* player, int address); // unnamed; pings the player
    void reportAbuse(const char* player); // unnamed; reports the player
    void setRankList(int list); // unnamed; switches rank list
    void requestNews(int unknown); // unnamed; the news screen calls it with 1
    void requestQuickMatch(void** options, int controller); // unnamed; asks for a quick match
    void leaveRoom(); // unnamed; asks for a quick match ('quik'), then state 1 and event 0xE7
    void getUserInfo(int player, tRoomPlayer* info); // unnamed; the shown player at index
    int getRankCount(); // unnamed; the number of entries in the current list (0 with no connection)
    // Unnamed: the entry at index of the current list, or null. Stores its first field in *value and its
    // field at 4 in *rank.
    tListEntry* getRankEntry(int index, int* value, int* rank); // descriptive name
    int isInRoom(); // unnamed; nonzero once the lobby is in a room
    // Unnamed (DevvyDont: reportRaceResult): reports the finished online race ('rank'); see lobbyman.cpp.
    void reportResults(int sendAuth, int myIndex, int otherIndex, const tRiderStats* myStats, const tRiderStats* otherStats); // descriptive name
    LobbyMan();
    // Creates the instance (allocation tag "LobbyMan", 0x300 bytes) and stores it in LobbyMan::mLobbyMan (unnamed).
    static void construct(); // descriptive name
    // Resets and deletes the instance (LobbyMan::mLobbyMan), then destroys cGameComm if it exists (unnamed).
    static void destroy(); // descriptive name
    void disconnect(); // unnamed; resets the connection state
    void createAccount(tNetAccount* account); // unnamed; submits the account
    void editAccount(tNetAccount* account); // unnamed; submits an edited account
    void destroyGameUtil(); // unnamed
    void sendChat(const char* message); // unnamed; sends a message ("mesg")
    void update(); // unnamed; the per-frame update
    // Releases the server name lookup, if any (inline in retail; no name known).
    void func_unknownFreeLookup()
    {
        if (serverhost) {
            serverhost->Free(serverhost);
            serverhost = 0;
        }
    }
    void authenticate(); // unnamed; sends the account texts
    void selectPersona(int persona); // unnamed
    void createPersona(const char* persona); // unnamed
    void createRoom(const char* unknown, const char* name, const char* password); // unnamed; creates a room
    void deletePersona(int persona); // unnamed
    // Unnamed: backs out of a challenge (states 0x15, 0x16, 0x18: cancels the request, telling the other player
    // when notify is set) or of a game (0x19), and posts event 0xEE when post is set.
    void cancelChallenge(int post, int notify); // descriptive name
    void abortChallenge(); // unnamed
    void createLobbyApi(); // unnamed; creates the lobby API
    void challengePlayer(const char* player, int controller); // unnamed; sends the challenge
    void cancelAuthentication(); // unnamed and uncalled
    void requestOnlineStatus(const char* persona); // unnamed and uncalled
    void challengePlayer(int index, int controller); // unnamed and uncalled
    void pingPlayer(int index); // unnamed and uncalled
    void acceptChallenge(const char* player, int unknown); // unnamed
    void declineChallenge(const char* player); // unnamed
    void peekRoom(int room); // unnamed; asks about the room at index ('peek'; -1 sends an empty name)
    bool isRoomLocked(int room); // unnamed; true for a locked room
    void joinRoom(int room, const char* password); // unnamed; joins the room at index (-1: an empty name)
    void joinRoom(const char* room, const char* password); // unnamed; joins a room
    const char* getRoomName(int room); // unnamed; the name of the room at index
    void selectPersona(const char* persona); // unnamed
    void freeLists(); // unnamed; frees the lobby lists and the name lookup
    void freeRankLists(); // unnamed; frees the rank lists
    void onRoomJoined(LobbyApiMsgT* msg); // unnamed; a reply: posts its error (except 'rank' in an unranked game), then event 0x101
    void allocLists(); // unnamed; makes the room, player and third lists
    void onchallengestatus(LobbyApiMsgT* msg); // unnamed; the reply to a 'chal' request (its MODE: chal, idle or play)
    void onPrivateMessageReply(LobbyApiMsgT* msg); // unnamed; empty: the reply to a private 'mesg' (sendPrivateMessage) is ignored
    void lockChallenge(const char* player, int newState); // unnamed; sends "lockChal", sets the state, posts event 0x110
    void destroyLobbyApi(); // unnamed; called while lobbyapi is set
    void withdrawChallenge(int event); // unnamed; in state 0x19 sends 'chal' with PERS=* and goes to state 1; posts event when nonzero
    int getRoomCount(); // unnamed; the number of rooms
    int isPlayerInGame(int player); // unnamed
    int getUserCount();  // unnamed; the number of players shown in the room's list
    // Unnamed; the name of the shown player at index. When flag is given it gets one of the player's flag bits.
    const char* getUserName(int index, int* flag);
    void findPlayer(const char* name); // unnamed; asks for a player's details ('user'); event 0x10E for our own name
    void resetAccount(); // unnamed
    // Unnamed requests the account screens send.
    void connect(int address); // unnamed; connects to the lobby (by address when nonzero, else looks the name up)
    // Sends a lobby request: sets the state and the timeout, and keeps the request's id.
    void sendRequest(int newState, int tag, const char* request, LobbyApiCallbackT callback, float timeout); // descriptive name
    void requestLostAccount(const char* email); // descriptive name
    void requestLostPassword(const char* accountName); // descriptive name
    const char* getCurrentRoomName(); // roomname when the lobby API is up and it is not empty, else 0 (unnamed)
    void onincomingmsg(LobbyApiMsgT* msg);
    void onuserlistupdate(LobbyApiMsgT* msg);
    void onroomlistupdate(LobbyApiMsgT* msg);
    void onranklistupdate(LobbyApiMsgT* msg);
    void onchatmsg(LobbyApiMsgT* msg);
    void onconnectionmsg(LobbyApiMsgT* msg);
    void requestPersonaRecord(); // sends the current persona's name (PERS) in a tag-field request; see docs/unnamed_symbols.md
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

    // state, authenticated, loggedin, disconnected, lobbyapi and numpersonas are named by July 17 asserts
    // ("state == awaiting_game" is 0x16, "authenticated", "loggedin", "!disconnected", "lobbyapi",
    // "numpersonas < max_personas").
    /* 0x00 */ int state;
    /* 0x04 */ unsigned int serveraddr; // the lobby server's address (cOVState_PAUSE_ONLINE_ERROR::onCreateScreen pings it) (descriptive name)
    /* 0x08 */ int authenticated;
    /* 0x0C */ int loggedin;
    /* 0x10 */ int disconnected; // set when the lobby disconnects
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int hascdev; // set when the login reply had a CPAT field; descriptive name
    /* 0x1C */ char cdev[0x24]; // the decoded CPAT field (up to 0x21 bytes); descriptive name
    /* 0x40 */ int mRequestId; // what the lobby library returned for the last request (sendRequest)
    /* 0x44 */ int Unknown44; // cleared when a find-player reply arrives
    // Descriptive names: the account the login sends (as NAME and PASS); the debug lobby and the account screens set them.
    /* 0x48 */ cBXString accountname;
    /* 0x4C */ cBXString password;
    /* 0x50 */ int deleteindex; // the persona deletePersona deletes (an index into personas) (descriptive name)
    /* 0x54 */ LobbyApiRefT* lobbyapi;
    // Descriptive names in the class's own lower-case style: serverhost, roomlist, userlist, ranklist, personas,
    // currentpersona, servername, gameutil, rankindex, ranklists.
    /* 0x58 */ HostentT* serverhost; // the lookup of the lobby server's name (servername)
    /* 0x5C */ DispListT* roomlist; // the rooms
    /* 0x60 */ DispListT* userlist; // the players shown in the room
    /* 0x64 */ DispListT* ranklist;
    /* 0x68 */ char Unknown68[0x4];
    /* 0x6C */ int numpersonas; // the number of personas
    /* 0x70 */ cBXString personas[4]; // their names
    /* 0x80 */ cBXString currentpersona; // the persona selectPersona picked (sent as PERS)
    /* 0x84 */ cBXString roomname; // the NAME of the last room reply (onPingReceived, onRoomCreated); descriptive name
    // The challenge race, from the lobby's play message (onplaymsg):
    /* 0x88 */ tMatchStrings match; // descriptive name
    /* 0x98 */ cBXString opponent; // the other player (the one being challenged); also the buddy presence text; descriptive name
    /* 0x9C */ cBXString matchauth; // its AUTH text; descriptive name
    /* 0xA0 */ int matchwhen; // its WHEN time; descriptive name
    /* 0xA4 */ int racecontroller; // descriptive name
    /* 0xA8 */ unsigned int hostaddr; // the challenge's two IP addresses (the host connects to 0xAC); descriptive name
    /* 0xAC */ unsigned int oppoaddr; // descriptive name
    /* 0xB0 */ int matchseed; // the challenge race's seed (the debug lobby shows it); descriptive name
    /* 0xB4 */ bool ishost; // this machine hosts the challenge race; descriptive name
    /* 0xB8 */ tLobbyPlayerStats playerstats; // this player's record; descriptive name
    /* 0xCC */ tLobbyPlayerStats opponentstats; // the challenged player's record (fillPlayerInfo); descriptive name
    /* 0xE0 */ float mRequestTimeout; // seconds (sendRequest)
    /* 0xE4 */ float UnknownE4; // counts down by the frame time (update)
    /* 0xE8 */ cBXString servername;
    // The events the online screens read (each handler pushes a new online::Event; tag "NetEvent").
    /* 0xEC */ list<const online::Event*, BXAllocator<online::Event*> > mEvents; // const, as in cFEStateNet (retail's clear)
    /* 0xF4 */ NetGameUtilRefT* gameutil; // made once the persona is known; advertises it (createGameUtil)
    /* 0xF8 */ int rankindex; // the rank list in use: the index into the three arrays below, sent as INDEX and SEQN
    /* 0xFC */ int UnknownFC;
    /* 0x100 */ int Unknown100;
    /* 0x104 */ unsigned int Unknown104[29]; // by the reply's SEQN: its START plus RANGE (onPlayerFound)
    /* 0x178 */ unsigned int Unknown178[29]; // the id of each list's last 'snap' request
    /* 0x1EC */ DispListT* ranklists[29]; // each list's update-callback handle (LobbyApiListAlloc)
    // Descriptive names.
    /* 0x260 */ tNetAccount newaccount; // the account the create screens fill in (createAccount)
    /* 0x2B0 */ tNetAccount account; // the logged-in account (the login reply's MAIL and SPAM, the NAME and PASS sent); size of the instance is 0x300
};

// Unnamed (see docs/unnamed_symbols.md): a pointer into the lobby unit's data, nonzero at its start after a
// disconnect, and the function that takes it.
struct cConnMan;
cConnMan* getConnMan(); // the front end's connection manager

// Sets a text field, with a leading "'" made a "`" first (unnamed).
void tagFieldSetEscaped(char* record, int reclen, const char* name, const char* value);

// The buddy list's sort function (unnamed).
int compareBuddyNames(void* ref, void* arg, void* reca, void* recb);

// The lobby and buddy managers' instances (unnamed globals).

inline BuddyMan* BuddyMan::func_unknownInstance()
{
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    return BuddyMan::mBuddyMan;
}


// Out-of-line copies in inline/fe_1DCAC0 (#pragma implementation).

inline cPrivateMessage::~cPrivateMessage()
{
}

#endif /* ONLINE_LOBBYMAN_H */
