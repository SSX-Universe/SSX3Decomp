#include "common.h"
#include "luno/lunofunc.h"
#include "replay/frameptr.h"

INCLUDE_ASM("luno/lunofunc", writeToReplayFrame__CQ24luno9cLunoFuncP14cBxReplayFramePCc);
#ifdef SKIP_ASM
void luno::cLunoFunc::writeToReplayFrame(cBxReplayFrame* frame, const char* base) const
{
    int offset = reinterpret_cast<const char*>(Chunk) - base;
    frame->write(reinterpret_cast<const char*>(&offset), sizeof(offset));
    int funcNum = FuncNum;
    frame->write(reinterpret_cast<const char*>(&funcNum), sizeof(funcNum));
}
#endif

INCLUDE_ASM("luno/lunofunc", readFromReplayFrame__Q24luno9cLunoFuncP14cBxReplayFramePCc);
#ifdef SKIP_ASM
void luno::cLunoFunc::readFromReplayFrame(cBxReplayFrame* frame, const char* base)
{
    struct {
        int ChunkOffset;
        int FuncNum;
    } saved;
    frame->read(reinterpret_cast<char*>(&saved.ChunkOffset), sizeof(saved.ChunkOffset));
    Chunk = reinterpret_cast<const tChunkHeader*>(base + saved.ChunkOffset);
    frame->read(reinterpret_cast<char*>(&saved.FuncNum), sizeof(saved.FuncNum));
    FuncNum = saved.FuncNum;
}
#endif
