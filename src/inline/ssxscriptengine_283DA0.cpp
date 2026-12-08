// Out-of-line copies of the inlines in ssxscriptengine.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00283D70.
#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("inline/ssxscriptengine_283DA0", IsEmpty__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
bool cCircularBuffer<N, T>::IsEmpty()
{
    return mTailIndex == mHeadIndex && !mIsFull;
}

template bool cCircularBuffer<5, tNISListEntry>::IsEmpty();
#endif

INCLUDE_ASM("inline/ssxscriptengine_283DA0", RemoveFromHead__t15cCircularBuffer2i5Z13tNISListEntryP13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
bool cCircularBuffer<N, T>::RemoveFromHead(T* entry)
{
    if (IsEmpty()) {
        return false;
    }
    mIsFull = false;
    if (entry) {
        *entry = mBuffer[mHeadIndex];
    }
    mHeadIndex = IncBufferIndex(mHeadIndex);
    return true;
}

template bool cCircularBuffer<5, tNISListEntry>::RemoveFromHead(tNISListEntry*);
#endif
