// Out-of-line copies of the inlines in playbackman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/player_1446F8.
#include "common.h"
#include "replay/playbackman.h"

INCLUDE_ASM("inline/playbackman_1448A8", isRecord__C12cPlaybackMan);
#ifdef SKIP_ASM
bool cPlaybackMan::isRecord() const
{
    return State == 3;
}
#endif
