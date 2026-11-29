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

#endif /* ONLINE_EVENT_H */
