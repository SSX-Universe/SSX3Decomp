#include "common.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("_Unknown/func_00245EC0", cmpRanks__12cGameModeManPCvT1);
#ifdef SKIP_ASM
extern int D_00536708[10];

// Orders by the ranks sortScores/sortTimes put in D_00536708.
int cGameModeMan::cmpRanks(const void* a, const void* b)
{
    int rankA = D_00536708[*(const int*)a];
    int rankB = D_00536708[*(const int*)b];
    if (rankA > rankB) {
        return 1;
    }
    return -1;
}
#endif
