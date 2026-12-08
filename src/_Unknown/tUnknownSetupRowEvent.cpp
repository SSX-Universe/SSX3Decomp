// The cSetupMan row and setting events' clones, with their vtables and inline destructors.
#include "common.h"
#include "online/setupman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/tUnknownSetupRowEvent", _$_21tUnknownSetupRowEvent);
#ifdef SKIP_ASM
// The inline destructor in online/setupman.h, emitted with the vtable.
#endif

INCLUDE_ASM("_Unknown/tUnknownSetupRowEvent", clone__C21tUnknownSetupRowEvent);
#ifdef SKIP_ASM
// 95%: the field loads land in other registers (see docs/problematic_functions.md).
online::Event* tUnknownSetupRowEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tUnknownSetupRowEvent(Row, Unknown08);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownSetupRowEvent", _$_25tUnknownSetupSettingEvent);
#ifdef SKIP_ASM
// The inline destructor in online/setupman.h, emitted with the vtable.
#endif

INCLUDE_ASM("_Unknown/tUnknownSetupRowEvent", clone__C25tUnknownSetupSettingEvent);
#ifdef SKIP_ASM
// 95%: the field loads land in other registers (see docs/problematic_functions.md).
online::Event* tUnknownSetupSettingEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tUnknownSetupSettingEvent(Row, Value, Unknown08);
}
#endif
