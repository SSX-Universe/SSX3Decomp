#include "common.h"
#include "_Unknown/tVifPacket.h"

INCLUDE_ASM("render/vifpacket", openUnpack__10tVifPacketiiii);
#ifdef SKIP_ASM
void tVifPacket::openUnpack(int writeLength, int cycleLength, int format, int vuAddr)
{
    char* ptr = Ptr;
    UnpackStart = ptr;
    UnpackOpen = 1;
    CycleLength = cycleLength;
    VuAddr = vuAddr;
    WriteLength = writeLength;
    Format = format;
    UseTops = vuAddr != 0;
    Ptr = ptr + 0x10;
}
#endif

INCLUDE_ASM("render/vifpacket", closeUnpack__10tVifPacketi);
#ifdef SKIP_ASM
// The STCYCL/UNPACK word pair's second word: the VU address (low 16 bits), the element count, the FLG bit when the
// address was nonzero and the format, as the high word.
static inline long PackUnpackWord(int vuAddr, int count, int useTops, int format, int flagBit)
{
    return (long)(vuAddr | ((count << 16) | (useTops ? flagBit : 0)) | ((format | 0x60) << 24)) << 32;
}

// Closes the unpack block openUnpack opened: writes its STCYCL and UNPACK codes at the block start. A negative count
// takes the element count from the bytes written since the start (less the 16 byte header) divided by the format's
// element size, then scaled by the larger over the smaller of the cycle lengths (devvy: vifPacket_closeUnpack).
void tVifPacket::closeUnpack(int count)
{
    int n;
    int requested = count;
    if (requested < 0) {
        n = Ptr - UnpackStart - 16;
        switch (Format) {
        case 0:
            n /= 4;
            break;
        case 1:
            n /= 2;
            break;
        case 4:
            n /= 8;
            break;
        case 5:
            n /= 4;
            break;
        case 6:
            n /= 2;
            break;
        case 8:
            n /= 12;
            break;
        case 9:
            n /= 6;
            break;
        case 10:
            n /= 3;
            break;
        case 12:
            n /= 16;
            break;
        case 13:
            n /= 8;
            break;
        case 14:
            n /= 4;
            break;
        case 15:
            n /= 2;
            break;
        }
        int low = WriteLength < CycleLength ? WriteLength : CycleLength;
        int high = CycleLength < WriteLength ? WriteLength : CycleLength;
        n = n / low * high;
    } else {
        n = requested;
    }
    n &= 0xFF;
    UnpackOpen = 0;
    *(long*)UnpackStart = (long)(CycleLength | (WriteLength << 8) | 0x1000000) << 32;
    long* unpackWord = (long*)(UnpackStart + 8);
    *unpackWord = PackUnpackWord(VuAddr, n, UseTops, Format, 0x8000);
}
#endif
