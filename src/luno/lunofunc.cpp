#include "common.h"
#include "luno/lunofunc.h"
#include "replay/frameptr.h"

INCLUDE_ASM("luno/lunofunc", writeToReplayFrame__CQ24luno9cLunoFuncP14cBxReplayFramePCc);
#ifdef SKIP_ASM
void luno::cLunoFunc::writeToReplayFrame(cBxReplayFrame* data, const char* base) const
{
    int offset = reinterpret_cast<const char*>(Chunk) - base;
    data->write(reinterpret_cast<const char*>(&offset), sizeof(offset));
    int funcNum = FuncNum;
    data->write(reinterpret_cast<const char*>(&funcNum), sizeof(funcNum));
}
#endif

INCLUDE_ASM("luno/lunofunc", readFromReplayFrame__Q24luno9cLunoFuncP14cBxReplayFramePCc);
#ifdef SKIP_ASM
void luno::cLunoFunc::readFromReplayFrame(cBxReplayFrame* data, const char* base)
{
    struct {
        int ChunkOffset;
        int FuncNum;
    } saved;
    data->read(reinterpret_cast<char*>(&saved.ChunkOffset), sizeof(saved.ChunkOffset));
    Chunk = reinterpret_cast<const tChunkHeader*>(base + saved.ChunkOffset);
    data->read(reinterpret_cast<char*>(&saved.FuncNum), sizeof(saved.FuncNum));
    FuncNum = saved.FuncNum;
}
#endif
