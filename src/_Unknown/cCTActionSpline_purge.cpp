#include "common.h"
#include "camera/trigger/cameratriggerlist.h"

INCLUDE_ASM("_Unknown/cCTActionSpline_purge", purge__15cCTActionSpline);
#ifdef SKIP_ASM
void cCTActionSpline::purge()
{
    if (Spline) {
        operator delete(Spline); // cCTSpline is only forward declared; it has no destructor
    }
}
#endif
