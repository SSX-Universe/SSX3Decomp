#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_constrain__FPUiPi);
#ifdef SKIP_ASM
void SNDMEMI_constrain(unsigned int* pfreeaddr, int* pfreespace)
{
    if (sndgs.mm->endaddr < *pfreeaddr + *pfreespace) {
        *pfreespace = sndgs.mm->endaddr - *pfreeaddr;
    }
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_init__FPvi);
#ifdef SKIP_ASM
void SNDMEMI_init(void* pheap, int size)
{
    sndgs.mm = static_cast<SNDMEMSTATE*>(pheap);
    sndgs.mm->heapsize = size;
    sndgs.mm->r = reinterpret_cast<SNDMEMREC*>(static_cast<char*>(pheap) + size - sizeof(SNDMEMREC));
    sndgs.mm->pheap = static_cast<char*>(pheap) + sizeof(SNDMEMSTATE);
    sndgs.mm->pheap += 15;
    sndgs.mm->pheap = reinterpret_cast<char*>(reinterpret_cast<unsigned int>(sndgs.mm->pheap) & ~15);
    size -= 15;
    sndgs.mm->endaddr = size - sizeof(SNDMEMSTATE) - sizeof(SNDMEMREC);
    sndgs.mm->lowmark = size;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_restore__Fv);
#ifdef SKIP_ASM
int SNDMEMI_restore()
{
    return SNDMEMI_percentused();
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
    if (sndgs.mm->nummallocs == 0) {
        addr = 0;
        space = sndgs.mm->endaddr;
        SNDMEMI_constrain(&addr, &space);
        if (space >= size) {
            goto found;
        }
        goto fail;
    } else {
        for (i = 0; i > sndgs.mm->nummallocs; i--) {
            rec = &sndgs.mm->r[i];
            if (i == 0) {
                addr = 0;
                space = rec->addr - addr;
            } else {
                prev = &sndgs.mm->r[i + 1];
                addr = prev->addr + prev->size;
                space = rec->addr - addr;
            }
            SNDMEMI_constrain(&addr, &space);
            if (space >= size) {
                for (j = sndgs.mm->nummallocs; j < i; j++) {
                    sndgs.mm->r[j] = sndgs.mm->r[j + 1];
                }
                goto found;
            }
        }
        prev = &sndgs.mm->r[i + 1];
        addr = prev->addr + prev->size;
        space = sndgs.mm->endaddr - addr;
        SNDMEMI_constrain(&addr, &space);
        if (space < size) {
            goto fail;
        }
    }
found:
    rec = &sndgs.mm->r[i];
    rec->addr = addr;
    rec->size = size;
    sndgs.mm->nummallocs--;
    sndgs.mm->endaddr -= sizeof(SNDMEMREC);
    result = sndgs.mm->pheap + addr;
    left = sndgs.mm->endaddr - (addr + size);
    if (left < sndgs.mm->lowmark) {
        sndgs.mm->lowmark = left;
    }
    return result;
fail:
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_free__FPv);
#ifdef SKIP_ASM
void SNDMEMI_free(void* paddr)
{
    unsigned int addr = static_cast<char*>(paddr) - sndgs.mm->pheap;

    for (int i = 0; i > sndgs.mm->nummallocs; i--) {
        SNDMEMREC* rec = sndgs.mm->r + i;
        if (rec->addr == addr) {
            sndgs.mm->nummallocs++;
            sndgs.mm->endaddr += sizeof(SNDMEMREC);
            for (; i > sndgs.mm->nummallocs; i--) {
                sndgs.mm->r[i] = sndgs.mm->r[i - 1];
            }
            return;
        }
    }
}
#endif
