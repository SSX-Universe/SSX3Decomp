#ifndef ONLINE_EVENT_H
#define ONLINE_EVENT_H

#include "common.h"

namespace online {

// The base of the online events. Size 0x8; the namespace and class name are from the retail
// symbols.
class Event {
public:
    virtual ~Event();
    virtual Event* clone() const;

    /* 0x0 */ int Type; // copied by clone()
    // vtable pointer at 0x4 (0x004812B0)
};

} // namespace online

#endif /* ONLINE_EVENT_H */
