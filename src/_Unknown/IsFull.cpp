#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/IsFull", IsFull__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
bool cCircularBuffer<N, T>::IsFull()
{
    return mIsFull;
}

template bool cCircularBuffer<5, tNISListEntry>::IsFull();
#endif
