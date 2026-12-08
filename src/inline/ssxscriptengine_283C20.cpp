// Out-of-line copies of the inlines in ssxscriptengine.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00283BE0.
#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("inline/ssxscriptengine_283C20", Reset__t15cCircularBuffer2i5Z13tNISListEntry);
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

INCLUDE_ASM("inline/ssxscriptengine_283C20", __t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
cCircularBuffer<N, T>::cCircularBuffer()
{
    Reset();
}

template cCircularBuffer<5, tNISListEntry>::cCircularBuffer();
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", IsFull__t15cCircularBuffer2i5Z13tNISListEntry);
#ifdef SKIP_ASM
template <int N, class T>
bool cCircularBuffer<N, T>::IsFull()
{
    return mIsFull;
}

template bool cCircularBuffer<5, tNISListEntry>::IsFull();
#endif

INCLUDE_ASM("inline/ssxscriptengine_283C20", IncBufferIndex__t15cCircularBuffer2i5Z13tNISListEntryi);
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

INCLUDE_ASM("inline/ssxscriptengine_283C20", AddToTail__t15cCircularBuffer2i5Z13tNISListEntryR13tNISListEntry);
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

INCLUDE_ASM("inline/ssxscriptengine_283C20", GetNumEntries__t15cCircularBuffer2i5Z13tNISListEntry);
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
