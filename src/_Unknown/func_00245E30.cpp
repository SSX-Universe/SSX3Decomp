#include "common.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("_Unknown/func_00245E30", cmpScores__12cGameModeManPCvT1);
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
