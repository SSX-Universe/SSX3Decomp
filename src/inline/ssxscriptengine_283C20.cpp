// Out-of-line copies of the inlines in ssxscriptengine.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00283BE0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ssxscriptengine.h"
#endif
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("inline/ssxscriptengine_283C20", Reset__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template void cCircularBuffer<5, tNISListEntry>::Reset();
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", __t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template cCircularBuffer<5, tNISListEntry>::cCircularBuffer();
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", IsFull__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template bool cCircularBuffer<5, tNISListEntry>::IsFull();
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", IncBufferIndex__t15cCircularBuffer2i5Z13tNISListEntryi);
#ifdef SKIP_ASM
template int cCircularBuffer<5, tNISListEntry>::IncBufferIndex(int);
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", AddToTail__t15cCircularBuffer2i5Z13tNISListEntryR13tNISListEntry);
#ifdef SKIP_ASM
template bool cCircularBuffer<5, tNISListEntry>::AddToTail(tNISListEntry&);
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", GetNumEntries__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template int cCircularBuffer<5, tNISListEntry>::GetNumEntries();
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", __vc__t15cCircularBuffer2i5Z13tNISListEntryi);
#ifdef SKIP_ASM
template tNISListEntry& cCircularBuffer<5, tNISListEntry>::operator[](int);
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", IsEmpty__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template bool cCircularBuffer<5, tNISListEntry>::IsEmpty();
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", RemoveFromHead__t15cCircularBuffer2i5Z13tNISListEntryP13tNISListEntry);
#ifdef SKIP_ASM
template bool cCircularBuffer<5, tNISListEntry>::RemoveFromHead(tNISListEntry*);
#endif
