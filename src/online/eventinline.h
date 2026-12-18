#ifndef ONLINE_EVENTINLINE_H
#define ONLINE_EVENTINLINE_H

#include "online/event.h"
#include "bx/memman.h"

// The earlier event destructors inline this body. The later ready and unready events call
// the copy emitted in inline/event_267E18 (see src/inline/README.md).
inline online::Event::~Event() {}
inline online::ErrorEvent::~ErrorEvent() {}
inline online::BuddyErrorEvent::~BuddyErrorEvent() {}
inline online::NetErrorEvent::~NetErrorEvent() {}
inline online::AcctTooYoungEvent::~AcctTooYoungEvent() {}

// The clones (out-of-line copies in inline/event_267E18 and event_268790). They use string literals (the
// allocation tags), so the real build (which links every function from asm) only gets the declarations
// (docs/data_sections.md).
#ifdef SKIP_ASM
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

inline online::Event* online::ChatEvent::clone() const
{
    return new ("ChatEvent", 0x20000000, 0) ChatEvent(Name, Text);
}

inline online::Event* online::tDownEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tDownEvent(Text);
}

inline online::Event* online::tUserInfoEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0)
        tUserInfoEvent(Unknown008, Unknown028, Unknown048, Unknown148, Unknown14C, Stats);
}
#endif

#endif
