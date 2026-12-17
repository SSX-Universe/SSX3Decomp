#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "frameptr.h"
#pragma implementation "frame.h"
#endif
#include "bx/memman.h"
#include "realmem.h"
#include "replay/replay.h"
#include "replay/replaycache.h"
#include "replay/frame.h"
#include "replay/frameptr.h"
#include "huff.h"
#include "be/be.h"
#include "ai/ai.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterquery.h"

INCLUDE_ASM("replay/replaysaveload", initSave__7cReplay);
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

INCLUDE_ASM("replay/replaysaveload", purgeSave__7cReplay);
#ifdef SKIP_ASM
void cReplay::purgeSave()
{
    purgeSaveSpace();
}
#endif

INCLUDE_ASM("replay/replaysaveload", initLoad__7cReplay);
#ifdef SKIP_ASM
void cReplay::initLoad()
{
    reset();
}
#endif

INCLUDE_ASM("replay/replaysaveload", purgeLoad__7cReplay);
#ifdef SKIP_ASM
// Empty on the PS2 (PSP name, by the cReplay method order initLoad, purgeLoad, load; cGame::load calls it on
// its replay).
void cReplay::purgeLoad() {}
#endif

INCLUDE_ASM("replay/replaysaveload", allocSaveSpace__7cReplay);
#ifdef SKIP_ASM
// The buffers a replay save writes through: one memory card block (a scalar new of tReplayMemCardBlock on the PSP,
// 16KB, a type not declared here yet) and the temporary write buffer.
void cReplay::allocSaveSpace()
{
    WriteBlock = static_cast<char*>(operator new(0x4000, "WriteBlock", 0x20000000, 0));
    WriteTmp = new ("WriteTmp", 0x20000000, 0) char[0xC800];
}
#endif

INCLUDE_ASM("replay/replaysaveload", purgeSaveSpace__7cReplay);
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

INCLUDE_RODATA("replay/replaysaveload", D_00481800);

INCLUDE_RODATA("replay/replaysaveload", D_00481810);

INCLUDE_ASM("replay/replaysaveload", getSaveData__7cReplayPP19tReplayMemCardBlockRi);
#ifdef SKIP_ASM
// Fills the write block with the next part of the save, running the writing steps until it's full or
// they're all done (state 11).
bool cReplay::getSaveData(tReplayMemCardBlock** block, int& size)
{
    if (WriteState == 11) {
        size = 0;
        return false;
    }
    WriteSize = 0;
    WriteData = WriteBlock;
    do {
        writeBuffered();
        if (WriteSize < 0x4000) {
            switch (WriteState) {
            case 0:
                writeHeaderStart();
                break;
            case 1:
                writeHeader();
                break;
            case 2:
                writeFramesStart();
                break;
            case 3:
                writeFrames();
                break;
            case 4:
                writeInputStart();
                break;
            case 5:
                writeInput();
                break;
            case 6:
                writePadStart();
                break;
            case 7:
                writePad();
                break;
            case 8:
                writeCheckSumStart();
                break;
            case 9:
                writeCheckSum();
                break;
            case 10:
                WriteState++;
                break;
            case 11:
                break;
            }
        }
        if (WriteSize >= 0x4000) {
            break;
        }
    } while (WriteState != 11);
    size = WriteSize;
    *block = reinterpret_cast<tReplayMemCardBlock*>(WriteBlock);
    return true;
}
#endif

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
#ifdef SKIP_ASM
// Queues the next piece of the frames: each frame's header, then its block, Huffman-compressed. The frame
// being recorded is skipped.
void cReplay::writeFrames()
{
    if (WriteBlockData) {
        int options = 0;
        int size = HUFF_encode(WriteBlockData, WriteBlockDataSize, WriteTmp + 4, &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + 4);
        WriteBlockData = 0;
    } else if (WriteFrame) {
        WriteFrameCount++;
        WriteFrame->getFrameBlock(true);
        tReplayFrameSave* save = reinterpret_cast<tReplayFrameSave*>(WriteTmp);
        save->SaveType = 0x11111113;
        save->FrameStartTick = WriteFrame->FrameStartTick;
        save->FrameEndTick = WriteFrame->FrameEndTick;
        save->Size = WriteFrame->Size;
        save->Data.Type = 0x11111111;
        save->Ranking[0] = WriteFrame->Ranking[0];
        save->Ranking[1] = WriteFrame->Ranking[1];
        save->Ranking[2] = WriteFrame->Ranking[2];
        save->Ranking[3] = WriteFrame->Ranking[3];
        // Retail copies the last two again and leaves the frame type unwritten.
        save->Ranking[2] = WriteFrame->Ranking[2];
        save->Ranking[3] = WriteFrame->Ranking[3];
        writeSetup(reinterpret_cast<char*>(save), sizeof(tReplayFrameSave));
        WriteBlockData = WriteFrame->Block;
        WriteBlockDataSize = WriteFrame->Size;
        WriteFrame = WriteFrame->Next;
        if (WriteFrame && WriteFrame == SaveFrame) {
            WriteFrame = WriteFrame->Next;
        }
    } else {
        WriteSrc = 0;
        WriteSrcSize = 0;
        WriteState++;
    }
}
#endif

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
#ifdef SKIP_ASM
// Queues the next piece of the input caches: each cache's header, then its commands, Huffman-compressed.
void cReplay::writeInput()
{
    if (WriteCacheSave) {
        writeSetup(reinterpret_cast<char*>(WriteCacheSave), sizeof(tReplayCacheSave));
        WriteCacheSave = 0;
    } else if (WriteCmdFrame) {
        int options = 0;
        int size = HUFF_encode(WriteCmdFrame, WriteCmdFrameSize, WriteTmp + 4, &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + 4);
        WriteCmdFrame = 0;
    } else if (WriteIndex < WriteIndexMax) {
        WriteCmdFrame = 0;
        WriteCacheSave = 0;
        WriteCmdFrameSize = 0;
        cReplayCache* cache = InputCache[WriteIndex];
        if (cache) {
            WriteCmdFrame = cache->CmdFrame;
            WriteCmdFrameSize = 0x8000;
            WriteCacheSave = reinterpret_cast<tReplayCacheSave*>(WriteTmp);
            WriteCacheSave->SaveType = 0x11111112;
            WriteCacheSave->RecordCursor = cache->RecordCursor;
            WriteIndex++;
        } else {
            WriteSrcSize = 0;
            WriteIndex++;
            WriteSrc = 0;
        }
    } else {
        WriteState++;
        WriteSrcSize = 0;
        WriteSrc = 0;
    }
}
#endif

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
#ifdef SKIP_ASM
// Loads a saved replay and starts loading it for playback. Fails if it was saved with a different number of
// players.
bool cReplay::load(char* data)
{
    char** cursor = &data;
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(data);
    if (header->Players != SSXApp->getGame()->getAI()->getNumPlayers()) {
        return false;
    }
    Loaded = true;
    SaveFrameTicks = header->SaveFrameTicks;
    ReplayError = header->ReplayError != 0;
    RecordTick = header->RecordTick;
    EndRecordTick = header->EndRecordTick;
    SaveFrame = 0;
    PlaybackTick = 0;
    FrameList.reset();
    data = reinterpret_cast<char*>(header + 1);
    for (int i = 0; i < header->NumSaveFrames; i++) {
        cReplayFrame* frame = allocReplayFrame();
        frame->loadFrame(cursor);
        FrameList.addFrame(frame);
    }
    for (int j = 0; j < header->Players; j++) {
        if (InputCache[j]) {
            InputCache[j]->load(cursor);
        }
    }
    State = kPlaybackLoad;
    Cmd = 1;
    return true;
}
#endif

INCLUDE_ASM("replay/replaysaveload", func_002718A8__FPCce);
#ifdef SKIP_ASM
// A varargs function that only returns its first argument (probably a compiled-out log call).
const char* func_002718A8(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("replay/replaysaveload", func_002718E8);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's statics. Its symbol gets this name through
// config/static_inits.txt (scripts/rename_static_init.py).
#endif

INCLUDE_ASM("replay/replaysaveload", _$_15cReplayFramePtr);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in replay/frameptr.h (#pragma implementation).
#endif

INCLUDE_ASM("replay/replaysaveload", clearBlock__15cReplayFramePtr);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in replay/frameptr.h (#pragma implementation).
#endif

INCLUDE_ASM("replay/replaysaveload", getBlock__15cReplayFramePtr);
#ifdef SKIP_ASM
char* cReplayFramePtr::getBlock()
{
    return Block;
}
#endif

INCLUDE_ASM("replay/replaysaveload", getReadPos__15cReplayFramePtrR9tFramePos);
#ifdef SKIP_ASM
void cReplayFramePtr::getReadPos(tFramePos& pos)
{
    pos.Data = ReadData;
}
#endif

INCLUDE_ASM("replay/replaysaveload", setReadPos__15cReplayFramePtrRC9tFramePos);
#ifdef SKIP_ASM
void cReplayFramePtr::setReadPos(const tFramePos& pos)
{
    ReadData = pos.Data;
}
#endif

INCLUDE_ASM("replay/replaysaveload", func_00272238__15cReplayFramePtr);
#ifdef SKIP_ASM
int cReplayFramePtr::func_00272238()
{
    return Size;
}
#endif

INCLUDE_ASM("replay/replaysaveload", func_00272240__15cReplayFramePtr);
#ifdef SKIP_ASM
int cReplayFramePtr::func_00272240()
{
    return Size;
}
#endif

INCLUDE_ASM("replay/replaysaveload", setCount__7tNumObji);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in replay/frameptr.h (#pragma implementation).
#endif

INCLUDE_ASM("replay/replaysaveload", setFlags__7tNumObji);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in replay/frameptr.h (#pragma implementation).
#endif

INCLUDE_ASM("replay/replaysaveload", _$_12cReplayFrame);
#ifdef SKIP_ASM
// Inline in replay/frame.h, emitted with cReplayFrame's vtable (retail 0x0048185C, in this file's data).
#endif

INCLUDE_ASM("replay/replaysaveload", reset__16cReplayHighlight);
#ifdef SKIP_ASM
void cReplayHighlight::reset()
{
    PlayerId = -1;
    Frame = 0;
    MEM_fill(&Stats, 0, sizeof(Stats));
}
#endif

INCLUDE_ASM("replay/replaysaveload", func_002722C0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_RODATA("replay/replaysaveload", _vt$12cReplayFrame);

INCLUDE_RODATA("replay/replaysaveload", _vt$15cReplayFramePtr);

