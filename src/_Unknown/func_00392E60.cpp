#include "common.h"
#include "_Unknown/tUnknownVifPacket.h"

INCLUDE_ASM("_Unknown/func_00392E60", openUnpack__17tUnknownVifPacketiiii);
#ifdef SKIP_ASM
void tUnknownVifPacket::openUnpack(int writeLength, int cycleLength, int format, int vuAddr)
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
