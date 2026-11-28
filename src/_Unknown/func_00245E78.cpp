#include "common.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("_Unknown/func_00245E78", cmpTimes__12cGameModeManPCvT1);
#ifdef SKIP_ASM
// Lower final time first.
int cGameModeMan::cmpTimes(const void* a, const void* b)
{
    unsigned int timeA = uiFinalScores[*(const int*)a];
    unsigned int timeB = uiFinalScores[*(const int*)b];
    if (timeA < timeB) {
        return -1;
    }
    return timeA != timeB;
}
#endif
