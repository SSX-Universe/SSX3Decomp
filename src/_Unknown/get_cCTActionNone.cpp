#include "common.h"
#include "camera/trigger/cameratriggerlist.h"

INCLUDE_ASM("_Unknown/get_cCTActionNone", get_cCTActionNone__FPPcR13cCTActionNone);
#ifdef SKIP_ASM
int get_cCTActionNone(char** buffer, cCTActionNone& action)
{
    action.Type = eCTActionNone;
    return 0;
}
#endif
