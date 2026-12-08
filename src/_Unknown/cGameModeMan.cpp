#include "common.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("_Unknown/cGameModeMan", cmpScores__12cGameModeManPCvT1);
#ifdef SKIP_ASM
// Higher final score first.
int cGameModeMan::cmpScores(const void* a, const void* b)
{
    unsigned int scoreA = uiFinalScores[*(const int*)a];
    unsigned int scoreB = uiFinalScores[*(const int*)b];
    if (scoreA > scoreB) {
        return -1;
    }
    return scoreA != scoreB;
}
#endif

INCLUDE_ASM("_Unknown/cGameModeMan", cmpTimes__12cGameModeManPCvT1);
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

INCLUDE_ASM("_Unknown/cGameModeMan", cmpRanks__12cGameModeManPCvT1);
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
