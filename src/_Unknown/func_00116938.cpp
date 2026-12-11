#include "common.h"
#include "ai/trickname.h"

INCLUDE_ASM("_Unknown/func_00116938", getGrabTrickName__Fi);
#ifdef SKIP_ASM
const char* getGrabTrickName(int grab)
{
    return gStrTrickNameGrab[grab];
}
#endif
