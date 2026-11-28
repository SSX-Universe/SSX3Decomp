#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/Reset", Reset__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
void cCircularBuffer<N, T>::Reset()
{
    mHeadIndex = 0;
    mTailIndex = 0;
    mIsFull = false;
}

template void cCircularBuffer<5, tNISListEntry>::Reset();
#endif
