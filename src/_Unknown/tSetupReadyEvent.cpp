// The cSetupMan ready and unready events' clones, with their vtables and destructors.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "setupman.h"
#endif
#include "online/setupman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/tSetupReadyEvent", _$_16tSetupReadyEvent);
#ifdef SKIP_ASM
// Partial, same behaviour (see docs/problematic_functions.md): the class declares no destructor, so this is the
// implicit one, emitted here with the vtable (#pragma implementation above). Retail calls ~Event out of line;
// ours expands it (the vtable store, then the delete).
#endif

INCLUDE_ASM("_Unknown/tSetupReadyEvent", clone__C16tSetupReadyEvent);
#ifdef SKIP_ASM
online::Event* tSetupReadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupReadyEvent(Unknown08);
}
#endif

INCLUDE_ASM("_Unknown/tSetupReadyEvent", _$_18tSetupUnreadyEvent);
#ifdef SKIP_ASM
// Partial, same behaviour (see docs/problematic_functions.md): the class declares no destructor, so this is the
// implicit one, emitted here with the vtable (#pragma implementation above). Retail calls ~Event out of line;
// ours expands it (the vtable store, then the delete).
#endif

INCLUDE_ASM("_Unknown/tSetupReadyEvent", clone__C18tSetupUnreadyEvent);
#ifdef SKIP_ASM
online::Event* tSetupUnreadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupUnreadyEvent(Unknown08);
}
#endif
