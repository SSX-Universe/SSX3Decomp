#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/IsEmpty", IsEmpty__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
bool cCircularBuffer<N, T>::IsEmpty()
{
    return mTailIndex == mHeadIndex && !mIsFull;
}

template bool cCircularBuffer<5, tNISListEntry>::IsEmpty();
#endif
