// Out-of-line copies of the inlines in beintscore.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintbagt_15C6E8.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintscore.h"
#endif
#include "be/beintscore.h"

INCLUDE_ASM("inline/beintscore_15C738", purgeInterface__17cBEScoreInterface);

INCLUDE_ASM("inline/beintscore_15C738", isNewPersonalHighScore__17cBEScoreInterface);

INCLUDE_ASM("inline/beintscore_15C738", isNewTrackHighScore__17cBEScoreInterface);

INCLUDE_ASM("inline/beintscore_15C738", GetRiderNewTrackHighScoreIndex__C17cBEScoreInterfacei);

INCLUDE_ASM("inline/beintscore_15C738", setScoreActive__17cBEScoreInterfaceb);
