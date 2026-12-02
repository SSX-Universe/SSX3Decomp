#ifdef SKIP_ASM
#pragma implementation "ps2videodriver.h"
#endif
#include "common.h"
#include "movie/ps2/ps2videodriver.h"
#include "render/graphicsman.h"
#include "cfm_sav.h"


INCLUDE_ASM("movie/ps2/ps2videodriver", func_00254350__Fi);
#ifdef SKIP_ASM
int func_00254350(int value)
{
    union {
        float f;
        int i;
    } bits;
    bits.f = value;
    return (bits.i >> 23) - 127;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", SSX_VD_create__4RCMPPQ24RCMP7DECODERPQ24RCMP5FRAMEP12cGraphicsMan12eGMDrawLayer);
#ifdef SKIP_ASM
RCMP::VIDEO_DRIVER* RCMP::SSX_VD_create(DECODER* decoder, FRAME* frame, cGraphicsMan* graphics, eGMDrawLayer layer)
{
    return new SSX_VD_PS2_SINGLE_BUFFERD(decoder, frame, graphics, layer);
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", func_002543F0__25SSX_VD_PS2_SINGLE_BUFFERDfff);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::func_002543F0(float x, float y, float z)
{
    Unknown40 = x;
    Unknown44 = y;
    Unknown48 = z;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", func_00254400__25SSX_VD_PS2_SINGLE_BUFFERDff);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::func_00254400(float x, float y)
{
    Unknown4C = x;
    Unknown50 = y;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __25SSX_VD_PS2_SINGLE_BUFFERDPQ24RCMP7DECODERPQ24RCMP5FRAMEP12cGraphicsMan12eGMDrawLayer);

INCLUDE_ASM("movie/ps2/ps2videodriver", _$_25SSX_VD_PS2_SINGLE_BUFFERD);

INCLUDE_ASM("movie/ps2/ps2videodriver", func_002548D0__25SSX_VD_PS2_SINGLE_BUFFERD);

INCLUDE_ASM("movie/ps2/ps2videodriver", func_00254C48__25SSX_VD_PS2_SINGLE_BUFFERDPQ24RCMP5FRAME);

INCLUDE_ASM("movie/ps2/ps2videodriver", func_00254DA0__25SSX_VD_PS2_SINGLE_BUFFERD);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::func_00254DA0()
{
    func_002548D0();
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", CompleteDraw__25SSX_VD_PS2_SINGLE_BUFFERD);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::CompleteDraw()
{
    while (!mGraphicsMan->UnknownVirtual18()) {
    }
    if (mFrame) {
        mDecoder->ReleaseFrame(mFrame);
        mFrame = 0;
    }
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", func_00254E20__FPCce);
#ifdef SKIP_ASM
// A varargs function that only returns its first argument (probably a compiled-out log call).
const char* func_00254E20(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", func_00254E60);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours. Its symbol gets this name through
// config/static_inits.txt (scripts/rename_static_init.py).
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", _$_Q24RCMP12VIDEO_DRIVER);
#ifdef SKIP_ASM
RCMP::VIDEO_DRIVER::~VIDEO_DRIVER() {}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", CompleteDraw__Q24RCMP12VIDEO_DRIVER);
#ifdef SKIP_ASM
void RCMP::VIDEO_DRIVER::CompleteDraw() {}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __nw__25SSX_VD_PS2_SINGLE_BUFFERDUi);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vn__25SSX_VD_PS2_SINGLE_BUFFERDUi);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_RODATA("movie/ps2/ps2videodriver", D_00480258);

INCLUDE_RODATA("movie/ps2/ps2videodriver", D_00480270);

INCLUDE_RODATA("movie/ps2/ps2videodriver", D_004802B0);

INCLUDE_ASM("movie/ps2/ps2videodriver", __nw__25SSX_VD_PS2_SINGLE_BUFFERDUiPCciii);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vn__25SSX_VD_PS2_SINGLE_BUFFERDUiPCciii);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __dl__25SSX_VD_PS2_SINGLE_BUFFERDPv);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vd__25SSX_VD_PS2_SINGLE_BUFFERDPv);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __nw__25SSX_VD_PS2_SINGLE_BUFFERDUiPv);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __dl__25SSX_VD_PS2_SINGLE_BUFFERDPvT1);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vn__25SSX_VD_PS2_SINGLE_BUFFERDUiPv);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vd__25SSX_VD_PS2_SINGLE_BUFFERDPvT1);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", func_002557C0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif
