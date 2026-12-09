#include "common.h"
#include "util/ssxstatsman.h"

INCLUDE_ASM("_Unknown/func_002D20F8", SSXStatsMan__Fv);
#ifdef SKIP_ASM
cSSXStatsMan* SSXStatsMan()
{
    return gSSXStatsMan;
}
#endif
