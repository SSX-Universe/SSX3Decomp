#include "common.h"

int SNDDRV_queuedownload(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003C42D8", SNDPLATFORM_download);
#ifdef SKIP_ASM
int SNDPLATFORM_download(int a, int b, int c, int d)
{
    return SNDDRV_queuedownload(a, b, c, d, 10);
}
#endif
