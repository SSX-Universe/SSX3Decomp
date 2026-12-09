#include "common.h"
#include "render/bxps2tex.h"
#include "eeasm.h"
#include "render/ps2scratchpad.h"

INCLUDE_ASM("render/ps2scratchpad", func_0038F300__22tUnknownScratchpadRingi);
#ifdef SKIP_ASM
void func_0038F7B0(); // unnamed (_Unknown): waits for the toSPR DMA channel

// Unnamed: switches the ring to a mode (its buffer count and size) and lays the buffers out in the scratchpad.
void tUnknownScratchpadRing::func_0038F300(int mode)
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
        D_004A5B84 = reinterpret_cast<void*>(0x70000000 + total * 16);
    } else {
        D_004A5B84 = 0;
    }
    func_0038F768();
    func_0038F7B0();
}
#endif

INCLUDE_ASM("render/ps2scratchpad", func_0038F460__22tUnknownScratchpadRingPcii);
#ifdef SKIP_ASM
char* tUnknownScratchpadRing::func_0038F460(char* dest, int size, int flags)
{
    if (flags & 4) {
        func_0038F768();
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

INCLUDE_ASM("render/ps2scratchpad", func_0038F4F8__22tUnknownScratchpadRingPcii);
#ifdef SKIP_ASM
char* tUnknownScratchpadRing::func_0038F4F8(char* source, int size, int flags)
{
    char* buffer = func_0038F460(source, size, 0);
    func_00371D10(source, buffer, size >> 4, flags);
    return buffer;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", func_0038F560__22tUnknownScratchpadRingi);
#ifdef SKIP_ASM
char* tUnknownScratchpadRing::func_0038F560(int flags)
{
    return func_0038F598(Sizes[CurBuffer] << 4, flags);
}
#endif

INCLUDE_ASM("render/ps2scratchpad", func_0038F598__22tUnknownScratchpadRingii);
#ifdef SKIP_ASM
char* tUnknownScratchpadRing::func_0038F598(int size, int flags)
{
    if (size == 0) {
        if (flags & 6) {
            func_0038F768();
        }
        char* dest = DestAddrs[CurBuffer];
        func_0038F6A8();
        return dest;
    }
    size >>= 4;
    EE_SYNC();
    func_00371DD8(ScratchpadBuffers[CurBuffer], DestAddrs[CurBuffer], size, flags);
    char* end = DestAddrs[CurBuffer] + (size << 4);
    CurBuffer = (CurBuffer + 1) % BufferCount;
    return end;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", func_0038F668__22tUnknownScratchpadRingPci);
#ifdef SKIP_ASM
char* tUnknownScratchpadRing::func_0038F668(char* end, int flags)
{
    int size = end - ScratchpadBuffers[CurBuffer];
    return func_0038F598(size + (-size & 0xF), flags);
}
#endif

INCLUDE_ASM("render/ps2scratchpad", func_0038F6A8__22tUnknownScratchpadRing);
#ifdef SKIP_ASM
void tUnknownScratchpadRing::func_0038F6A8()
{
    CurBuffer = (CurBuffer + 1) % BufferCount;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", func_0038F6D0__22tUnknownScratchpadRingPc);
#ifdef SKIP_ASM
char* tUnknownScratchpadRing::func_0038F6D0(char* end)
{
    int size = end - ScratchpadBuffers[CurBuffer];
    return DestAddrs[CurBuffer] + ((size + (-size & 0xF)) >> 4 << 4);
}
#endif

INCLUDE_ASM("render/ps2scratchpad", func_0038F708__FPvii);
#ifdef SKIP_ASM
void* func_0038F708(void* ptr, int size, int mode)
{
    func_00371D10(ptr, D_004A5B84, size >> 4, mode);
    return D_004A5B84;
}
#endif

INCLUDE_ASM("render/ps2scratchpad", func_0038F738__FPvii);
#ifdef SKIP_ASM
void func_0038F738(void* ptr, int size, int mode)
{
    func_00371DD8(D_004A5B84, ptr, size >> 4, mode);
}
#endif

INCLUDE_ASM("render/ps2scratchpad", func_0038F768__Fv);
#ifdef SKIP_ASM
void func_0038F768()
{
    // D8_CHCR: wait for the channel's STR bit to clear.
    while (*reinterpret_cast<volatile int*>(0x1000D000) & 0x100) {
    }
}
#endif

