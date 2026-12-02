#include "common.h"
#include "visualfx/playerindicatorfx.h"
#include "eamath.h"

// A global float (small data, unnamed) written by func_002F6B88; the PSP reads its counterpart as the pulse step.
extern float D_004A55AC;

INCLUDE_ASM("visualfx/playerindicatorfx", __18cPlayerIndicatorFXi);
#ifdef SKIP_ASM
cPlayerIndicatorFX::cPlayerIndicatorFX()
{
    func_002E3930();
}
#endif

INCLUDE_ASM("visualfx/playerindicatorfx", _$_18cPlayerIndicatorFX);
#ifdef SKIP_ASM
cPlayerIndicatorFX::~cPlayerIndicatorFX()
{
}
#endif

INCLUDE_ASM("visualfx/playerindicatorfx", func_002E3930__18cPlayerIndicatorFX);
#ifdef SKIP_ASM
// PSP cPlayerIndicatorFX::reset.
void cPlayerIndicatorFX::func_002E3930()
{
    MinColor = tARGB(0.5f, 1.0f, 0.0f, 0.0f);
    MaxColor = tARGB(0.7f, 1.0f, 0.7f, 0.7f);
    CurColor = MinColor;
    PulseAng = 0.0f;
}
#endif

INCLUDE_ASM("visualfx/playerindicatorfx", func_002E39D8__18cPlayerIndicatorFX);
#ifdef SKIP_ASM
// PSP cPlayerIndicatorFX::update: pulses CurColor between MinColor and MaxColor.
void cPlayerIndicatorFX::func_002E39D8()
{
    if (isHuman()) {
        PulseAng = minradian(PulseAng + D_004A55AC * (1.0f / 60.0f));
        float t = EA::Math::fCos(PulseAng) * 0.5f + 0.5f;
        float s = 1.0f - t;
        CurColor.A = t * MinColor.A + s * MaxColor.A;
        CurColor.R = t * MinColor.R + s * MaxColor.R;
        CurColor.G = t * MinColor.G + s * MaxColor.G;
        CurColor.B = t * MinColor.B + s * MaxColor.B;
    }
}
#endif

INCLUDE_ASM("visualfx/playerindicatorfx", func_002E3AF8__18cPlayerIndicatorFX);

