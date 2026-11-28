#ifndef LUNO_LUNOFUNC_H
#define LUNO_LUNOFUNC_H

#include "common.h"

class cBxReplayFrame;

namespace luno {

struct tChunkHeader;

// A script function: a chunk and the function's number in it. Names from the PSP build. Size 0x8.
class cLunoFunc {
public:
    cLunoFunc()
    {
        Chunk = 0;
        FuncNum = 0;
    }
    cLunoFunc(const char* chunk, int funcNum) { init(chunk, funcNum); }
    void init(const char* chunk, int funcNum);
    // The chunk is saved as its offset from base.
    void readFromReplayFrame(cBxReplayFrame* frame, const char* base);
    void writeToReplayFrame(cBxReplayFrame* frame, const char* base) const;

    /* 0x0 */ const tChunkHeader* Chunk;
    /* 0x4 */ int FuncNum;
};

} // namespace luno

#endif /* LUNO_LUNOFUNC_H */
