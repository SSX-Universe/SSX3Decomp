#include "common.h"
#include "be/beintscore.h"

INCLUDE_ASM("_Unknown/func_0015C7B0", GetRiderNewTrackHighScoreIndex__C17cBEScoreInterfacei);
#ifdef SKIP_ASM
int cBEScoreInterface::GetRiderNewTrackHighScoreIndex(int rider) const
{
    return mNewTrackHighScoreIndex[rider];
}
#endif
