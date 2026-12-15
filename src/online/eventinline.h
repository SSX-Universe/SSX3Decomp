#ifndef ONLINE_EVENTINLINE_H
#define ONLINE_EVENTINLINE_H

#include "online/event.h"

// The earlier event destructors inline this body. The later ready and unready events call
// the copy emitted in inline/event_267E18 (see src/inline/README.md).
inline online::Event::~Event() {}
inline online::ErrorEvent::~ErrorEvent() {}
inline online::BuddyErrorEvent::~BuddyErrorEvent() {}
inline online::NetErrorEvent::~NetErrorEvent() {}
inline online::AcctTooYoungEvent::~AcctTooYoungEvent() {}

#endif
