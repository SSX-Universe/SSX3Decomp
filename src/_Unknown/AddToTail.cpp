#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/AddToTail", AddToTail__t15cCircularBuffer2i5Z13tNISListEntryR13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
bool cCircularBuffer<N, T>::AddToTail(T& entry)
{
    if (IsFull()) {
        return false;
    }
    mBuffer[mTailIndex] = entry;
    mTailIndex = IncBufferIndex(mTailIndex);
    if (mTailIndex == mHeadIndex) {
        mIsFull = true;
    }
    return true;
}

template bool cCircularBuffer<5, tNISListEntry>::AddToTail(tNISListEntry&);
#endif
