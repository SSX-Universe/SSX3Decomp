// Out-of-line copies of the inlines in memcard.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002D2988.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "memcard.h"
#endif
#include "main/memcard.h"

INCLUDE_ASM("inline/memcard_2D3788", _$_8cMemCard);

INCLUDE_ASM("inline/memcard_2D3788", IsDeviceChanged__8cMemCardi);

INCLUDE_ASM("inline/memcard_2D3788", ClearDeviceChanges__8cMemCardi);

INCLUDE_ASM("inline/memcard_2D3788", SetAllDevicesChanged__8cMemCard);

INCLUDE_ASM("inline/memcard_2D3788", FileExistsError__8cMemCard);
