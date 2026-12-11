#include "common.h"
#include "movie/ps2sonycodec.h"
#include "libmpeg.h"

// The frame's shape header: flags at 0xC, data offset at 0x10.
struct tFrameShapeHeader {
    char Unknown00[0xC];
    unsigned int flags; // 0x1000: the pixel data lies dataoffset bytes from the header
    int dataoffset;
};

INCLUDE_ASM("_UnknownLib/func_003B0FB8", DecodeFrame__23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// Decodes the next picture into a free frame and returns it (DevvyDont's PS2_SONY_CODEC_INTERNAL::DecodeFrame).
// Does not check for an empty free list.
RCMP::FRAME* PS2_SONY_CODEC_INTERNAL::DecodeFrame()
{
    RCMP::FRAME* frame = reinterpret_cast<RCMP::FRAME*>(AllocFrame(this));
    tFrameShapeHeader* shp = reinterpret_cast<tFrameShapeHeader*>(frame->m_Shp);
    char* data;
    if (shp->flags & 0x1000) {
        data = reinterpret_cast<char*>(shp) + shp->dataoffset;
    } else {
        data = reinterpret_cast<char*>(&shp->dataoffset);
    }
    sceMpegGetPicture(mMpeg, data, mWidth / 16 * mHeight / 16);
    mCurrentFrameNumber += 1;
    return frame;
}
#endif
