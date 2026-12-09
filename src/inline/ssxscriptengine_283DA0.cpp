// Out-of-line copies of the inlines in ssxscriptengine.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00283D70.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ssxscriptengine.h"
#endif
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("inline/ssxscriptengine_283DA0", IsEmpty__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template bool cCircularBuffer<5, tNISListEntry>::IsEmpty();
#endif

INCLUDE_ASM("inline/ssxscriptengine_283DA0", RemoveFromHead__t15cCircularBuffer2i5Z13tNISListEntryP13tNISListEntry);
#ifdef SKIP_ASM
template bool cCircularBuffer<5, tNISListEntry>::RemoveFromHead(tNISListEntry*);
#endif
