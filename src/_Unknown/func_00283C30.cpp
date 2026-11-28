#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/func_00283C30", __t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
cCircularBuffer<N, T>::cCircularBuffer()
{
    Reset();
}

template cCircularBuffer<5, tNISListEntry>::cCircularBuffer();
#endif
