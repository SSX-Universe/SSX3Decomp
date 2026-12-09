#include "common.h"
#include "libmpeg.h"
#include "movie/movieplayer.h"

// The PS2 Sony movie codec (RCMP::CODEC's PS2 implementation; the PSP build's PspSonyCodec). Only what GetFrame
// touches is known.
class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    RCMP::FRAME* GetFrame(unsigned int goalFrame);
    void ReleaseFrame(RCMP::FRAME* frame);
    RCMP::FRAME* func_003B0FB8(); // decodes the next picture (PSP DecodeFrame)

    /* 0x04 */ char Unknown04[0xC];
    /* 0x10 */ unsigned int mCurrentFrameNumber;
    /* 0x14 */ char Unknown14[0x1C];
    /* 0x30 */ char mMpeg[0x4]; // the sceMpeg decoder starts here
};

INCLUDE_ASM("_UnknownLib/func_003B1050", GetFrame__23PS2_SONY_CODEC_INTERNALUi);
#ifdef SKIP_ASM
// Decodes pictures until the frame number reaches the goal and returns the last one (0 at the end of the stream).
// Each pass first releases the picture decoded by the previous one. PSP: PspSonyCodec::GetFrame.
RCMP::FRAME* PS2_SONY_CODEC_INTERNAL::GetFrame(unsigned int goalFrame)
{
    RCMP::FRAME* item = 0;
    do {
        if (item != 0) {
            ReleaseFrame(item);
        }
        if (sceMpegIsEnd(mMpeg) != 0) {
            return 0;
        }
        item = func_003B0FB8();
    } while (mCurrentFrameNumber < goalFrame);
    return item;
}
#endif
