#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_constrain__FPUiPi);
#ifdef SKIP_ASM
void SNDMEMI_constrain(unsigned int* addr, int* size)
{
    if (D_0050A8E8.mm->endaddr < *addr + *size) {
        *size = D_0050A8E8.mm->endaddr - *addr;
    }
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_init__FPvi);
#ifdef SKIP_ASM
void SNDMEMI_init(void* heap, int size)
{
    D_0050A8E8.mm = static_cast<SNDMEMSTATE*>(heap);
    D_0050A8E8.mm->heapsize = size;
    D_0050A8E8.mm->r = reinterpret_cast<SNDMEMREC*>(static_cast<char*>(heap) + size - sizeof(SNDMEMREC));
    D_0050A8E8.mm->pheap = static_cast<char*>(heap) + sizeof(SNDMEMSTATE);
    D_0050A8E8.mm->pheap += 15;
    D_0050A8E8.mm->pheap = reinterpret_cast<char*>(reinterpret_cast<unsigned int>(D_0050A8E8.mm->pheap) & ~15);
    size -= 15;
    D_0050A8E8.mm->endaddr = size - sizeof(SNDMEMSTATE) - sizeof(SNDMEMREC);
    D_0050A8E8.mm->lowmark = size;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_restore__Fv);
#ifdef SKIP_ASM
int SNDMEMI_restore()
{
    return func_003C6240();
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_allocz__Fi);
#ifdef SKIP_ASM
// Takes the highest gap between two allocations that is big enough, else the space above the last one.
// The PSP debug build has this shape: rec and prev are function-wide (the block after the loop reuses prev, found
// reuses rec), and both failures go to one fail block (which the PSP fills with an out-of-memory dump).
void* SNDMEMI_allocz(int size)
{
    SNDMEMREC* rec;
    SNDMEMREC* prev;
    char* result;
    int space;
    unsigned int addr;
    int left;
    int i = 0;
    int j;

    size += 15;
    size &= ~15;
    if (D_0050A8E8.mm->nummallocs == 0) {
        addr = 0;
        space = D_0050A8E8.mm->endaddr;
        SNDMEMI_constrain(&addr, &space);
        if (space >= size) {
            goto found;
        }
        goto fail;
    } else {
        for (i = 0; i > D_0050A8E8.mm->nummallocs; i--) {
            rec = &D_0050A8E8.mm->r[i];
            if (i == 0) {
                addr = 0;
                space = rec->addr - addr;
            } else {
                prev = &D_0050A8E8.mm->r[i + 1];
                addr = prev->addr + prev->size;
                space = rec->addr - addr;
            }
            SNDMEMI_constrain(&addr, &space);
            if (space >= size) {
                for (j = D_0050A8E8.mm->nummallocs; j < i; j++) {
                    D_0050A8E8.mm->r[j] = D_0050A8E8.mm->r[j + 1];
                }
                goto found;
            }
        }
        prev = &D_0050A8E8.mm->r[i + 1];
        addr = prev->addr + prev->size;
        space = D_0050A8E8.mm->endaddr - addr;
        SNDMEMI_constrain(&addr, &space);
        if (space < size) {
            goto fail;
        }
    }
found:
    rec = &D_0050A8E8.mm->r[i];
    rec->addr = addr;
    rec->size = size;
    D_0050A8E8.mm->nummallocs--;
    D_0050A8E8.mm->endaddr -= sizeof(SNDMEMREC);
    result = D_0050A8E8.mm->pheap + addr;
    left = D_0050A8E8.mm->endaddr - (addr + size);
    if (left < D_0050A8E8.mm->lowmark) {
        D_0050A8E8.mm->lowmark = left;
    }
    return result;
fail:
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_free__FPv);
#ifdef SKIP_ASM
void SNDMEMI_free(void* handle)
{
    unsigned int addr = static_cast<char*>(handle) - D_0050A8E8.mm->pheap;

    for (int i = 0; i > D_0050A8E8.mm->nummallocs; i--) {
        SNDMEMREC* rec = D_0050A8E8.mm->r + i;
        if (rec->addr == addr) {
            D_0050A8E8.mm->nummallocs++;
            D_0050A8E8.mm->endaddr += sizeof(SNDMEMREC);
            for (; i > D_0050A8E8.mm->nummallocs; i--) {
                D_0050A8E8.mm->r[i] = D_0050A8E8.mm->r[i - 1];
            }
            return;
        }
    }
}
#endif
