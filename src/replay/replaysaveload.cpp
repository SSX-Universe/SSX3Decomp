#include "common.h"
#include "realmem.h"
#include "replay/replay.h"
#include "be/be.h"
#include "ai/ai.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("replay/replaysaveload", writeBuffered__7cReplay);
#ifdef SKIP_ASM
// Copies as much of the queued data into the 16KB write buffer as still fits.
void cReplay::writeBuffered()
{
    if (WriteSrc && WriteSrcSize > 0) {
        int size = WriteSrcSize <? (0x4000 - WriteSize);
        if (size > 0) {
            MEM_copy(WriteData, WriteSrc, size);
            WriteData += size;
            WriteSrc += size;
            WriteSrcSize -= size;
            WriteSize += size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replaysaveload", writeSetup__7cReplayPci);
#ifdef SKIP_ASM
// Queues size bytes from src for writing, adding them to the checksum.
void cReplay::writeSetup(char* src, int size)
{
    WriteCheckSum.Size += size;
    for (int i = 0; i < size; i++) {
        WriteCheckSum.CheckSum += src[i];
    }
    WriteSrc = src;
    WriteSrcSize = size;
    WriteSaveSize += size;
}
#endif

INCLUDE_ASM("replay/replaysaveload", getSaveData__7cReplayPP19tReplayMemCardBlockRi);

INCLUDE_ASM("replay/replaysaveload", writeHeaderStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHeaderStart()
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(WriteTmp);
    header->NumSaveFrames = writeFrameCount();
    header->SaveFrameTicks = SaveFrameTicks;
    header->ReplayError = ReplayError;
    header->RecordTick = RecordTick;
    header->EndRecordTick = EndRecordTick;
    header->Players = SSXApp->getGame()->getAI()->getNumPlayers();
    header->Version = 0xABCD0002;
    SSXApp->getGame()->getAI()->getPodiumActorList(header->PodiumActorList);
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replaysaveload", writeHeader__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHeader()
{
    writeSetup(WriteTmp, 0x28);
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replaysaveload", writeFrameCount__7cReplay);
#ifdef SKIP_ASM
// The number of recorded frames to save. Skipping the saved frame also steps past the frame after it, which
// is then not counted either (the PSP build does the same).
int cReplay::writeFrameCount()
{
    WriteFrame = FrameList.getTail();
    int count = 0;
    while (WriteFrame) {
        if (WriteFrame == SaveFrame) {
            WriteFrame = WriteFrame->Next;
        } else {
            count++;
        }
        if (WriteFrame) {
            WriteFrame = WriteFrame->Next;
        }
    }
    return count;
}
#endif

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
#ifdef SKIP_ASM
// Clears the staging buffer and works out how much padding brings the save up to its full size.
void cReplay::writePadStart()
{
    MEM_fill(WriteTmp, 0, 0xC800);
    WriteRemaining = 0x7FFF8 - (cBE::getBE()->getDataSize() + WriteSaveSize);
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replaysaveload", writePad__7cReplay);
#ifdef SKIP_ASM
// Writes the padding at the end of a save, at most 0x4000 bytes at a time.
void cReplay::writePad()
{
    if (WriteRemaining > 0) {
        int size = WriteRemaining;
        if (size > 0x4000) {
            size = 0x4000;
        }
        writeSetup(WriteTmp, size);
        WriteRemaining -= size;
    } else {
        WriteState++;
    }
}
#endif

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
#ifdef SKIP_ASM
void cReplay::writeCheckSum()
{
    MEM_copy(WriteTmp, &WriteCheckSum, sizeof(WriteCheckSum));
    writeSetup(WriteTmp, sizeof(WriteCheckSum));
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replaysaveload", load__7cReplayPc);

