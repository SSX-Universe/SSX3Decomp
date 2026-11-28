#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/func_00283D70", __vc__t15cCircularBuffer2i5Z13tNISListEntryi);
#ifdef SKIP_ASM
template <int N, class T>
T& cCircularBuffer<N, T>::operator[](int index)
{
    return mBuffer[(mHeadIndex + index) % N];
}

template tNISListEntry& cCircularBuffer<5, tNISListEntry>::operator[](int);
#endif
