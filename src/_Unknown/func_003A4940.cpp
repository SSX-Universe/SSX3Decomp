#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/func_003A4940", isPlayingAnimation__8cUIThing);

#ifdef SKIP_ASM
bool cUIThing::isPlayingAnimation()
{
    return mpAnim != 0;
}
#endif
