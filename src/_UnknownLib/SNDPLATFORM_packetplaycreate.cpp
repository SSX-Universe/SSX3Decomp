#include "common.h"

INCLUDE_ASM("_UnknownLib/SNDPLATFORM_packetplaycreate", SNDPLATFORM_packetplaycreate__FiPv);
#ifdef SKIP_ASM
int SNDPLATFORM_packetplaycreate(int handle, void* mem)
{
    return 0;
}
#endif
