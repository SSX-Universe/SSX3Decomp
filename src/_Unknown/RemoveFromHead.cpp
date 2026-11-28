#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/RemoveFromHead", RemoveFromHead__t15cCircularBuffer2i5Z13tNISListEntryP13tNISListEntry);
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
