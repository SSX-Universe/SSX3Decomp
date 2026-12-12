#include "common.h"
#include "render/bxps2tex.h"
#include "eeasm.h"
#include "render/ps2scratchpad.h"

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
    CurBuffer = 0;
    switch (mode) {
    case 1:
        DefaultSize = 0x400;
        break;
    case 2:
        DefaultSize = 0x200;
        break;
    case 3:
        DefaultSize = 0x1C0;
        break;
    case 4:
        DefaultSize = 0x180;
        break;
    case 6:
        DefaultSize = 0x140;
        break;
    case 5:
    case 7:
        DefaultSize = 0x100;
        break;
    }
    for (int i = 0; i < BufferCount; i++) {
        ScratchpadBuffers[i] = reinterpret_cast<char*>(0x70000000 + DefaultSize * i * 16);
        DestAddrs[i] = 0;
        Sizes[i] = 0;
    }
    int total = DefaultSize * BufferCount;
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
        size = DefaultSize;
    } else {
        size >>= 4;
    }
    int slot = Unknown08++;
    Unknown08 %= BufferCount;
    DestAddrs[slot] = dest;
    Sizes[slot] = size;
    return ScratchpadBuffers[slot];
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
    return Flush(Sizes[CurBuffer] << 4, flags);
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
        char* dest = DestAddrs[CurBuffer];
        Next();
        return dest;
    }
    size >>= 4;
    EE_SYNC();
    dmaFromScratchpad(ScratchpadBuffers[CurBuffer], DestAddrs[CurBuffer], size, flags);
    char* end = DestAddrs[CurBuffer] + (size << 4);
    CurBuffer = (CurBuffer + 1) % BufferCount;
    return end;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", FlushTo__15tScratchpadRingPci);
#ifdef SKIP_ASM
char* tScratchpadRing::FlushTo(char* end, int flags)
{
    int size = end - ScratchpadBuffers[CurBuffer];
    return Flush(size + (-size & 0xF), flags);
}
#endif

INCLUDE_ASM("render/ps2scratchpad", Next__15tScratchpadRing);
#ifdef SKIP_ASM
void tScratchpadRing::Next()
{
    CurBuffer = (CurBuffer + 1) % BufferCount;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", GetDestEnd__15tScratchpadRingPc);
#ifdef SKIP_ASM
char* tScratchpadRing::GetDestEnd(char* end)
{
    int size = end - ScratchpadBuffers[CurBuffer];
    return DestAddrs[CurBuffer] + ((size + (-size & 0xF)) >> 4 << 4);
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
