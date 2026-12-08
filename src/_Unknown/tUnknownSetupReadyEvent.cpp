// The cSetupMan ready and unready events' clones, with their vtables and destructors.
#include "common.h"
#include "online/setupman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/tUnknownSetupReadyEvent", _$_23tUnknownSetupReadyEvent);
#ifdef SKIP_ASM
// Calls ~Event out of line instead of expanding it; not reproduced yet (see docs/problematic_functions.md).
#endif

INCLUDE_ASM("_Unknown/tUnknownSetupReadyEvent", clone__C23tUnknownSetupReadyEvent);
#ifdef SKIP_ASM
online::Event* tUnknownSetupReadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tUnknownSetupReadyEvent(Unknown08);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownSetupReadyEvent", _$_25tUnknownSetupUnreadyEvent);
#ifdef SKIP_ASM
// Calls ~Event out of line instead of expanding it; not reproduced yet (see docs/problematic_functions.md).
#endif

INCLUDE_ASM("_Unknown/tUnknownSetupReadyEvent", clone__C25tUnknownSetupUnreadyEvent);
#ifdef SKIP_ASM
online::Event* tUnknownSetupUnreadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tUnknownSetupUnreadyEvent(Unknown08);
}
#endif
