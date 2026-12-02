#include "common.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_00270F78", purgeSaveSpace__7cReplay);
#ifdef SKIP_ASM
// Frees the memory card write buffers.
void cReplay::purgeSaveSpace()
{
    delete WriteBlock;
    if (WriteTmp) {
        delete[] WriteTmp;
    }
    WriteBlock = 0;
    WriteTmp = 0;
}
#endif
