#include "common.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_00270E68", initSave__7cReplay);
#ifdef SKIP_ASM
void cReplay::initSave()
{
    allocSaveSpace();
    WriteState = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteSize = 0;
    WriteData = 0;
    WriteIndex = 0;
    WriteIndexMax = 0;
    WriteFrame = 0;
    WriteBlockData = 0;
    WriteBlockDataSize = 0;
    WriteCmdFrame = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    WriteCheckSum.Size = 0;
    WriteCheckSum.CheckSum = 0xDEADBEEF;
}
#endif
