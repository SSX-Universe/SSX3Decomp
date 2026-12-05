#include "common.h"
#include "realtimer.h"

namespace RCMP {
// A millisecond clock of the movie library (no PSP layout; the fields are from this function). July 17 has
// Update as a .gnu.linkonce section, so it was inline in the library header. Declared here, not in
// movie/movieplayer.h, while that header has a pending edit.
struct AV_MS_TIMER {
    void Update();

    /* 0x00 */ unsigned int Unknown00; // the tick count at the last update
    /* 0x08 */ unsigned long Unknown08; // the time so far
    /* 0x10 */ unsigned int Unknown10; // the speed, in 1/0x1000 units
};
}

INCLUDE_ASM("_UnknownLib/Update", Update__Q24RCMP11AV_MS_TIMER);
#ifdef SKIP_ASM
// Adds the ticks since the last update, scaled by the speed, to the time.
void RCMP::AV_MS_TIMER::Update()
{
    unsigned int now = func_003E4E98();
    if (Unknown10 == 0x1000) {
        Unknown08 += (unsigned int)(now - Unknown00);
    } else {
        Unknown08 += ((unsigned long)Unknown10 * (now - Unknown00)) >> 12;
    }
    Unknown00 = now;
}
#endif
