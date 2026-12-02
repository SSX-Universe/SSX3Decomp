#include "common.h"
#include "eamath.h"
#include "animation/animmodel.h"
#include "visualfx/attachedemitterfx.h"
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

INCLUDE_ASM("visualfx/dynamicsprayfx", _$_15cDynamicSprayFX);
#ifdef SKIP_ASM
cDynamicSprayFX::~cDynamicSprayFX()
{
    delete[] Emitters;
    delete[] Profiles;
    delete[] Unknown7C;
}
#endif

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

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E0EE8__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::func_002E0EE8()
{
    cDynamicColourEmitter* emitter = Emitters;
    int attached = Unknown88C->UnknownA0;
    if (UnknownB0 && UnknownBC > 800.0f / 3.6f && UnknownD0->Unknown58 && !attached) {
        t4Vector position = UnknownA0 + Unknown30 * 15.0f;
        func_002DE398(position);
        t4Vector velocity = getVelocity() * Profiles[0].Unknown[0] + GroundNormal * Profiles[0].Unknown[1] +
                            GroundNormal * Profiles[0].Unknown[2] * UnknownBC;
        emitter->update(&position, &velocity, &Unknown90, true, 1.0f / 60.0f);
    } else {
        emitter->update(&UnknownA0, 0, 0, false, 1.0f / 60.0f);
    }
}
#endif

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

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E1F70__15cDynamicSprayFX);
#ifdef SKIP_ASM
static inline float clamp01(float x)
{
    float r = 0.0f;
    if (x >= 0.0f) {
        r = x <? 1.0f;
    }
    return r;
}

void cDynamicSprayFX::func_002E1F70()
{
    bool growing = false;
    cDynamicColourEmitter* emitter = &Emitters[8];
    if (!UnknownB0 || UnknownD0->Unknown5C < 0.01f) {
        Unknown10 = (Unknown10 - 1.0f / 60.0f) >? 0.0f;
    } else {
        growing = true;
        Unknown10 = (Unknown10 + 0.6f / 60.0f) <? UnknownD0->Unknown5C;
    }
    if (!UnknownB0 && getVelocity().z < -12000.0f / 3.6f) {
        Unknown10 = 0;
    } else if (UnknownBC < 1000.0f / 3.6f) {
        Unknown10 = 0;
    }
    t4Vector position = UnknownA0;
    if (!growing && Unknown10 > 0.0f) {
        float strength = Unknown10 * 1.25f;
        float alpha = clamp01(strength);
        if (getVelocity().z < 0.0f) {
            float fade = (getVelocity().z + 12000.0f / 3.6f) / (12000.0f / 3.6f);
            alpha *= clamp01(fade);
        }
        t4Vector colour = Unknown90;
        colour.w = alpha;
        t4Vector velocity = getVelocity() * Profiles[8].Unknown[0] + Unknown30 * Profiles[8].Unknown[1] +
                            Unknown30 * Profiles[8].Unknown[2] * UnknownBC;
        func_002DE398(position);
        emitter->update(&position, &velocity, &colour, true, 1.0f / 60.0f);
    } else {
        emitter->update(&UnknownA0, 0, 0, false, 1.0f / 60.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E2260__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::func_002E2260()
{
    cDynamicColourEmitter* emitter = &Emitters[9];
    if (Unknown04 > 0.0f && UnknownB8 > 300.0f / 3.6f) {
        float strength = Unknown04 * 1.5f;
        float alpha = 0.0f;
        if (strength >= 0.0f) {
            alpha = strength <? 1.0f;
        }
        t4Vector colour = Unknown90;
        colour.w = alpha;
        t4Vector position = AnimModel->SkelMatrices[Unknown7C[Unknown78]].getOffset();
        t4Vector velocity = Velocity * Profiles[9].Unknown[0];
        emitter->update(&position, &velocity, &colour, true, 1.0f / 60.0f);
        Unknown78++;
        if (Unknown78 >= 30) {
            Unknown78 = 0;
        }
        if (UnknownD4 != 2) {
            Unknown04 = (Unknown04 - 1.0f / 60.0f) >? 0.0f;
        }
    } else {
        t4Vector position = AnimModel->SkelMatrices[HipSkelIndex].getOffset();
        emitter->update(&position, 0, 0, false, 1.0f / 60.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E23E0__15cDynamicSprayFXRC8t4VectorT1ifi);
#ifdef SKIP_ASM
void cDynamicSprayFX::func_002E23E0(const t4Vector& pos, const t4Vector& normal, int surface, float speed, int unknown)
{
    t4Vector delta = UnknownF0 - pos;
    float speedAbs = EA::Math::fAbs(speed);
    float distance = EA::Math::fAbs(~delta);
    float limit = 180.0f;
    if (Unknown124) {
        limit = 100.0f;
    }
    if (UnknownE0 < speedAbs) {
        if (limit < distance || (DoForceBoardVisualFXForNIS() && IsOnGroundInNIS())) {
            if (!unknown) {
                UnknownE0 = speedAbs + speedAbs;
            } else {
                UnknownE0 = speedAbs;
            }
            UnknownF0 = pos;
            Unknown100 = normal;
            Unknown110 = surface;
            Unknown114 = unknown;
        }
    }
}
#endif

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
#ifdef SKIP_ASM
// Picks which of the ten emitters run for the rider's level of detail (cRider::mRiderLOD, copied to 0x128).
void cDynamicSprayFX::func_002E2550()
{
    int lod = mRiderLOD;
    bool nearOrNIS;
    Unknown128 = lod;
    switch (lod) {
    case 0:
        Emitters[5].m_enabled = true;
        Emitters[6].m_enabled = true;
        Emitters[0].m_enabled = true;
        nearOrNIS = Unknown124 || mPlayingNIS;
        Emitters[4].m_enabled = nearOrNIS;
        Emitters[1].m_enabled = Unknown124;
        Emitters[2].m_enabled = Unknown124;
        Emitters[3].m_enabled = Unknown124;
        Emitters[7].m_enabled = Unknown124;
        Emitters[8].m_enabled = Unknown124;
        Emitters[9].m_enabled = Unknown124;
        break;
    case 1:
        Emitters[5].m_enabled = lod;
        Emitters[6].m_enabled = lod;
        Emitters[0].m_enabled = lod;
        Emitters[1].m_enabled = Unknown124;
        Emitters[2].m_enabled = Unknown124;
        Emitters[3].m_enabled = Unknown124;
        Emitters[7].m_enabled = Unknown124;
        Emitters[8].m_enabled = Unknown124;
        Emitters[4].m_enabled = false;
        Emitters[9].m_enabled = false;
        break;
    default:
        Emitters[5].m_enabled = true;
        Emitters[6].m_enabled = Unknown124;
        Emitters[1].m_enabled = false;
        Emitters[0].m_enabled = false;
        Emitters[2].m_enabled = false;
        Emitters[3].m_enabled = false;
        Emitters[7].m_enabled = false;
        Emitters[4].m_enabled = false;
        Emitters[8].m_enabled = false;
        Emitters[9].m_enabled = false;
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E26B8__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Resizes the particle profiles of emitters 5 and 6 for the rider's view (set at 0x124), then restarts them.
void cDynamicSprayFX::func_002E26B8()
{
    Unknown124 = ViewIndex >= 0;
    if (Unknown124) {
        Profiles[5].Data.Size = 55.0f;
        Profiles[5].Data.SizeR = 25.0f;
        Profiles[5].Data.SizeFinal = 170.0f;
        Profiles[6].Data.Size = 30.0f;
        Profiles[6].Data.SizeR = 20.0f;
        Profiles[6].Data.SizeFinal = 60.0f;
    } else {
        Profiles[5].Data.Size = 24.75f;
        Profiles[5].Data.SizeR = 5.0f;
        Profiles[5].Data.SizeFinal = 76.5f;
        Profiles[6].Data.Size = 19.5f;
        Profiles[6].Data.SizeR = 8.0f;
        Profiles[6].Data.SizeFinal = 39.0f;
    }
    Emitters[5].setupEmitter(&Profiles[5].Data, Emitters[5].m_emitter.SeedX0);
    Emitters[6].setupEmitter(&Profiles[6].Data, Emitters[6].m_emitter.SeedX0);
}
#endif

