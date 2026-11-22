#include "common.h"
#include "main/sectionman.h"

INCLUDE_ASM("main/sectionman", func_0022E228);

INCLUDE_ASM("main/sectionman", func_0022E278);

INCLUDE_ASM("main/sectionman", func_0022E288);

INCLUDE_ASM("main/sectionman", func_0022E298);

INCLUDE_ASM("main/sectionman", getNextActiveEvent__11cSectionManP16tSectionManEvent);
#ifdef SKIP_ASM
// Walks the active event list: pass 0 to get the first event.
tSectionManEvent* cSectionMan::getNextActiveEvent(tSectionManEvent* event)
{
    if (event) {
        return event->pNext;
    }
    return m_pActiveEventList;
}
#endif

