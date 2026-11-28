#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/IncBufferIndex", IncBufferIndex__t15cCircularBuffer2i5Z13tNISListEntryi);
#ifdef SKIP_ASM
template <int N, class T>
int cCircularBuffer<N, T>::IncBufferIndex(int index)
{
    if (index == N - 1) {
        return 0;
    }
    return index + 1;
}

template int cCircularBuffer<5, tNISListEntry>::IncBufferIndex(int);
#endif
