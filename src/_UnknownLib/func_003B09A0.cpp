#include "common.h"
#include "movie/ps2sonycodec.h"

INCLUDE_ASM("_UnknownLib/func_003B09A0", _$_23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// 94.17%: same behaviour (see docs/problematic_functions.md).
// Frees its buffers and destroys every frame in its two lists (the frames' nodes sit at 0x8).
PS2_SONY_CODEC_INTERNAL::~PS2_SONY_CODEC_INTERNAL()
{
    if (mMpegBuffer) {
        RCMP::rcmp_sys.Free(mMpegBuffer);
        mMpegBuffer = 0;
    }
    if (mChunkBuffer) {
        RCMP::rcmp_sys.Free(mChunkBuffer);
        mChunkBuffer = 0;
    }
    while (!mUsedFrames.IsEmpty()) {
        RCMP::Ps2SonyFrame* frame = RCMP::Ps2SonyFrame::FromNode(mUsedFrames.mHead.Next->Remove());
        if (frame) {
            DestroyFrame(frame, 3);
        }
    }
    while (!mFreeFrames.IsEmpty()) {
        RCMP::Ps2SonyFrame* frame = RCMP::Ps2SonyFrame::FromNode(mFreeFrames.mHead.Next->Remove());
        if (frame) {
            DestroyFrame(frame, 3);
        }
    }
}
#endif
