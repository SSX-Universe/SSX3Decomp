#ifndef ONLINE_SETUPMANINLINE_H
#define ONLINE_SETUPMANINLINE_H

#include "online/setupman.h"
#include "bx/memman.h"

// The setup events' clones: out-of-line copies in inline/setupman_268658 (row, setting) and inline/setupman_269008
// (ready, unready). Kept out of online/setupman.h because of their "NetEvent" allocation tag: EE GCC 2.95 writes the
// string literals of every inline body it parses into the unit's .rodata, and retail has none in the units that
// include setupman.h (online/setupman, lobbyman, the fe net screens). The real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
inline online::Event* tSetupRowEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupRowEvent(Unknown08, Row);
}

inline online::Event* tSetupSettingEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupSettingEvent(Unknown08, Row, Value);
}

inline online::Event* tSetupReadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupReadyEvent(Unknown08);
}

inline online::Event* tSetupUnreadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupUnreadyEvent(Unknown08);
}
#endif

#endif
