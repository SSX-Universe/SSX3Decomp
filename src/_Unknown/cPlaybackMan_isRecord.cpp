#include "common.h"
#include "replay/playbackman.h"

INCLUDE_ASM("_Unknown/cPlaybackMan_isRecord", isRecord__C12cPlaybackMan);
#ifdef SKIP_ASM
bool cPlaybackMan::isRecord() const
{
    return State == 3;
}
#endif
