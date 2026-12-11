#include "common.h"
#include "movie/ps2sonycodec.h"

INCLUDE_ASM("_UnknownLib/func_003B11A0", PS2_SONY_CODEC_create__4RCMPv);
#ifdef SKIP_ASM
// Allocates 0x80 bytes through the movie library's memory hooks and constructs the codec in them.
RCMP::CODEC* RCMP::PS2_SONY_CODEC_create()
{
    return (CODEC*)new (RCMP::rcmp_sys.Alloc(D_004953E8, 0x80, 0, 0, RCMP::rcmp_sys.Unknown8)) PS2_SONY_CODEC_INTERNAL;
}
#endif
