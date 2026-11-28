#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/GetNumEntries", GetNumEntries__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
int cCircularBuffer<N, T>::GetNumEntries()
{
    if (IsFull()) {
        return N;
    }
    int count = mTailIndex - mHeadIndex;
    if (count < 0) {
        count += N;
    }
    return count;
}

template int cCircularBuffer<5, tNISListEntry>::GetNumEntries();
#endif
