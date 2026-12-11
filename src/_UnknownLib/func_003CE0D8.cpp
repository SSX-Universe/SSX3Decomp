#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CE0D8", SetCodecVersion__Q23Snd10CMTBLKDecfi);
#ifdef SKIP_ASM
void Snd::CMTBLKDecf::SetCodecVersion(int codecversion)
{
    mCodecVersion = codecversion;
}
#endif
