#include "common.h"
#include "movie/movieplayer.h"
#include "libmpeg.h"

// The frame's shape header: flags at 0xC, data offset at 0x10.
struct tUnknownShapeHeader {
    char Unknown00[0xC];
    unsigned int flags; // 0x1000: the pixel data lies dataoffset bytes from the header
    int dataoffset;
};

// The PS2 Sony movie codec; only what DecodeFrame touches is known (see the constructor and destructor units).
class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    RCMP::FRAME* func_003B0FB8(); // decodes the next picture (PSP DecodeFrame)

    /* 0x04 */ char Unknown04[4];
    /* 0x08 */ int mWidth;
    /* 0x0C */ int mHeight;
    /* 0x10 */ int mCurrentFrameNumber;
    /* 0x14 */ char Unknown14[0x1C];
    /* 0x30 */ char mMpeg[0x48];
};

// Takes the first frame off the free list (unnamed; the codec's free list head is at 0x20).
RCMP::FRAME* func_003B10D0(PS2_SONY_CODEC_INTERNAL* codec);

INCLUDE_ASM("_UnknownLib/func_003B0FB8", func_003B0FB8__23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// Decodes the next picture into a free frame and returns it (DevvyDont's PS2_SONY_CODEC_INTERNAL::DecodeFrame).
// Does not check for an empty free list.
RCMP::FRAME* PS2_SONY_CODEC_INTERNAL::func_003B0FB8()
{
    RCMP::FRAME* frame = func_003B10D0(this);
    tUnknownShapeHeader* shp = reinterpret_cast<tUnknownShapeHeader*>(frame->m_Shp);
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
