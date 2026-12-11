#include "common.h"
#include "movie/ps2sonycodec.h"
#include "realmem.h"
#include "shape.h"

void* SHAPE_create(int width, int height, int bpc, int clutBpc, int levels, int flags, int extraSize1, int extraSize2);

INCLUDE_ASM("_UnknownLib/func_003B07F8", __Q24RCMP12Ps2SonyFrameUiUi);
#ifdef SKIP_ASM
// Makes the frame's image: a 32 bit shape of the given size, tagged and cleared.
RCMP::Ps2SonyFrame::Ps2SonyFrame(unsigned int width, unsigned int height)
{
    m_FrameType = 2;
    mReferenceCount = 0;
    m_Shp = static_cast<SHAPE*>(SHAPE_create(width, height, 0x20, 0, 0, RCMP::rcmp_sys.Unknown8, 0, 0xF0));
    char* tag = static_cast<char*>(SHAPE_findblock69(m_Shp));
    tag[4] = 0x32;
    tag[5] = 0x34;
    tag[6] = 0x30;
    int size = (((width >> 4) * height) >> 4) << 10;
    MEM_fill(const_cast<void*>(INLINESHAPE_data(m_Shp)), 0, size);
    *reinterpret_cast<unsigned char*>(m_Shp) = 5; // the pixel type byte
}
#endif
