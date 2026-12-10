#include "common.h"
#include "movie/movieplayer.h"
#include "realmem.h"
#include "libmpeg.h"


// The PS2 Sony movie codec, as far as the chunk feed uses it (PS2_SONY_CODEC_INTERNAL in DevvyDont's decomp).
struct tUnknownSonyCodecFeed {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ int mChunksFed;
    /* 0x18 */ char Unknown18[0x10];
    /* 0x28 */ RCMP::DECODER* mDecoder;
    /* 0x2C */ char Unknown2C[0x4C];
    /* 0x78 */ char* mChunkBuffer;         // cached view
    /* 0x7C */ char* mChunkBufferUncached; // the same buffer, uncached
};

INCLUDE_ASM("_UnknownLib/func_003B0B40", func_003B0B40__FPvN20);
#ifdef SKIP_ASM
// The MPEG library's input callback (PS2_SONY_CODEC_INTERNAL::feedChunk in DevvyDont's decomp; name kept func_):
// copies the next input chunk into the codec's uncached chunk buffer, zero-padded to the next 16 bytes plus 16, or
// writes four MPEG sequence end codes when there is none, hands the chunk back and passes the buffer on.
void func_003B0B40(void* codec, void* mpeg, void*)
{
    tUnknownSonyCodecFeed* self = static_cast<tUnknownSonyCodecFeed*>(codec);
    void* data = 0;
    RCMP::CHUNK* chunk = self->mDecoder->GetChunk();
    if (chunk != 0) {
        data = reinterpret_cast<void*>(chunk->Unknown4);
    }
    int total;
    int i;
    if (data != 0) {
        i = chunk->Unknown8;
        total = (i + 7) & ~0xF;
        i -= 8;
        MEM_copy(self->mChunkBufferUncached, data, i);
        for (; i < total + 0x10; i += 4) {
            *reinterpret_cast<int*>(self->mChunkBufferUncached + i) = 0;
        }
    } else {
        total = 0x10;
        for (i = 0; i < 0x10; i += 4) {
            *reinterpret_cast<int*>(self->mChunkBufferUncached + i) = 0xB7010000;
        }
    }
    if (chunk != 0) {
        self->mDecoder->ReleaseChunk(chunk);
    }
    self->mChunksFed++;
    sceMpegAddBs(mpeg, self->mChunkBuffer, total);
}
#endif
