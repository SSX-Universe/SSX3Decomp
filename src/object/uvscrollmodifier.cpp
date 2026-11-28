#include "common.h"
#include "object/modifierblock.h"
#include "bx/appman.h"
#include "replay/frameptr.h"

INCLUDE_ASM("object/uvscrollmodifier", __17cUVScrollModifierRC16tAddUVScrollData);
#ifdef SKIP_ASM
cUVScrollModifier::cUVScrollModifier(const tAddUVScrollData& data)
{
    On = true;
    Type = data.Type;
    UV.x = data.UStart;
    UV.y = data.VStart;
    TimeOn = data.TimeOn;
    TimeOff = data.TimeOff;
    Time = 0.0f;
    Angle = 0.0f;
    AngVel = data.AngVel * (1.0f / cAppMan::getAppMan()->getTimerHz());
    Axis = t4Vector(data.AxisX, data.AxisY, data.AxisZ, 0.0f);
    UVScroll.x = data.UScroll;
    UVScroll.y = data.VScroll;
}
#endif

INCLUDE_ASM("object/uvscrollmodifier", __17cUVScrollModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// The whole object is saved in the replay.
cUVScrollModifier::cUVScrollModifier(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), sizeof(*this));
}
#endif

INCLUDE_ASM("object/uvscrollmodifier", update__17cUVScrollModifier);

INCLUDE_ASM("object/uvscrollmodifier", signal__17cUVScrollModifierif);
#ifdef SKIP_ASM
// The signals set the scroll speed (200, 201), the on and off times (202, 203) and the offset (204, 205);
// values out of range are ignored.
void cUVScrollModifier::signal(int signal, float value)
{
    if (signal == 200 || signal == 201) {
        if (value >= -1.0f && value <= 1.0f) {
            if (signal == 201) {
                UVScroll.x = value;
            } else {
                UVScroll.y = value;
            }
        }
    } else if (signal == 202 || signal == 203) {
        if (value >= 0.0f && value <= 60.0f) {
            if (signal == 202) {
                TimeOn = value;
            } else {
                TimeOff = value;
            }
        }
    } else if (signal == 204 || signal == 205) {
        if (value >= -4.0f && value <= 4.0f) {
            if (signal == 204) {
                UV.x = value;
            } else {
                UV.y = value;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/uvscrollmodifier", getTextureMat__C17cUVScrollModifierR8t4Matrix);

