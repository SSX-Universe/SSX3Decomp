#include "common.h"
#include "bx/replayframe.h"
#include "object/modifierblock.h"
#include "bx/appman.h"
#include "replay/frameptr.h"
#include "eamath.h"
#include "animation/animmodel.h"

INCLUDE_ASM("object/uvscrollmodifier", __17cUVScrollModifierRC16tAddUVScrollData);
#ifdef SKIP_ASM
cUVScrollModifier::cUVScrollModifier(const tAddUVScrollData& udata)
{
    On = true;
    Type = udata.Type;
    UV.Vector.X = udata.UStart;
    UV.Vector.Y = udata.VStart;
    TimeOn = udata.TimeOn;
    TimeOff = udata.TimeOff;
    Time = 0.0f;
    Angle = 0.0f;
    AngVel = udata.AngVel * (1.0f / cAppMan::getAppMan()->getTimerHz());
    Axis = t4Vector(udata.AxisX, udata.AxisY, udata.AxisZ, 0.0f);
    UVScroll.Vector.X = udata.UScroll;
    UVScroll.Vector.Y = udata.VScroll;
}
#endif

INCLUDE_ASM("object/uvscrollmodifier", __17cUVScrollModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// The whole object is saved in the replay.
cUVScrollModifier::cUVScrollModifier(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), sizeof(*this));
}
#endif

INCLUDE_ASM("object/uvscrollmodifier", update__17cUVScrollModifier);
#ifdef SKIP_ASM
void cUVScrollModifier::update()
{
    if (TimeOn > 0.0f || TimeOff > 0.0f) {
        Time += 1.0f / cAppMan::getAppMan()->getTimerHz();
        if (On) {
            if (AngVel != 0.0f) {
                Angle += AngVel;
                // Retail compares with +2pi both ways (probably meant -2pi).
                if (AngVel >= 2.0f * EA::Math::kPi) {
                    AngVel -= 2.0f * EA::Math::kPi;
                } else if (AngVel <= 2.0f * EA::Math::kPi) {
                    AngVel += 2.0f * EA::Math::kPi;
                }
            }
            if (Time >= TimeOn) {
                Time = 0.0f;
                if (Time < TimeOff) {
                    On = false;
                }
                if (Type == 2 || Type == 6) {
                    UVScroll = -UVScroll;
                }
            }
            if (On) {
                if (Type == 6) {
                    // The speed ramps up to the middle of the on time and back down.
                    if (UVScroll.Vector.X < 0.0f) {
                        if (Time < TimeOn * 0.5f) {
                            UV += UVScroll * Time * (1.0f / TimeOn);
                        } else {
                            UV += UVScroll * (TimeOn - Time) * (1.0f / TimeOn);
                        }
                    } else {
                        float left = TimeOn - Time;
                        if (left < TimeOn * 0.5f) {
                            UV += UVScroll * left * (1.0f / TimeOn);
                        } else {
                            UV += UVScroll * (TimeOn - left) * (1.0f / TimeOn);
                        }
                    }
                } else {
                    UV += UVScroll;
                }
                if (UV.Vector.X > 1.0f) {
                    UV.Vector.X -= 1.0f;
                } else if (UV.Vector.X < -1.0f) {
                    UV.Vector.X += 1.0f;
                }
                if (UV.Vector.Y > 1.0f) {
                    UV.Vector.Y -= 1.0f;
                } else if (UV.Vector.Y < -1.0f) {
                    UV.Vector.Y += 1.0f;
                }
            }
        } else if (TimeOff <= Time) {
            Time = 0.0f;
            if (TimeOn > 0.0f) {
                On = true;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/uvscrollmodifier", signal__17cUVScrollModifierif);
#ifdef SKIP_ASM
// The signals set the scroll speed (200, 201), the on and off times (202, 203) and the offset (204, 205);
// values out of range are ignored.
void cUVScrollModifier::signal(int signal, float arg)
{
    if (signal == 200 || signal == 201) {
        if (arg >= -1.0f && arg <= 1.0f) {
            if (signal == 201) {
                UVScroll.Vector.X = arg;
            } else {
                UVScroll.Vector.Y = arg;
            }
        }
    } else if (signal == 202 || signal == 203) {
        if (arg >= 0.0f && arg <= 60.0f) {
            if (signal == 202) {
                TimeOn = arg;
            } else {
                TimeOff = arg;
            }
        }
    } else if (signal == 204 || signal == 205) {
        if (arg >= -4.0f && arg <= 4.0f) {
            if (signal == 204) {
                UV.Vector.X = arg;
            } else {
                UV.Vector.Y = arg;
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
        float tx = t * Axis.Vector.X;
        float ty = t * Axis.Vector.Y;
        float tz = t * Axis.Vector.Z;
        float sx = s * Axis.Vector.X;
        float sy = s * Axis.Vector.Y;
        float sz = s * Axis.Vector.Z;
        mat.Matrix.M[0][0] = tx * Axis.Vector.X + c;
        mat.Matrix.M[1][0] = tx * Axis.Vector.Y + sz;
        mat.Matrix.M[2][0] = tx * Axis.Vector.Z - sy;
        mat.Matrix.M[3][0] = 0.0f;
        mat.Matrix.M[0][1] = ty * Axis.Vector.X - sz;
        mat.Matrix.M[1][1] = ty * Axis.Vector.Y + c;
        mat.Matrix.M[2][1] = ty * Axis.Vector.Z + sx;
        mat.Matrix.M[3][1] = 0.0f;
        mat.Matrix.M[0][2] = tz * Axis.Vector.X + sy;
        mat.Matrix.M[1][2] = tz * Axis.Vector.Y - sx;
        mat.Matrix.M[2][2] = tz * Axis.Vector.Z + c;
        mat.Matrix.M[3][2] = 0.0f;
        mat.Matrix.M[0][3] = 0.0f;
        mat.Matrix.M[1][3] = 0.0f;
        mat.Matrix.M[2][3] = 0.0f;
        mat.Matrix.M[3][3] = 1.0f;
    } else {
        mat.setIdentity();
    }
    mat.Matrix.M[3][0] = UV.Vector.X;
    mat.Matrix.M[3][1] = UV.Vector.Y;
    return &mat;
}
#endif

INCLUDE_ASM("object/uvscrollmodifier", writeToReplayFrame__17cUVScrollModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(this), sizeof(cUVScrollModifier));
}
#endif

INCLUDE_ASM("object/uvscrollmodifier", func_0035FDD0__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_0035FDD0(const char* format, ...)
{
    return format;
}
#endif

#include "confman/cfm_def.h"
#include "confman/cfm_sav.h"
#include "vector.h"
#include "argb.h"
#include "object/objnode.h"

#ifdef SKIP_ASM
// The object globals this initialiser sets up after cfm_sav.h colours (DevvyDont: the end of all_in_one_object).
// The Catmull-Rom spline basis (cFlexRailNode), stored a column at a time.
t4Matrix CatmullRom(-0.5f, 1.5f, -1.5f, 0.5f, 1.0f, -2.5f, 2.0f, -0.5f, -0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
// Two colours nothing else in retail reads (no source names): one from an RGB with alpha 1, one a copy of this
// unit copy of the sky colour.
tARGB cfm_def::Render_Sky_kSkyColor = tARGB(tRGB(0.23f, 0.28f, 0.5f));
static tARGB kSkyColor = cfm_sav::Render_Sky_kSkyColor;
cBucketMan gBucketMan;
#endif

INCLUDE_ASM("object/uvscrollmodifier", func_0035FE10__Fii);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from the colours and the globals above. Its symbol gets this name
// through config/static_inits.txt (scripts/rename_static_init.py); its stub func_00361E10 is another _Unknown file.
#endif
