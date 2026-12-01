#ifndef ONLINE_EVENT_H
#define ONLINE_EVENT_H

#include "common.h"
#include "bx/bxstring.h"

namespace online {

// The base of the online events. Size 0x8; the namespace and class name are from the retail
// symbols.
class Event {
public:
    Event(int type) : Type(type) {}
    virtual ~Event();
    virtual Event* clone() const;

    /* 0x0 */ int Type; // copied by clone()
    // vtable pointer at 0x4 (0x004812B0)
};

// The other events (names from the July 17 prototype's .gnu.linkonce sections, matched to retail by the order
// of their destructor/clone pairs, which July 17 emits in reverse, and by the clone's size and type):
//   ErrorEvent (0xC, type 0x102), BuddyErrorEvent (0xC, 0x102), NetErrorEvent (0xC, 0x116),
//   AcctTooYoungEvent (0x10, 0x102), AcctLockedEvent (0x14, 0x102, two strings), FindPlayerEvent (0x2C, 0xE3).
// Retail adds two classes July 17 lacks: 0x2680A8 (0x10, type 0xDE, two strings) and 0x2683F0 (0x10, 0x102, one
// string). Their layouts and hierarchy aren't declared yet.

// A lobby request that failed (type 0x102), with the lobby's error code. Size 0xC.
class ErrorEvent : public Event {
public:
    ErrorEvent(int error) : Event(0x102), Error(error) {}
    virtual ~ErrorEvent();
    virtual Event* clone() const;

    /* 0x8 */ int Error;
};

// A news event (type 0xE2). Size 0xC.
class NewsEvent : public Event {
public:
    NewsEvent(const char* text) : Event(0xE2), Text(text) {}
    virtual ~NewsEvent();
    virtual Event* clone() const;

    /* 0x8 */ cBXString Text;
};

// A ping event (type 0xE5). Size 0x10.
class PingEvent : public Event {
public:
    PingEvent(const char* text, int value) : Event(0xE5), Text(text), Unknown0C(value) {}
    virtual ~PingEvent();
    virtual Event* clone() const;

    /* 0x8 */ cBXString Text;
    /* 0xC */ int Unknown0C;
};

} // namespace online

// The event behind type 0xEC (a challenge from another player, going by how the debug lobby uses it). Only the
// player's name is known; the class name and size aren't.
struct tUnknownChallengeEvent : public online::Event {
    tUnknownChallengeEvent(const char* player) : online::Event(0xEC), Player(player) {}

    /* 0x8 */ cBXString Player;
};

#endif /* ONLINE_EVENT_H */
