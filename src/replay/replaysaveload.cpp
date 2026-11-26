#include "common.h"
#include "replay/replay.h"

INCLUDE_ASM("replay/replaysaveload", writeBuffered__7cReplay);

INCLUDE_ASM("replay/replaysaveload", writeSetup__7cReplayPci);

INCLUDE_ASM("replay/replaysaveload", getSaveData__7cReplayPP19tReplayMemCardBlockRi);

INCLUDE_ASM("replay/replaysaveload", writeHeaderStart__7cReplay);

INCLUDE_ASM("replay/replaysaveload", writeHeader__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHeader()
{
    writeSetup(WriteTmp, 0x28);
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replaysaveload", writeFrameCount__7cReplay);

INCLUDE_ASM("replay/replaysaveload", writeFramesStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeFramesStart()
{
    WriteFrame = FrameList.getTail();
    if (WriteFrame == SaveFrame) {
        WriteFrame = WriteFrame->Next;
    }
    WriteBlockData = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
    WriteFrameCount = 0;
}
#endif

INCLUDE_ASM("replay/replaysaveload", writeFrames__7cReplay);

INCLUDE_ASM("replay/replaysaveload", writeInputStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeInputStart()
{
    WriteIndex = 0;
    WriteIndexMax = 2;
    WriteCacheSave = 0;
    WriteCmdFrame = 0;
    WriteCmdFrameSize = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replaysaveload", writeInput__7cReplay);

INCLUDE_ASM("replay/replaysaveload", writePadStart__7cReplay);

INCLUDE_ASM("replay/replaysaveload", writePad__7cReplay);

INCLUDE_ASM("replay/replaysaveload", writeCheckSumStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeCheckSumStart()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replaysaveload", writeCheckSum__7cReplay);

INCLUDE_ASM("replay/replaysaveload", load__7cReplayPc);

