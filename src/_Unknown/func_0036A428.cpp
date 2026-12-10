#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/ps2scratchpad.h"
#include "eamath.h"

// The inputs func_0036A428 last built each view's table from; it returns early when none has changed.
extern int D_004A41A8[2];   // 1 once the view's table has been built
extern int D_004A5A28[2];   // near index
extern int D_004A5A30[2];   // far index
extern int D_004A5A38[2];   // fog colour (red, green, blue bytes)
extern int D_004A5A40[2];   // exponent
extern float D_004A5A48[2]; // density

// exp(x) as its Taylor series up to x^7. No PSP counterpart; retail evaluates the fog falloff this way
// (bulletin 388).
static inline float func_0036A428_exp(float x)
{
    float r = x * 0.00019841273f + 0.001388889f;
    r = r * x + 0.008333334f;
    return ((((r * x + 0.041666668f) * x + 0.16666667f) * x + 0.5f) * x + 1.0f) * x + 1.0f;
}

INCLUDE_ASM("_Unknown/func_0036A428", func_0036A428__15cPS2GraphicsManPci);
#ifdef SKIP_ASM
// Fills table with view index's 256-entry depth fog CLUT (swizzled CSM1 order): the fog colour, with an alpha that
// ramps from 0 at the far plane's depth to 0x80 at the near plane's (linearly, or by exp(-d) or exp(-d^2) when the
// exponent is 1 or 2). Skipped when the inputs match the last build for this view.
void cPS2GraphicsMan::func_0036A428(char* table, int index)
{
    tUnknownDepthFogState* state = &Unknown6C64[index];
    t4Vector nearPoint = Unknown5930[index] * t4Vector(0.0f, 0.0f, state->NearPlane, 1.0f);
    t4Vector farPoint = Unknown5930[index] * t4Vector(0.0f, 0.0f, state->FarPlane, 1.0f);
    nearPoint *= 1.0f / nearPoint.w;
    farPoint *= 1.0f / farPoint.w;
    int nearIndex = bracket(0, static_cast<int>(nearPoint.z) >> 8, 0xFF);
    int farIndex = bracket(0, static_cast<int>(farPoint.z) >> 8, 0xFF);
    int range = nearIndex - farIndex + 1;
    if (range <= 0) {
        range = 1;
    }
    int colour = static_cast<int>(state->Colour.R * 255.0f) | static_cast<int>(state->Colour.G * 255.0f) << 8 |
                 static_cast<int>(state->Colour.B * 255.0f) << 16;
    float scale = 1.0f / range;
    if (D_004A41A8[index] != 0 && nearIndex == D_004A5A28[index] && farIndex == D_004A5A30[index] &&
        colour == D_004A5A38[index] && state->Exponent == D_004A5A40[index] && state->Density == D_004A5A48[index]) {
        return;
    }
    D_004A41A8[index] = 1;
    D_004A5A28[index] = nearIndex;
    D_004A5A30[index] = farIndex;
    D_004A5A38[index] = colour;
    D_004A5A40[index] = state->Exponent;
    D_004A5A48[index] = state->Density;
    tUnknownScratchpadRing* ring = D_004A4474;
    int* clut = reinterpret_cast<int*>(ring->func_0038F460(table, 0x400, 0));
    int i;
    switch (state->Exponent) {
    case 0:
        for (i = 0; i < nearIndex; i++) {
            int slot = (i & ~0x18) | ((i & 8) << 1) | ((i & 0x10) >> 1);
            int ramp = (((farIndex >? i) - farIndex) << 7) / range;
            clut[slot] = colour | bracket(0, ramp, 0x80) << 24;
        }
        break;
    case 1:
        for (i = 0; i < nearIndex; i++) {
            int slot = (i & ~0x18) | ((i & 8) << 1) | ((i & 0x10) >> 1);
            float d = -(state->Density * 0.1f * static_cast<float>(nearIndex - (farIndex >? i) + 1) * scale);
            float fog = bracket(0.0f, func_0036A428_exp(d), 1.0f);
            clut[slot] = colour | static_cast<int>(fog * 128.0f) << 24;
        }
        break;
    case 2:
        for (i = 0; i < nearIndex; i++) {
            int slot = (i & ~0x18) | ((i & 8) << 1) | ((i & 0x10) >> 1);
            float d = state->Density * 0.1f * static_cast<float>(nearIndex - (farIndex >? i) + 1) * scale;
            float fog = bracket(0.0f, func_0036A428_exp(-(d * d)), 1.0f);
            clut[slot] = colour | static_cast<int>(fog * 128.0f) << 24;
        }
        break;
    }
    for (i = nearIndex; i < 0x100; i++) {
        clut[(i & ~0x18) | ((i & 8) << 1) | ((i & 0x10) >> 1)] = colour | 0x80000000;
    }
    ring->func_0038F598(0x400, 4);
}
#endif
