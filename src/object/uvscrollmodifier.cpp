#include "common.h"
#include "object/modifierblock.h"
#include "bx/appman.h"
#include "replay/frameptr.h"
#include "eamath.h"
#include "animation/animmodel.h"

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
#ifdef SKIP_ASM
// A rotation about Axis by Angle (when there is one), moved by the scroll offset.
const t4Matrix* cUVScrollModifier::getTextureMat(t4Matrix& mat) const
{
    if (Angle != 0.0f) {
        float s;
        float c;
        EA::Math::fSinCos(Angle, s, c);
        float t = 1.0f - c;
        float tx = t * Axis.x;
        float ty = t * Axis.y;
        float tz = t * Axis.z;
        float sx = s * Axis.x;
        float sy = s * Axis.y;
        float sz = s * Axis.z;
        mat.Unknown00[0][0] = tx * Axis.x + c;
        mat.Unknown00[1][0] = tx * Axis.y + sz;
        mat.Unknown00[2][0] = tx * Axis.z - sy;
        mat.Unknown00[3][0] = 0.0f;
        mat.Unknown00[0][1] = ty * Axis.x - sz;
        mat.Unknown00[1][1] = ty * Axis.y + c;
        mat.Unknown00[2][1] = ty * Axis.z + sx;
        mat.Unknown00[3][1] = 0.0f;
        mat.Unknown00[0][2] = tz * Axis.x + sy;
        mat.Unknown00[1][2] = tz * Axis.y - sx;
        mat.Unknown00[2][2] = tz * Axis.z + c;
        mat.Unknown00[3][2] = 0.0f;
        mat.Unknown00[0][3] = 0.0f;
        mat.Unknown00[1][3] = 0.0f;
        mat.Unknown00[2][3] = 0.0f;
        mat.Unknown00[3][3] = 1.0f;
    } else {
        mat.setIdentity();
    }
    mat.Unknown00[3][0] = UV.x;
    mat.Unknown00[3][1] = UV.y;
    return &mat;
}
#endif

