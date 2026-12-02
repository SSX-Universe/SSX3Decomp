#include "common.h"
#include "visualfx/airstreamer.h"
#include "bx/memman.h"

INCLUDE_ASM("visualfx/airstreamer", __14cAirStreamerFXi);
#ifdef SKIP_ASM
cAirStreamerFX::cAirStreamerFX()
{
    StreamBuf = new ("cAirStreamerFX", 0, 0) tAirStreamerSeg[25];
    func_002EF6A0();
}
#endif

INCLUDE_ASM("visualfx/airstreamer", _$_14cAirStreamerFX);
#ifdef SKIP_ASM
cAirStreamerFX::~cAirStreamerFX()
{
    if (StreamBuf) {
        delete[] StreamBuf;
    }
}
#endif

INCLUDE_ASM("visualfx/airstreamer", func_002EF6A0__14cAirStreamerFX);
#ifdef SKIP_ASM
void cAirStreamerFX::func_002EF6A0()
{
    mMaxStreamerSegments = ViewIndex >= 0 ? 25 : 18;
    StreamBufHead = 0;
    StreamBufLen = 0;
    mVOffset = 0.0f;
}
#endif

INCLUDE_ASM("visualfx/airstreamer", func_002EF6D0__14cAirStreamerFX);

INCLUDE_ASM("visualfx/airstreamer", func_002EF950__14cAirStreamerFX);

