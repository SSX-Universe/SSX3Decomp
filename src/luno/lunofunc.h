#ifndef LUNO_LUNOFUNC_H
#define LUNO_LUNOFUNC_H

#include "common.h"

class cBxReplayFrame;

namespace luno {

// A compiled script chunk's header (PSP layout).
struct tChunkHeader {
    /* 0x0 */ int Signature;
    /* 0x4 */ int FunctionOffset; // from the header to the function area (tUnknownLunoFunctionArea)
    /* 0x8 */ int LiteralOffset;
    /* 0xC */ int ChunkSize;
};

// The start of a chunk's function area (unnamed). Only what decompiled code uses is declared.
struct tUnknownLunoFunctionArea {
    /* 0x0 */ char Unknown0[0x8];
    /* 0x8 */ int NumRegisters; // the VM registers cLunoVM::run allocates
};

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
    const tChunkHeader* getChunk() const { return Chunk; } // PSP name
    // The chunk is saved as its offset from base.
    void readFromReplayFrame(cBxReplayFrame* frame, const char* base);
    void writeToReplayFrame(cBxReplayFrame* frame, const char* base) const;

    /* 0x0 */ const tChunkHeader* Chunk;
    /* 0x4 */ int FuncNum;
};

} // namespace luno

#endif /* LUNO_LUNOFUNC_H */
