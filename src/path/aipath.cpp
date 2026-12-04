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
// Where a rider who falls at dist is put back: past any jump that covers dist, or to the reset zone around it.
t4Vector cAIPath::getResetPos(float& dist) const
{
    float pastJump = dist + 50.0f;
    float reset = pastJump;
    for (int i = 0; i < NumEvents; i++) {
        tPathEventNode* event = &Events[i];
        if (dist < event->ParamStart || event->ParamEnd < dist) {
            continue;
        }
        if (event->Type == PE_Jump) {
            pastJump = event->ParamEnd >? pastJump; // g++ max/min operators; fMax/fMin don't match
        } else if (event->Type == PE_ResetZoneStart) {
            reset = event->ParamStart <? reset;
        } else if (event->Type == PE_ResetZoneEnd) {
            reset = event->ParamEnd >? reset;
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

INCLUDE_ASM("path/aipath", isResetPermitted__C7cAIPathf);
#ifdef SKIP_ASM
// False when a PE_DisableReset event covers dist, so a rider can't be reset there.
bool cAIPath::isResetPermitted(float dist) const
{
    for (int i = 0; i < NumEvents; i++) {
        tPathEventNode* event = &Events[i];
        if (dist < event->ParamStart || event->ParamEnd < dist) {
            continue;
        }
        if (event->Type == PE_DisableReset) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("path/aipath", populateDataWithDefaults__10cTrackPath);
#ifdef SKIP_ASM
void cTrackPath::populateDataWithDefaults()
{
    BaseDistanceLeft = 0.0f;
}
#endif
