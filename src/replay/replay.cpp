#include "common.h"
#include "replay/replay.h"

INCLUDE_ASM("replay/replay", startRace__7cReplay);
#ifdef SKIP_ASM
void cReplay::startRace()
{
    if (isActive())
    {
        if (State == kPreRace)
        {
            setReplayState(kStartRace);
        }
    }
}
#endif

