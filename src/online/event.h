#ifndef ONLINE_EVENT_H
#define ONLINE_EVENT_H

// The events' destructors are inline (the ones with string members are implicit: their retail copies don't store
// their own vtable first). The explicit bodies are in online/eventinline.h. Retail emits each destructor
// next to its clone.
#pragma interface

#include "common.h"
#include "bx/bxstring.h"

namespace online {

// The base of the online events. Size 0x8; the namespace and class name are from the retail
// symbols.
class Event {
public:
    Event(int type) : Type(type) {}
    virtual ~Event(); // inline body in online/eventinline.h
    virtual Event* clone() const;

    /* 0x0 */ int Type; // copied by clone()
    // vtable pointer at 0x4 (0x004812B0)
};

// The other events (names from the July 17 prototype's .gnu.linkonce sections, matched to retail by the order
// of their destructor/clone pairs, which July 17 emits in reverse, and by the clone's size and type):
//   ErrorEvent (0xC, type 0x102), BuddyErrorEvent (0xC, 0x102), NetErrorEvent (0xC, 0x116),
//   AcctTooYoungEvent (0x10, 0x102), AcctLockedEvent (0x14, 0x102, two strings), FindPlayerEvent (0x2C, 0xE3).
// Retail adds two classes July 17 lacks: ChatEvent (0x10, type 0xDE, two strings) and tDownEvent (0x10,
// 0x102 'down', one string), declared below.

// A lobby request that failed (type 0x102), with the lobby's error code. Size 0xC.
class ErrorEvent : public Event {
public:
    ErrorEvent(int error) : Event(0x102), Error(error) {}
    virtual ~ErrorEvent();
    virtual Event* clone() const;

    /* 0x8 */ int Error;
};

// A buddy server error (type 0x103). Clones as a plain ErrorEvent (its clone builds one: vtable 0x00481290 and type
// 0x102). Size 0xC.
class BuddyErrorEvent : public ErrorEvent {
public:
    BuddyErrorEvent(int error) : ErrorEvent(0) { Type = 0x103; Error = error; }
    virtual ~BuddyErrorEvent();
    virtual Event* clone() const;
};

// A network error (type 0x116) with its error code. Size 0xC.
class NetErrorEvent : public Event {
public:
    NetErrorEvent(int error) : Event(0x116), Error(error) {}
    virtual ~NetErrorEvent();
    virtual Event* clone() const;

    /* 0x8 */ int Error;
};

// A login refused because the account holder is too young: an ErrorEvent whose code is 'tooy'. Size 0x10.
class AcctTooYoungEvent : public ErrorEvent {
public:
    AcctTooYoungEvent(int value) : ErrorEvent('tooy'), Age(value) {}
    virtual ~AcctTooYoungEvent();
    virtual Event* clone() const;

    /* 0xC */ int Age; // the age the create screen checks (descriptive name)
};

// A login refused because the account is locked: an ErrorEvent whose code is 'lock', with two strings. Size 0x14.
class AcctLockedEvent : public ErrorEvent {
public:
    AcctLockedEvent(const char* text1, const char* text2) : ErrorEvent('lock'), Date(text1), Intro(text2) {}
    virtual Event* clone() const;

    // Descriptive names, from the lobby reply's DATE and INTRO fields (LobbyMan::onauthentication fills them).
    /* 0x0C */ cBXString Date;
    /* 0x10 */ cBXString Intro;
};

// A player search result (type 0xE3). Size 0x2C; member names aren't known. The 0x18 block is the player's lobby
// record, laid out like tLobbyPlayerStats: rank, wins, games, disconnects, -1 (LobbyMan::onQuickMatchResponse).
struct tFindPlayerData {
    int Unknown00[5];
};
class FindPlayerEvent : public Event {
public:
    FindPlayerEvent(const char* text1, const char* text2, int value1, int value2, const tFindPlayerData& data)
        : Event(0xE3), Persona(text1), Room(text2), Online(value1), Address(value2), Stats(data)
    {
    }
    virtual Event* clone() const;

    // Descriptive names, from the lobby reply's fields (LobbyMan::onQuickMatchResponse fills them).
    /* 0x08 */ cBXString Persona; // PERS
    /* 0x0C */ cBXString Room; // ROOM
    /* 0x10 */ int Online; // ADDR is set
    /* 0x14 */ int Address; // ADDR
    /* 0x18 */ tFindPlayerData Stats; // RANK and STAT
};

// A chat message event (type 0xDE) with two strings, which its constructor takes by value. Named from its clone's
// allocation tag "ChatEvent" (the other events use "NetEvent"); July 17 and the PSP lack it. Size 0x10.
class ChatEvent : public Event {
public:
    ChatEvent(cBXString text1, cBXString text2) : Event(0xDE), Name(text1), Text(text2) {}
    virtual Event* clone() const;

    // Descriptive names: the sender (the lobby's N field) and the text (T).
    /* 0x08 */ cBXString Name;
    /* 0x0C */ cBXString Text;
};

// An ErrorEvent whose code is 'down', with a string (retail only; placeholder name). Size 0x10.
class tDownEvent : public ErrorEvent {
public:
    tDownEvent(const char* text) : ErrorEvent('down'), Text(text) {}
    virtual Event* clone() const;

    /* 0x0C */ cBXString Text; // the lobby's 'down' info text (descriptive name)
};

// A player's details from the lobby (type 0x10D; no source name). Size 0x164. LobbyMan::onchallengeresponse fills
// it from the reply's M, N and A texts, its P and F numbers and the player's record.
class tUserInfoEvent : public Event {
public:
    tUserInfoEvent(const char* text1, const char* text2, const char* text3, int value1, int value2,
                          const tFindPlayerData& stats)
        : Event(0x10D), Unknown148(value1), Unknown14C(value2)
    {
        strcpy(Unknown008, text1);
        strcpy(Unknown028, text2);
        strcpy(Unknown048, text3);
        Stats = stats;
    }
    virtual Event* clone() const;

    /* 0x008 */ char Unknown008[0x20]; // the M field
    /* 0x028 */ char Unknown028[0x20]; // the N field
    /* 0x048 */ char Unknown048[0x100]; // the A field
    /* 0x148 */ int Unknown148; // the P field
    /* 0x14C */ int Unknown14C; // the F field
    /* 0x150 */ tFindPlayerData Stats; // the record: rank, wins, games, disconnects, the F field; descriptive name
};

// A news event (type 0xE2). Size 0xC.
class NewsEvent : public Event {
public:
    NewsEvent(const char* text) : Event(0xE2), Text(text) {}
    virtual Event* clone() const;

    /* 0x8 */ cBXString Text;
};

// A ping event (type 0xE5). Size 0x10.
class PingEvent : public Event {
public:
    PingEvent(const char* text, int value) : Event(0xE5), Text(text), Ping(value) {}
    virtual Event* clone() const;

    /* 0x8 */ cBXString Text;
    /* 0xC */ int Ping; // the reply's PING field (descriptive name)
};

} // namespace online

// The event behind type 0xEC (a challenge from another player, going by how the debug lobby uses it). Only the
// player's name is known; the class name and size aren't.
struct tChallengeEvent : public online::Event {
    tChallengeEvent(const char* player) : online::Event(0xEC), Player(player) {}

    /* 0x8 */ cBXString Player;
};



// Out-of-line copies in inline/event_267E18, event_268158 and event_268460 (#pragma implementation). They
// use string literals (the allocation tags), so the real build (which links every function from asm) only
// gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
#include "bx/memman.h"

inline online::Event* online::Event::clone() const
{
    return new ("NetEvent", 0x20000000, 0) Event(*this);
}

inline online::Event* online::ErrorEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) ErrorEvent(Error);
}

inline online::Event* online::BuddyErrorEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) ErrorEvent(Error);
}

inline online::Event* online::NetErrorEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) NetErrorEvent(Error);
}

inline online::Event* online::NewsEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) NewsEvent(Text);
}

inline online::Event* online::AcctTooYoungEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) AcctTooYoungEvent(Age);
}

inline online::Event* online::AcctLockedEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) AcctLockedEvent(Date, Intro);
}

inline online::Event* online::FindPlayerEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) FindPlayerEvent(Persona, Room, Online, Address, Stats);
}

inline online::Event* online::PingEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) PingEvent(Text, Ping);
}
#endif


// Out-of-line copies in inline/event_267E18 (#pragma implementation).
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
inline online::Event* online::ChatEvent::clone() const
{
    return new ("ChatEvent", 0x20000000, 0) ChatEvent(Name, Text);
}

inline online::Event* online::tDownEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tDownEvent(Text);
}
#endif


// Out-of-line copies in inline/event_268790 (#pragma implementation).
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
inline online::Event* online::tUserInfoEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0)
        tUserInfoEvent(Unknown008, Unknown028, Unknown048, Unknown148, Unknown14C, Stats);
}
#endif

#endif /* ONLINE_EVENT_H */
