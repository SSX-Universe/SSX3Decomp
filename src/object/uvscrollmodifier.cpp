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

