#include "common.h"
#include "render/bxps2tex.h"
#include "eeasm.h"
#include "render/ps2scratchpad.h"

#ifdef SKIP_ASM
void* gpScratchpadWork; // a gp-addressed common
#endif

INCLUDE_ASM("render/ps2scratchpad", SetMode__15tScratchpadRingi);
#ifdef SKIP_ASM
void waitToScratchpad(); // unnamed (_Unknown): waits for the toSPR DMA channel

// Unnamed: switches the ring to a mode (its buffer count and size) and lays the buffers out in the scratchpad.
void tScratchpadRing::SetMode(int mode)
{
    if (Unknown00 == mode) {
        return;
    }
    Unknown00 = mode;
    switch (mode) {
    case 1:
        BufferCount = 1;
        break;
    case 2:
        BufferCount = 2;
        break;
    case 3:
        BufferCount = 2;
        break;
    case 4:
        BufferCount = 2;
        break;
    case 5:
        BufferCount = 2;
        break;
    case 6:
    case 7:
        BufferCount = 3;
        break;
    }
    Unknown08 = 0;
    mDMABlock = 0;
    switch (mode) {
    case 1:
        mBlockSize = 0x400;
        break;
    case 2:
        mBlockSize = 0x200;
        break;
    case 3:
        mBlockSize = 0x1C0;
        break;
    case 4:
        mBlockSize = 0x180;
        break;
    case 6:
        mBlockSize = 0x140;
        break;
    case 5:
    case 7:
        mBlockSize = 0x100;
        break;
    }
    for (int i = 0; i < BufferCount; i++) {
        mBlockAddr[i] = reinterpret_cast<char*>(0x70000000 + mBlockSize * i * 16);
        DestAddrs[i] = 0;
        Sizes[i] = 0;
    }
    int total = mBlockSize * BufferCount;
    if (total < 0x400) {
        gpScratchpadWork = reinterpret_cast<void*>(0x70000000 + total * 16);
    } else {
        gpScratchpadWork = 0;
    }
    waitFromScratchpad();
    waitToScratchpad();
}
#endif

INCLUDE_ASM("render/ps2scratchpad", GetBuffer__15tScratchpadRingPcii);
#ifdef SKIP_ASM
char* tScratchpadRing::GetBuffer(char* dest, int size, int flags)
{
    if (flags & 4) {
        waitFromScratchpad();
    }
    if (size < 0) {
        size = mBlockSize;
    } else {
        size >>= 4;
    }
    int slot = Unknown08++;
    Unknown08 %= BufferCount;
    DestAddrs[slot] = dest;
    Sizes[slot] = size;
    return mBlockAddr[slot];
}
#endif

INCLUDE_ASM("render/ps2scratchpad", Load__15tScratchpadRingPcii);
#ifdef SKIP_ASM
char* tScratchpadRing::Load(char* source, int size, int flags)
{
    char* buffer = GetBuffer(source, size, 0);
    dmaToScratchpad(source, buffer, size >> 4, flags);
    return buffer;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", FlushAll__15tScratchpadRingi);
#ifdef SKIP_ASM
char* tScratchpadRing::FlushAll(int flags)
{
    return Flush(Sizes[mDMABlock] << 4, flags);
}
#endif

INCLUDE_ASM("render/ps2scratchpad", Flush__15tScratchpadRingii);
#ifdef SKIP_ASM
char* tScratchpadRing::Flush(int size, int flags)
{
    if (size == 0) {
        if (flags & 6) {
            waitFromScratchpad();
        }
        char* dest = DestAddrs[mDMABlock];
        Next();
        return dest;
    }
    size >>= 4;
    EE_SYNC();
    dmaFromScratchpad(mBlockAddr[mDMABlock], DestAddrs[mDMABlock], size, flags);
    char* end = DestAddrs[mDMABlock] + (size << 4);
    mDMABlock = (mDMABlock + 1) % BufferCount;
    return end;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", FlushTo__15tScratchpadRingPci);
#ifdef SKIP_ASM
char* tScratchpadRing::FlushTo(char* end, int flags)
{
    int size = end - mBlockAddr[mDMABlock];
    return Flush(size + (-size & 0xF), flags);
}
#endif

INCLUDE_ASM("render/ps2scratchpad", Next__15tScratchpadRing);
#ifdef SKIP_ASM
void tScratchpadRing::Next()
{
    mDMABlock = (mDMABlock + 1) % BufferCount;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", GetDestEnd__15tScratchpadRingPc);
#ifdef SKIP_ASM
char* tScratchpadRing::GetDestEnd(char* end)
{
    int size = end - mBlockAddr[mDMABlock];
    return DestAddrs[mDMABlock] + ((size + (-size & 0xF)) >> 4 << 4);
}
#endif

INCLUDE_ASM("render/ps2scratchpad", loadScratchpad__FPvii);
#ifdef SKIP_ASM
void* loadScratchpad(void* ptr, int size, int mode)
{
    dmaToScratchpad(ptr, gpScratchpadWork, size >> 4, mode);
    return gpScratchpadWork;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", storeScratchpad__FPvii);
#ifdef SKIP_ASM
void storeScratchpad(void* ptr, int size, int mode)
{
    dmaFromScratchpad(gpScratchpadWork, ptr, size >> 4, mode);
}
#endif

INCLUDE_ASM("render/ps2scratchpad", waitFromScratchpad__Fv);
#ifdef SKIP_ASM
void waitFromScratchpad()
{
    // D8_CHCR: wait for the channel's STR bit to clear.
    while (*reinterpret_cast<volatile int*>(0x1000D000) & 0x100) {
    }
}
#endif

INCLUDE_ASM("render/ps2scratchpad", waitToScratchpad__Fv);
#ifdef SKIP_ASM
// Waits while bit 8 of the hardware register at 0x1000D400 is set.
void waitToScratchpad()
{
    while (*(volatile unsigned int*)0x1000D400 & 0x100) {
    }
}
#endif

#ifdef SKIP_ASM
// .sdata at this point of the file in retail (the linked build takes it from the asm piece).
tScratchpadRing* SPRMan = &gScratchpadRing;
#endif
