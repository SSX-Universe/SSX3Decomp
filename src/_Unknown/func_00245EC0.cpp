#include "common.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("_Unknown/func_00245EC0", cmpRanks__12cGameModeManPCvT1);
#ifdef SKIP_ASM

// Orders by the ranks sortScores/sortTimes put in iCharRank.
int cGameModeMan::cmpRanks(const void* a, const void* b)
{
    int rankA = cGameModeMan::iCharRank[*(const int*)a];
    int rankB = cGameModeMan::iCharRank[*(const int*)b];
    if (rankA > rankB) {
        return 1;
    }
    return -1;
}
#endif
