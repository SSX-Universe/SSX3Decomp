#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CD190", SetState__Q23Snd12CEAXABLKDecfPQ23Snd8XAFSTATE);
#ifdef SKIP_ASM
void Snd::CEAXABLKDecf::SetState(XAFSTATE* pxas)
{
    xap.sample1 = pxas->sample1;
    xap.sample2 = pxas->sample2;
}
#endif
