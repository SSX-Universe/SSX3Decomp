#include "common.h"
#include "libmpeg.h"
#include "movie/ps2sonycodec.h"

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
        item = DecodeFrame();
    } while (mCurrentFrameNumber < goalFrame);
    return item;
}
#endif
