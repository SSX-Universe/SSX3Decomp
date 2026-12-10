// The cSetupMan ready and unready events' clones, with their vtables and destructors.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "setupman.h"
#endif
#include "online/setupman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/tUnknownSetupReadyEvent", _$_23tUnknownSetupReadyEvent);
#ifdef SKIP_ASM
// Partial, same behaviour (see docs/problematic_functions.md): the class declares no destructor, so this is the
// implicit one, emitted here with the vtable (#pragma implementation above). Retail calls ~Event out of line;
// ours expands it (the vtable store, then the delete).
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
// Partial, same behaviour (see docs/problematic_functions.md): the class declares no destructor, so this is the
// implicit one, emitted here with the vtable (#pragma implementation above). Retail calls ~Event out of line;
// ours expands it (the vtable store, then the delete).
#endif

INCLUDE_ASM("_Unknown/tUnknownSetupReadyEvent", clone__C25tUnknownSetupUnreadyEvent);
#ifdef SKIP_ASM
online::Event* tUnknownSetupUnreadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tUnknownSetupUnreadyEvent(Unknown08);
}
#endif
