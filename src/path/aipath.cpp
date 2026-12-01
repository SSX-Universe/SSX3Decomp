#include "common.h"
#include "path/pathsys.h"
#include "eamath.h"

INCLUDE_ASM("path/aipath", populateDataWithDefaults__7cAIPath);
#ifdef SKIP_ASM
void cAIPath::populateDataWithDefaults()
{
    PathAttributes = 0x2E;
    IsResetPath = 1;
}
#endif

INCLUDE_ASM("path/aipath", populateData__7cAIPathPcii);
#ifdef SKIP_ASM
void cAIPath::populateData(char* data, int type, int size)
{
    if (type == 100) {
        pathREAD_tInt32(&PathAttributes, data);
    } else if (type == 101) {
        pathREAD_tInt32(&IsResetPath, data);
    }
}
#endif

INCLUDE_ASM("path/aipath", getResetPos__C7cAIPathRf);
#ifdef SKIP_ASM
// 78.02%: same logic; the reload of dist and the per-branch loop decrement differ (see docs/problematic_functions.md).
// Where a rider who falls at dist is put back: past any jump that covers dist, or to the reset zone around it.
t4Vector cAIPath::getResetPos(float& dist) const
{
    float pos = dist;
    float pastJump = pos + 50.0f;
    float reset = pastJump;
    tPathEventNode* event = Events;
    for (int i = 0; i < NumEvents; i++, event++) {
        if (pos < event->ParamStart || event->ParamEnd < pos) {
            continue;
        }
        if (event->Type == PE_Jump) {
            pastJump = EA::Math::fMax(event->ParamEnd, pastJump);
        } else if (event->Type == PE_ResetZoneStart) {
            reset = EA::Math::fMin(event->ParamStart, reset);
        } else if (event->Type == PE_ResetZoneEnd) {
            reset = EA::Math::fMax(event->ParamEnd, reset);
        }
    }
    if (reset != dist) {
        dist = reset;
    } else {
        dist = pastJump;
    }
    return getPathPos(dist, 0);
}
#endif

INCLUDE_ASM("path/aipath", func_0026A000);

INCLUDE_ASM("path/aipath", func_0026A068);
