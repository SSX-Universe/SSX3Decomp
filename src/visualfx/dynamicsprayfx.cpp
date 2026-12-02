#include "common.h"
#include "eamath.h"
#include "visualfx/dynamicsprayfx.h"
#include "visualfx/splashfx.h"

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002DE398__15cDynamicSprayFXR8t4Vector);
#ifdef SKIP_ASM
void cDynamicSprayFX::func_002DE398(t4Vector& pos)
{
    float spread = (1.0f - EA::Math::fAbs(Unknown12C)) * 55.0f;
    pos += Unknown50 * (Unknown12C * 55.0f + FXRand(-spread, spread));
    pos += Unknown40 * FXRand(-10.0f, 10.0f);
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", __15cDynamicSprayFXi);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002DF1C8);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002DF3B0__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::func_002DF3B0()
{
    Unknown90 = t4Vector(1.0f, 1.0f, 1.0f, 1.0f);
    Unknown120 = 0.5f;
    Unknown10 = 0;
    Unknown74 = 0;
    Unknown04 = 0;
    Unknown1C = 0;
    Unknown80 = 0;
    Unknown78 = 0;
    UnknownE0 = 0;
    Unknown12C = 0;
    if (Unknown124 != (ViewIndex >= 0)) {
        func_002E26B8();
    }
    func_002E2550();
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002DF448__15cDynamicSprayFX);
#ifdef SKIP_ASM
// The float is read from the emitter at 0x58, which is tParticleEmitter::SeedX0 in the current layout;
// what it is for this class is not known. The emitter address is built as offset + base: retail's addu has the
// operands in that order, and only the integer form gives it (matching device).
void cDynamicSprayFX::func_002DF448()
{
    int i = 0;
    do {
        cDynamicColourEmitter* emitter =
            reinterpret_cast<cDynamicColourEmitter*>(i * sizeof(cDynamicColourEmitter) + reinterpret_cast<int>(Emitters));
        emitter->setupEmitter(&Profiles[i].Data, emitter->m_emitter.SeedX0);
        i++;
    } while (i < 10);
    Unknown60 = 0;
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002DF4D0);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002DF920__15cDynamicSprayFX);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002DFE88);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E02B8);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E0EE8);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E10B8__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::func_002E10B8()
{
    Unknown18 = 1;
    Unknown20 = 0;
    Unknown24 = FXRand(0.4f, 0.5f);
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E1120);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E1598);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E1A80);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E1F70);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E2260);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E23E0__15cDynamicSprayFXRC8t4VectorT1ifi);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E24D0__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::func_002E24D0()
{
    if (mIsRiderOnScreen) {
        for (int i = 0; i < 10; i++) {
            cDynamicColourEmitter* emitter = &Emitters[i];
            if (emitter->m_enabled && emitter->getEnabledCount() > 0) {
                emitter->render(static_cast<eGMDrawLayer>(7));
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E2550__15cDynamicSprayFX);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E26B8__15cDynamicSprayFX);

