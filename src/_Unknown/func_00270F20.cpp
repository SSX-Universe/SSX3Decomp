#include "common.h"
#include "replay/replay.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00270F20", allocSaveSpace__7cReplay);
#ifdef SKIP_ASM
// The buffers a replay save writes through: one memory card block (a scalar new of tReplayMemCardBlock on the PSP,
// 16KB, a type not declared here yet) and the temporary write buffer.
void cReplay::allocSaveSpace()
{
    WriteBlock = static_cast<char*>(operator new(0x4000, "WriteBlock", 0x20000000, 0));
    WriteTmp = new ("WriteTmp", 0x20000000, 0) char[0xC800];
}
#endif
