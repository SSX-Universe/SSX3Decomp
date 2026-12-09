#include "common.h"
#include "movie/movieplayer.h"
#include "realmem.h"
#include "shape.h"

// PS2 PspSonyFrame (the PSP's PspSonyFrame is the same class): an RCMP::FRAME with a list node at 0x8 and a reference
// count. Only what the constructor sets is declared; the PS2 build keeps no codec pointer here.
namespace RCMP {
class PspSonyCodec;
class PspSonyFrame {
public:
    PspSonyFrame(unsigned int width, unsigned int height, PspSonyCodec* codec);

    /* 0x00 */ int m_FrameType;
    /* 0x04 */ SHAPE* m_Shp;
    /* 0x08 */ int Unknown08; // the list node's links (TDLNode)
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int mReferenceCount;
};
}

void* SHAPE_create(int width, int height, int bpc, int clutBpc, int levels, int flags, int extraSize1, int extraSize2);

INCLUDE_ASM("_UnknownLib/func_003B07F8", __Q24RCMP12PspSonyFrameUiUiPQ24RCMP12PspSonyCodec);
#ifdef SKIP_ASM
// Makes the frame's image: a 32 bit shape of the given size, tagged and cleared.
RCMP::PspSonyFrame::PspSonyFrame(unsigned int width, unsigned int height, PspSonyCodec* codec)
{
    m_FrameType = 2;
    Unknown08 = 3;
    Unknown0C = 3;
    mReferenceCount = 0;
    m_Shp = static_cast<SHAPE*>(SHAPE_create(width, height, 0x20, 0, 0, RCMP::rcmp_sys.Unknown8, 0, 0xF0));
    char* tag = static_cast<char*>(func_003B3D40(m_Shp));
    tag[4] = 0x32;
    tag[5] = 0x34;
    tag[6] = 0x30;
    int size = (((width >> 4) * height) >> 4) << 10;
    MEM_fill(const_cast<void*>(INLINESHAPE_data(m_Shp)), 0, size);
    *reinterpret_cast<unsigned char*>(m_Shp) = 5; // the pixel type byte
}
#endif
