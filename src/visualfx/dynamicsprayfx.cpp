#include "common.h"
#include "eamath.h"
#include "path/pathsys.h"
#include "ai/rideranim.h"
#include "ai/riderhandler.h"
#include "animation/animmodel.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "util/surfprop.h"
#include "visualfx/attachedemitterfx.h"
#include "visualfx/dynamicsprayfx.h"
#include "visualfx/renderstateman.h"
#include "visualfx/splashfx.h"
#include "confman/cmrender.h"

#ifdef SKIP_ASM
// x clamped to [lo, hi]. The limits are arguments: retail loads hi before the test, which an inline <? alone
// doesn't give.
static inline float clampf(float x, float lo, float hi)
{
    float r;
    if (x >= lo) {
        r = x <? hi;
    } else {
        r = lo;
    }
    return r;
}

#endif

#ifdef SKIP_ASM
// The smaller of a and b, as a compare and branch (fMin would give min.s).
static inline float minf(float a, float b)
{
    return a <= b ? a : b;
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", jitterPosition__15cDynamicSprayFXR8t4Vector);
#ifdef SKIP_ASM
void cDynamicSprayFX::jitterPosition(t4Vector& pos)
{
    float spread = (1.0f - EA::Math::fAbs(Unknown12C)) * 55.0f;
    pos += Unknown50 * (Unknown12C * 55.0f + FXRand(-spread, spread));
    pos += Unknown40 * FXRand(-10.0f, 10.0f);
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", __15cDynamicSprayFXi);
#ifdef SKIP_ASM
// Fills in the ten emitters' particle profiles.
cDynamicSprayFX::cDynamicSprayFX()
{
    Unknown10 = 0;
    Unknown14 = 0;
    Unknown18 = 0;
    Unknown20 = 0;
    Unknown24 = 0;
    UnknownE0 = 0;
    Unknown110 = 0;
    Unknown08 = 50.0f;
    Unknown0C = 1;
    Unknown60 = 1;
    Emitters = new ("DynamicSprayEmitter", 0, 0) cDynamicColourEmitter[10];
    Profiles = new ("DynamicSprayData", 0, 0) tSprayProfile[10];
    Profiles[0].Data.NumParticles = 2;
    Profiles[0].Data.NumBlur = 0;
    Profiles[0].Data.Duration = -1.0f;
    Profiles[0].Data.Damp = 2.5f;
    Profiles[0].Data.Size = 10.0f;
    Profiles[0].Data.Life = 0.6f;
    Profiles[0].Data.SizeR = 10.0f;
    Profiles[0].Data.LifeR = 0.0f;
    Profiles[0].Data.BlurStep = 0.0f;
    Profiles[0].Data.OffX = 0.0f;
    Profiles[0].Data.OffY = 0.0f;
    Profiles[0].Data.OffZ = 0.0f;
    Profiles[0].Data.R0X = 5.0f;
    Profiles[0].Data.R0Y = 5.0f;
    Profiles[0].Data.R0Z = 5.0f;
    Profiles[0].Data.R1X = 0.0f;
    Profiles[0].Data.R1Y = 0.0f;
    Profiles[0].Data.R1Z = 0.0f;
    Profiles[0].Data.VelX = 0.0f;
    Profiles[0].Data.VelY = 0.0f;
    Profiles[0].Data.VelZ = 0.0f;
    Profiles[0].Data.R0VX = 50.0f;
    Profiles[0].Data.R0VY = 0.0f;
    Profiles[0].Data.R0VZ = 0.0f;
    Profiles[0].Data.R1VX = 0.0f;
    Profiles[0].Data.R1VY = 50.0f;
    Profiles[0].Data.R1VZ = 0.0f;
    Profiles[0].Data.R2VX = 0.0f;
    Profiles[0].Data.R2VY = 0.0f;
    Profiles[0].Data.R2VZ = 50.0f;
    Profiles[0].Data.ForceX = 0.0f;
    Profiles[0].Data.ForceY = 0.0f;
    Profiles[0].Data.ForceZ = -150.0f;
    Profiles[0].Data.StartColA = 0.4f;
    Profiles[0].Data.StartColR = 1.0f;
    Profiles[0].Data.StartColG = 1.0f;
    Profiles[0].Data.StartColB = 1.0f;
    Profiles[0].Data.EndColA = 0.0f;
    Profiles[0].Data.EndColR = 1.0f;
    Profiles[0].Data.EndColG = 1.0f;
    Profiles[0].Data.EndColB = 1.0f;
    Profiles[0].Data.R0A = 0.0f;
    Profiles[0].Data.R0R = 0.0f;
    Profiles[0].Data.R0G = 0.0f;
    Profiles[0].Data.R0B = 0.0f;
    Profiles[0].Data.R1A = 0.0f;
    Profiles[0].Data.R1R = 0.0f;
    Profiles[0].Data.R1G = 0.0f;
    Profiles[0].Data.R1B = 0.0f;
    Profiles[0].Data.BlendMode = 1;
    Profiles[0].Data.SizeFinal = 35.0f;
    Profiles[0].Data.TextureId = 5;
    Profiles[0].Data.NumFlipTextures = 1;
    Profiles[0].Data.FlipTextureRate = 20.0f;
    Profiles[0].Unknown[0] = 0.4f;
    Profiles[0].Unknown[1] = 0.0f;
    Profiles[0].Unknown[2] = 0.0f;
    Profiles[0].Unknown[3] = 0.0f;
    Profiles[1].Data.NumParticles = 5;
    Profiles[1].Data.NumBlur = 0;
    Profiles[1].Data.Duration = -1.0f;
    Profiles[1].Data.Damp = 1.0f;
    Profiles[1].Data.Size = 8.0f;
    Profiles[1].Data.Life = 1.0f;
    Profiles[1].Data.SizeR = 6.0f;
    Profiles[1].Data.LifeR = 0.0f;
    Profiles[1].Data.BlurStep = 0.0f;
    Profiles[1].Data.OffX = 0.0f;
    Profiles[1].Data.OffY = 0.0f;
    Profiles[1].Data.OffZ = 0.0f;
    Profiles[1].Data.R0X = 0.0f;
    Profiles[1].Data.R0Y = 0.0f;
    Profiles[1].Data.R0Z = 0.0f;
    Profiles[1].Data.R1X = 0.0f;
    Profiles[1].Data.R1Y = 0.0f;
    Profiles[1].Data.R1Z = 0.0f;
    Profiles[1].Data.VelX = 0.0f;
    Profiles[1].Data.VelY = 0.0f;
    Profiles[1].Data.VelZ = 0.0f;
    Profiles[1].Data.R0VX = 200.0f;
    Profiles[1].Data.R0VY = 0.0f;
    Profiles[1].Data.R0VZ = 0.0f;
    Profiles[1].Data.R1VX = 0.0f;
    Profiles[1].Data.R1VY = 200.0f;
    Profiles[1].Data.R1VZ = 0.0f;
    Profiles[1].Data.R2VX = 0.0f;
    Profiles[1].Data.R2VY = 0.0f;
    Profiles[1].Data.R2VZ = 200.0f;
    Profiles[1].Data.ForceX = 0.0f;
    Profiles[1].Data.ForceY = 0.0f;
    Profiles[1].Data.ForceZ = -3000.0f;
    Profiles[1].Data.StartColA = 1.0f;
    Profiles[1].Data.StartColR = 1.0f;
    Profiles[1].Data.StartColG = 1.0f;
    Profiles[1].Data.StartColB = 1.0f;
    Profiles[1].Data.EndColA = 1.0f;
    Profiles[1].Data.EndColR = 1.0f;
    Profiles[1].Data.EndColG = 1.0f;
    Profiles[1].Data.EndColB = 1.0f;
    Profiles[1].Data.R0A = 0.0f;
    Profiles[1].Data.R0R = 0.0f;
    Profiles[1].Data.R0G = 0.0f;
    Profiles[1].Data.R0B = 0.0f;
    Profiles[1].Data.R1A = 0.0f;
    Profiles[1].Data.R1R = 0.0f;
    Profiles[1].Data.R1G = 0.0f;
    Profiles[1].Data.R1B = 0.0f;
    Profiles[1].Data.BlendMode = 1;
    Profiles[1].Data.SizeFinal = 0.0f;
    Profiles[1].Data.TextureId = 14;
    Profiles[1].Data.NumFlipTextures = 8;
    Profiles[1].Data.FlipTextureRate = 30.0f;
    Profiles[1].Unknown[0] = 0.4f;
    Profiles[1].Unknown[1] = 1000.0f;
    Profiles[1].Unknown[2] = 0.02f;
    Profiles[1].Unknown[3] = 0.15f;
    Profiles[2].Data.NumParticles = 6;
    Profiles[2].Data.NumBlur = 0;
    Profiles[2].Data.Duration = -1.0f;
    Profiles[2].Data.Damp = 1.0f;
    Profiles[2].Data.Size = 2.5f;
    Profiles[2].Data.Life = 1.0f;
    Profiles[2].Data.SizeR = 1.2f;
    Profiles[2].Data.LifeR = 0.0f;
    Profiles[2].Data.BlurStep = 0.0f;
    Profiles[2].Data.OffX = 0.0f;
    Profiles[2].Data.OffY = 0.0f;
    Profiles[2].Data.OffZ = 0.0f;
    Profiles[2].Data.R0X = 0.0f;
    Profiles[2].Data.R0Y = 0.0f;
    Profiles[2].Data.R0Z = 0.0f;
    Profiles[2].Data.R1X = 0.0f;
    Profiles[2].Data.R1Y = 0.0f;
    Profiles[2].Data.R1Z = 0.0f;
    Profiles[2].Data.VelX = 0.0f;
    Profiles[2].Data.VelY = 0.0f;
    Profiles[2].Data.VelZ = 0.0f;
    Profiles[2].Data.R0VX = 200.0f;
    Profiles[2].Data.R0VY = 0.0f;
    Profiles[2].Data.R0VZ = 0.0f;
    Profiles[2].Data.R1VX = 0.0f;
    Profiles[2].Data.R1VY = 200.0f;
    Profiles[2].Data.R1VZ = 0.0f;
    Profiles[2].Data.R2VX = 0.0f;
    Profiles[2].Data.R2VY = 0.0f;
    Profiles[2].Data.R2VZ = 200.0f;
    Profiles[2].Data.ForceX = 0.0f;
    Profiles[2].Data.ForceY = 0.0f;
    Profiles[2].Data.ForceZ = -3000.0f;
    Profiles[2].Data.StartColA = 1.0f;
    Profiles[2].Data.StartColR = 1.0f;
    Profiles[2].Data.StartColG = 1.0f;
    Profiles[2].Data.StartColB = 1.0f;
    Profiles[2].Data.EndColA = 1.0f;
    Profiles[2].Data.EndColR = 1.0f;
    Profiles[2].Data.EndColG = 1.0f;
    Profiles[2].Data.EndColB = 1.0f;
    Profiles[2].Data.R0A = 0.0f;
    Profiles[2].Data.R0R = 0.0f;
    Profiles[2].Data.R0G = 0.0f;
    Profiles[2].Data.R0B = 0.0f;
    Profiles[2].Data.R1A = 0.0f;
    Profiles[2].Data.R1R = 0.0f;
    Profiles[2].Data.R1G = 0.0f;
    Profiles[2].Data.R1B = 0.0f;
    Profiles[2].Data.BlendMode = 1;
    Profiles[2].Data.SizeFinal = 2.5f;
    Profiles[2].Data.TextureId = 14;
    Profiles[2].Data.NumFlipTextures = 8;
    Profiles[2].Data.FlipTextureRate = 45.0f;
    Profiles[2].Unknown[0] = 0.4f;
    Profiles[2].Unknown[1] = 1000.0f;
    Profiles[2].Unknown[2] = 0.02f;
    Profiles[2].Unknown[3] = 0.3f;
    Profiles[3].Data.NumParticles = 3;
    Profiles[3].Data.NumBlur = 0;
    Profiles[3].Data.Duration = -1.0f;
    Profiles[3].Data.Damp = 1.0f;
    Profiles[3].Data.Size = 3.5f;
    Profiles[3].Data.Life = 1.0f;
    Profiles[3].Data.SizeR = 1.2f;
    Profiles[3].Data.LifeR = 0.0f;
    Profiles[3].Data.BlurStep = 0.0f;
    Profiles[3].Data.OffX = 0.0f;
    Profiles[3].Data.OffY = 0.0f;
    Profiles[3].Data.OffZ = 0.0f;
    Profiles[3].Data.R0X = 0.0f;
    Profiles[3].Data.R0Y = 0.0f;
    Profiles[3].Data.R0Z = 0.0f;
    Profiles[3].Data.R1X = 0.0f;
    Profiles[3].Data.R1Y = 0.0f;
    Profiles[3].Data.R1Z = 0.0f;
    Profiles[3].Data.VelX = 0.0f;
    Profiles[3].Data.VelY = 0.0f;
    Profiles[3].Data.VelZ = 0.0f;
    Profiles[3].Data.R0VX = 100.0f;
    Profiles[3].Data.R0VY = 0.0f;
    Profiles[3].Data.R0VZ = 0.0f;
    Profiles[3].Data.R1VX = 0.0f;
    Profiles[3].Data.R1VY = 100.0f;
    Profiles[3].Data.R1VZ = 0.0f;
    Profiles[3].Data.R2VX = 0.0f;
    Profiles[3].Data.R2VY = 0.0f;
    Profiles[3].Data.R2VZ = 100.0f;
    Profiles[3].Data.ForceX = 0.0f;
    Profiles[3].Data.ForceY = 0.0f;
    Profiles[3].Data.ForceZ = -2500.0f;
    Profiles[3].Data.StartColA = 1.0f;
    Profiles[3].Data.StartColR = 0.2f;
    Profiles[3].Data.StartColG = 0.2f;
    Profiles[3].Data.StartColB = 0.2f;
    Profiles[3].Data.EndColA = 1.0f;
    Profiles[3].Data.EndColR = 0.2f;
    Profiles[3].Data.EndColG = 0.2f;
    Profiles[3].Data.EndColB = 0.2f;
    Profiles[3].Data.R0A = 0.0f;
    Profiles[3].Data.R0R = 0.0f;
    Profiles[3].Data.R0G = 0.0f;
    Profiles[3].Data.R0B = 0.0f;
    Profiles[3].Data.R1A = 0.0f;
    Profiles[3].Data.R1R = 0.0f;
    Profiles[3].Data.R1G = 0.0f;
    Profiles[3].Data.R1B = 0.0f;
    Profiles[3].Data.BlendMode = 1;
    Profiles[3].Data.SizeFinal = 0.0f;
    Profiles[3].Data.TextureId = 14;
    Profiles[3].Data.NumFlipTextures = 8;
    Profiles[3].Data.FlipTextureRate = 45.0f;
    Profiles[3].Unknown[0] = 1.0f;
    Profiles[3].Unknown[1] = 900.0f;
    Profiles[3].Unknown[2] = 0.12f;
    Profiles[3].Unknown[3] = 0.25f;
    Profiles[4].Data.NumParticles = 1;
    Profiles[4].Data.NumBlur = 0;
    Profiles[4].Data.Duration = -1.0f;
    Profiles[4].Data.Damp = 1.1f;
    Profiles[4].Data.Size = 5.0f;
    Profiles[4].Data.Life = 0.45f;
    Profiles[4].Data.SizeR = 0.0f;
    Profiles[4].Data.LifeR = 0.0f;
    Profiles[4].Data.BlurStep = 0.0f;
    Profiles[4].Data.OffX = 0.0f;
    Profiles[4].Data.OffY = 0.0f;
    Profiles[4].Data.OffZ = 0.0f;
    Profiles[4].Data.R0X = 0.0f;
    Profiles[4].Data.R0Y = 0.0f;
    Profiles[4].Data.R0Z = 0.0f;
    Profiles[4].Data.R1X = 0.0f;
    Profiles[4].Data.R1Y = 0.0f;
    Profiles[4].Data.R1Z = 0.0f;
    Profiles[4].Data.VelX = 0.0f;
    Profiles[4].Data.VelY = 0.0f;
    Profiles[4].Data.VelZ = 0.0f;
    Profiles[4].Data.R0VX = 40.0f;
    Profiles[4].Data.R0VY = 0.0f;
    Profiles[4].Data.R0VZ = 0.0f;
    Profiles[4].Data.R1VX = 40.0f;
    Profiles[4].Data.R1VY = 0.0f;
    Profiles[4].Data.R1VZ = 0.0f;
    Profiles[4].Data.R2VX = 0.0f;
    Profiles[4].Data.R2VY = 0.0f;
    Profiles[4].Data.R2VZ = 40.0f;
    Profiles[4].Data.ForceX = 0.0f;
    Profiles[4].Data.ForceY = 0.0f;
    Profiles[4].Data.ForceZ = 300.0f;
    Profiles[4].Data.StartColA = 0.08f;
    Profiles[4].Data.StartColR = 1.0f;
    Profiles[4].Data.StartColG = 1.0f;
    Profiles[4].Data.StartColB = 1.0f;
    Profiles[4].Data.EndColA = 0.0f;
    Profiles[4].Data.EndColR = 1.0f;
    Profiles[4].Data.EndColG = 1.0f;
    Profiles[4].Data.EndColB = 1.0f;
    Profiles[4].Data.R0A = 0.0f;
    Profiles[4].Data.R0R = 0.0f;
    Profiles[4].Data.R0G = 0.0f;
    Profiles[4].Data.R0B = 0.0f;
    Profiles[4].Data.R1A = 0.0f;
    Profiles[4].Data.R1R = 0.0f;
    Profiles[4].Data.R1G = 0.0f;
    Profiles[4].Data.R1B = 0.0f;
    Profiles[4].Data.BlendMode = 1;
    Profiles[4].Data.SizeFinal = 32.0f;
    Profiles[4].Data.TextureId = 25;
    Profiles[4].Data.NumFlipTextures = 1;
    Profiles[4].Data.FlipTextureRate = 20.0f;
    Profiles[4].Unknown[0] = 1.0f;
    Profiles[4].Unknown[1] = 0.0f;
    Profiles[4].Unknown[2] = 0.0f;
    Profiles[4].Unknown[3] = 0.0f;
    Profiles[5].Data.NumParticles = 2;
    Profiles[5].Data.NumBlur = 0;
    Profiles[5].Data.Duration = -1.0f;
    Profiles[5].Data.Damp = 4.0f;
    Profiles[5].Data.Size = 55.0f;
    Profiles[5].Data.Life = 1.0f;
    Profiles[5].Data.SizeR = 25.0f;
    Profiles[5].Data.LifeR = 0.0f;
    Profiles[5].Data.BlurStep = 0.0f;
    Profiles[5].Data.OffX = 0.0f;
    Profiles[5].Data.OffY = 0.0f;
    Profiles[5].Data.OffZ = 0.0f;
    Profiles[5].Data.R0X = 60.0f;
    Profiles[5].Data.R0Y = 60.0f;
    Profiles[5].Data.R0Z = 10.0f;
    Profiles[5].Data.R1X = 0.0f;
    Profiles[5].Data.R1Y = 0.0f;
    Profiles[5].Data.R1Z = 0.0f;
    Profiles[5].Data.VelX = 0.0f;
    Profiles[5].Data.VelY = 0.0f;
    Profiles[5].Data.VelZ = 400.0f;
    Profiles[5].Data.R0VX = 500.0f;
    Profiles[5].Data.R0VY = 0.0f;
    Profiles[5].Data.R0VZ = 0.0f;
    Profiles[5].Data.R1VX = 0.0f;
    Profiles[5].Data.R1VY = 500.0f;
    Profiles[5].Data.R1VZ = 0.0f;
    Profiles[5].Data.R2VX = 0.0f;
    Profiles[5].Data.R2VY = 0.0f;
    Profiles[5].Data.R2VZ = 200.0f;
    Profiles[5].Data.ForceX = 0.0f;
    Profiles[5].Data.ForceY = 0.0f;
    Profiles[5].Data.ForceZ = -1800.0f;
    Profiles[5].Data.StartColA = 0.6f;
    Profiles[5].Data.StartColR = 1.0f;
    Profiles[5].Data.StartColG = 1.0f;
    Profiles[5].Data.StartColB = 1.0f;
    Profiles[5].Data.EndColA = 0.0f;
    Profiles[5].Data.EndColR = 1.0f;
    Profiles[5].Data.EndColG = 1.0f;
    Profiles[5].Data.EndColB = 1.0f;
    Profiles[5].Data.R0A = 0.0f;
    Profiles[5].Data.R0R = 0.0f;
    Profiles[5].Data.R0G = 0.0f;
    Profiles[5].Data.R0B = 0.0f;
    Profiles[5].Data.R1A = 0.0f;
    Profiles[5].Data.R1R = 0.0f;
    Profiles[5].Data.R1G = 0.0f;
    Profiles[5].Data.R1B = 0.0f;
    Profiles[5].Data.BlendMode = 1;
    Profiles[5].Data.SizeFinal = 170.0f;
    Profiles[5].Data.TextureId = 6;
    Profiles[5].Data.NumFlipTextures = 1;
    Profiles[5].Data.FlipTextureRate = 20.0f;
    Profiles[5].Unknown[0] = 0.0f;
    Profiles[5].Unknown[1] = 0.0f;
    Profiles[5].Unknown[2] = 0.0f;
    Profiles[5].Unknown[3] = 0.0f;
    Profiles[6].Data.NumParticles = 1;
    Profiles[6].Data.NumBlur = 0;
    Profiles[6].Data.Duration = -1.0f;
    Profiles[6].Data.Damp = 4.0f;
    Profiles[6].Data.Size = 30.0f;
    Profiles[6].Data.Life = 1.0f;
    Profiles[6].Data.SizeR = 20.0f;
    Profiles[6].Data.LifeR = 0.0f;
    Profiles[6].Data.BlurStep = 0.0f;
    Profiles[6].Data.OffX = 0.0f;
    Profiles[6].Data.OffY = 0.0f;
    Profiles[6].Data.OffZ = 0.0f;
    Profiles[6].Data.R0X = 10.0f;
    Profiles[6].Data.R0Y = 10.0f;
    Profiles[6].Data.R0Z = 0.0f;
    Profiles[6].Data.R1X = 0.0f;
    Profiles[6].Data.R1Y = 0.0f;
    Profiles[6].Data.R1Z = 0.0f;
    Profiles[6].Data.VelX = 0.0f;
    Profiles[6].Data.VelY = 0.0f;
    Profiles[6].Data.VelZ = 200.0f;
    Profiles[6].Data.R0VX = 60.0f;
    Profiles[6].Data.R0VY = 0.0f;
    Profiles[6].Data.R0VZ = 0.0f;
    Profiles[6].Data.R1VX = 0.0f;
    Profiles[6].Data.R1VY = 60.0f;
    Profiles[6].Data.R1VZ = 0.0f;
    Profiles[6].Data.R2VX = 0.0f;
    Profiles[6].Data.R2VY = 0.0f;
    Profiles[6].Data.R2VZ = 0.0f;
    Profiles[6].Data.ForceX = 0.0f;
    Profiles[6].Data.ForceY = 0.0f;
    Profiles[6].Data.ForceZ = -1250.0f;
    Profiles[6].Data.StartColA = 0.5f;
    Profiles[6].Data.StartColR = 1.0f;
    Profiles[6].Data.StartColG = 1.0f;
    Profiles[6].Data.StartColB = 1.0f;
    Profiles[6].Data.EndColA = 0.0f;
    Profiles[6].Data.EndColR = 1.0f;
    Profiles[6].Data.EndColG = 1.0f;
    Profiles[6].Data.EndColB = 1.0f;
    Profiles[6].Data.R0A = 0.0f;
    Profiles[6].Data.R0R = 0.0f;
    Profiles[6].Data.R0G = 0.0f;
    Profiles[6].Data.R0B = 0.0f;
    Profiles[6].Data.R1A = 0.0f;
    Profiles[6].Data.R1R = 0.0f;
    Profiles[6].Data.R1G = 0.0f;
    Profiles[6].Data.R1B = 0.0f;
    Profiles[6].Data.BlendMode = 1;
    Profiles[6].Data.SizeFinal = 60.0f;
    Profiles[6].Data.TextureId = 6;
    Profiles[6].Data.NumFlipTextures = 1;
    Profiles[6].Data.FlipTextureRate = 20.0f;
    Profiles[6].Unknown[0] = 0.0f;
    Profiles[6].Unknown[1] = 0.0f;
    Profiles[6].Unknown[2] = 0.0f;
    Profiles[6].Unknown[3] = 0.0f;
    Profiles[7].Data.NumParticles = 2;
    Profiles[7].Data.NumBlur = 0;
    Profiles[7].Data.Duration = -1.0f;
    Profiles[7].Data.Damp = 1.5f;
    Profiles[7].Data.Size = 30.0f;
    Profiles[7].Data.Life = 0.6f;
    Profiles[7].Data.SizeR = 15.0f;
    Profiles[7].Data.LifeR = 0.0f;
    Profiles[7].Data.BlurStep = 0.0f;
    Profiles[7].Data.OffX = 0.0f;
    Profiles[7].Data.OffY = 0.0f;
    Profiles[7].Data.OffZ = 0.0f;
    Profiles[7].Data.R0X = 0.0f;
    Profiles[7].Data.R0Y = 0.0f;
    Profiles[7].Data.R0Z = 0.0f;
    Profiles[7].Data.R1X = 0.0f;
    Profiles[7].Data.R1Y = 0.0f;
    Profiles[7].Data.R1Z = 0.0f;
    Profiles[7].Data.VelX = 0.0f;
    Profiles[7].Data.VelY = 0.0f;
    Profiles[7].Data.VelZ = 0.0f;
    Profiles[7].Data.R0VX = 40.0f;
    Profiles[7].Data.R0VY = 0.0f;
    Profiles[7].Data.R0VZ = 0.0f;
    Profiles[7].Data.R1VX = 0.0f;
    Profiles[7].Data.R1VY = 40.0f;
    Profiles[7].Data.R1VZ = 0.0f;
    Profiles[7].Data.R2VX = 0.0f;
    Profiles[7].Data.R2VY = 0.0f;
    Profiles[7].Data.R2VZ = 40.0f;
    Profiles[7].Data.ForceX = 0.0f;
    Profiles[7].Data.ForceY = 0.0f;
    Profiles[7].Data.ForceZ = -20.0f;
    Profiles[7].Data.StartColA = 0.3f;
    Profiles[7].Data.StartColR = 1.0f;
    Profiles[7].Data.StartColG = 1.0f;
    Profiles[7].Data.StartColB = 1.0f;
    Profiles[7].Data.EndColA = 0.0f;
    Profiles[7].Data.EndColR = 1.0f;
    Profiles[7].Data.EndColG = 1.0f;
    Profiles[7].Data.EndColB = 1.0f;
    Profiles[7].Data.R0A = 0.0f;
    Profiles[7].Data.R0R = 0.0f;
    Profiles[7].Data.R0G = 0.0f;
    Profiles[7].Data.R0B = 0.0f;
    Profiles[7].Data.R1A = 0.0f;
    Profiles[7].Data.R1R = 0.0f;
    Profiles[7].Data.R1G = 0.0f;
    Profiles[7].Data.R1B = 0.0f;
    Profiles[7].Data.BlendMode = 1;
    Profiles[7].Data.SizeFinal = 65.0f;
    Profiles[7].Data.TextureId = 5;
    Profiles[7].Data.NumFlipTextures = 1;
    Profiles[7].Data.FlipTextureRate = 20.0f;
    Profiles[7].Unknown[0] = 0.65f;
    Profiles[7].Unknown[1] = 20.0f;
    Profiles[7].Unknown[2] = 0.0f;
    Profiles[7].Unknown[3] = 0.0f;
    Profiles[8].Data.NumParticles = 1;
    Profiles[8].Data.NumBlur = 0;
    Profiles[8].Data.Duration = cfm_sav::Render_DynamicSpray_Kicker_Render_DynamicSpray_Kicker_Duration;
    Profiles[8].Data.Damp = cfm_sav::Render_DynamicSpray_Kicker_Render_DynamicSpray_Kicker_Damp;
    Profiles[8].Data.Size = cfm_sav::Render_DynamicSpray_Kicker_Render_DynamicSpray_Kicker_Size;
    Profiles[8].Data.Life = cfm_sav::Render_DynamicSpray_Kicker_Render_DynamicSpray_Kicker_Life;
    Profiles[8].Data.SizeR = cfm_sav::Render_DynamicSpray_Kicker_Render_DynamicSpray_Kicker_SizeR;
    Profiles[8].Data.LifeR = 0.0f;
    Profiles[8].Data.BlurStep = 0.0f;
    Profiles[8].Data.OffX = 0.0f;
    Profiles[8].Data.OffY = 0.0f;
    Profiles[8].Data.OffZ = 0.0f;
    Profiles[8].Data.R0X = 0.0f;
    Profiles[8].Data.R0Y = 0.0f;
    Profiles[8].Data.R0Z = 0.0f;
    Profiles[8].Data.R1X = 0.0f;
    Profiles[8].Data.R1Y = 0.0f;
    Profiles[8].Data.R1Z = 0.0f;
    Profiles[8].Data.VelX = 0.0f;
    Profiles[8].Data.VelY = 0.0f;
    Profiles[8].Data.VelZ = 0.0f;
    Profiles[8].Data.R0VX = 0.0f;
    Profiles[8].Data.R0VY = 0.0f;
    Profiles[8].Data.R0VZ = 0.0f;
    Profiles[8].Data.R1VX = 0.0f;
    Profiles[8].Data.R1VY = 0.0f;
    Profiles[8].Data.R1VZ = 0.0f;
    Profiles[8].Data.R2VX = 0.0f;
    Profiles[8].Data.R2VY = 0.0f;
    Profiles[8].Data.R2VZ = 0.0f;
    Profiles[8].Data.ForceX = 0.0f;
    Profiles[8].Data.ForceY = 0.0f;
    Profiles[8].Data.ForceZ = 0.0f;
    Profiles[8].Data.StartColA = 0.35f;
    Profiles[8].Data.StartColR = 1.0f;
    Profiles[8].Data.StartColG = 1.0f;
    Profiles[8].Data.StartColB = 1.0f;
    Profiles[8].Data.EndColA = 0.0f;
    Profiles[8].Data.EndColR = 1.0f;
    Profiles[8].Data.EndColG = 1.0f;
    Profiles[8].Data.EndColB = 1.0f;
    Profiles[8].Data.R0A = 0.0f;
    Profiles[8].Data.R0R = 0.0f;
    Profiles[8].Data.R0G = 0.0f;
    Profiles[8].Data.R0B = 0.0f;
    Profiles[8].Data.R1A = 0.0f;
    Profiles[8].Data.R1R = 0.0f;
    Profiles[8].Data.R1G = 0.0f;
    Profiles[8].Data.R1B = 0.0f;
    Profiles[8].Data.BlendMode = 1;
    Profiles[8].Data.SizeFinal = 65.0f;
    Profiles[8].Data.TextureId = 5;
    Profiles[8].Data.NumFlipTextures = 1;
    Profiles[8].Data.FlipTextureRate = 20.0f;
    Profiles[8].Unknown[0] = 0.3f;
    Profiles[8].Unknown[1] = 0.0f;
    Profiles[8].Unknown[2] = 0.0f;
    Profiles[8].Unknown[3] = 0.0f;
    Profiles[9].Data.NumParticles = 2;
    Profiles[9].Data.NumBlur = 0;
    Profiles[9].Data.Duration = -1.0f;
    Profiles[9].Data.Damp = 1.5f;
    Profiles[9].Data.Size = 0.00001f;
    Profiles[9].Data.Life = 0.4f;
    Profiles[9].Data.SizeR = 0.0f;
    Profiles[9].Data.LifeR = 0.0f;
    Profiles[9].Data.BlurStep = 0.0f;
    Profiles[9].Data.OffX = 0.0f;
    Profiles[9].Data.OffY = 0.0f;
    Profiles[9].Data.OffZ = 0.0f;
    Profiles[9].Data.R0X = 0.0f;
    Profiles[9].Data.R0Y = 0.0f;
    Profiles[9].Data.R0Z = 0.0f;
    Profiles[9].Data.R1X = 0.0f;
    Profiles[9].Data.R1Y = 0.0f;
    Profiles[9].Data.R1Z = 0.0f;
    Profiles[9].Data.VelX = 0.0f;
    Profiles[9].Data.VelY = 0.0f;
    Profiles[9].Data.VelZ = 0.0f;
    Profiles[9].Data.R0VX = 200.0f;
    Profiles[9].Data.R0VY = 0.0f;
    Profiles[9].Data.R0VZ = 0.0f;
    Profiles[9].Data.R1VX = 0.0f;
    Profiles[9].Data.R1VY = 200.0f;
    Profiles[9].Data.R1VZ = 0.0f;
    Profiles[9].Data.R2VX = 0.0f;
    Profiles[9].Data.R2VY = 0.0f;
    Profiles[9].Data.R2VZ = 200.0f;
    Profiles[9].Data.ForceX = 0.0f;
    Profiles[9].Data.ForceY = 0.0f;
    Profiles[9].Data.ForceZ = 0.0f;
    Profiles[9].Data.StartColA = 0.25f;
    Profiles[9].Data.StartColR = 1.0f;
    Profiles[9].Data.StartColG = 1.0f;
    Profiles[9].Data.StartColB = 1.0f;
    Profiles[9].Data.EndColA = 0.0f;
    Profiles[9].Data.EndColR = 1.0f;
    Profiles[9].Data.EndColG = 1.0f;
    Profiles[9].Data.EndColB = 1.0f;
    Profiles[9].Data.R0A = 0.0f;
    Profiles[9].Data.R0R = 0.0f;
    Profiles[9].Data.R0G = 0.0f;
    Profiles[9].Data.R0B = 0.0f;
    Profiles[9].Data.R1A = 0.0f;
    Profiles[9].Data.R1R = 0.0f;
    Profiles[9].Data.R1G = 0.0f;
    Profiles[9].Data.R1B = 0.0f;
    Profiles[9].Data.BlendMode = 1;
    Profiles[9].Data.SizeFinal = cfm_sav::Render_DynamicSpray_BodySnow_Render_DynamicSpray_BodySnow_SizeFinal;
    Profiles[9].Data.TextureId = 5;
    Profiles[9].Data.NumFlipTextures = 1;
    Profiles[9].Data.FlipTextureRate = cfm_sav::Render_DynamicSpray_BodySnow_Render_DynamicSpray_BodySnow_FlipTextureRate;
    Profiles[9].Unknown[0] = 0.8f;
    Profiles[9].Unknown[1] = 0.0f;
    Profiles[9].Unknown[2] = 0.0f;
    Profiles[9].Unknown[3] = 0.0f;
    Unknown7C = new ("BoneIndicies", 0, 0) int[30];
    resizeForView();
    setupEmitters();
    reset();
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", _$_15cDynamicSprayFX);
#ifdef SKIP_ASM
cDynamicSprayFX::~cDynamicSprayFX()
{
    delete[] Emitters;
    delete[] Profiles;
    delete[] Unknown7C;
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", reset__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::reset()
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
        resizeForView();
    }
    updateLOD();
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", setupEmitters__15cDynamicSprayFX);
#ifdef SKIP_ASM
// The float is read from the emitter at 0x58, which is tParticleEmitter::SeedX0 in the current layout;
// what it is for this class is not known. The emitter address is built as offset + base: retail's addu has the
// operands in that order, and only the integer form gives it (matching device).
void cDynamicSprayFX::setupEmitters()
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

INCLUDE_ASM("visualfx/dynamicsprayfx", findBones__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Looks up the 30 bones emitter 9 cycles through (updateHipEmitter) and marks them found (0x80).
void cDynamicSprayFX::findBones()
{
    Unknown7C[0] = AnimModel->getBoneSkelIndex(0, "shinleft");
    Unknown7C[1] = AnimModel->getBoneSkelIndex(0, "footleft");
    Unknown7C[2] = AnimModel->getBoneSkelIndex(0, "shinright");
    Unknown7C[3] = AnimModel->getBoneSkelIndex(0, "footright");
    Unknown7C[4] = AnimModel->getBoneSkelIndex(0, "thighleft");
    Unknown7C[5] = AnimModel->getBoneSkelIndex(0, "thighright");
    Unknown7C[6] = AnimModel->getBoneSkelIndex(0, "hips");
    Unknown7C[7] = AnimModel->getBoneSkelIndex(0, "lowerspine");
    Unknown7C[8] = AnimModel->getBoneSkelIndex(0, "middlespine");
    Unknown7C[9] = AnimModel->getBoneSkelIndex(0, "upperspine");
    Unknown7C[10] = AnimModel->getBoneSkelIndex(0, "neck");
    Unknown7C[11] = AnimModel->getBoneSkelIndex(0, "clavicleleft");
    Unknown7C[12] = AnimModel->getBoneSkelIndex(0, "handright");
    Unknown7C[13] = AnimModel->getBoneSkelIndex(0, "bicepleft");
    Unknown7C[14] = AnimModel->getBoneSkelIndex(0, "biceptwistleft");
    Unknown7C[15] = AnimModel->getBoneSkelIndex(0, "shinleft");
    Unknown7C[16] = AnimModel->getBoneSkelIndex(0, "footleft");
    Unknown7C[17] = AnimModel->getBoneSkelIndex(0, "shinright");
    Unknown7C[18] = AnimModel->getBoneSkelIndex(0, "footright");
    Unknown7C[19] = AnimModel->getBoneSkelIndex(0, "thighleft");
    Unknown7C[20] = AnimModel->getBoneSkelIndex(0, "thighright");
    Unknown7C[21] = AnimModel->getBoneSkelIndex(0, "hips");
    Unknown7C[22] = AnimModel->getBoneSkelIndex(0, "lowerspine");
    Unknown7C[23] = AnimModel->getBoneSkelIndex(0, "middlespine");
    Unknown7C[24] = AnimModel->getBoneSkelIndex(0, "forearmleft");
    Unknown7C[25] = AnimModel->getBoneSkelIndex(0, "handleft");
    Unknown7C[26] = AnimModel->getBoneSkelIndex(0, "clavicleright");
    Unknown7C[27] = AnimModel->getBoneSkelIndex(0, "bicepright");
    Unknown7C[28] = AnimModel->getBoneSkelIndex(0, "biceptwistright");
    Unknown7C[29] = AnimModel->getBoneSkelIndex(0, "forearmright");
    // An empty loop over the 30 indices: retail keeps it (its body was compiled out, likely an assert).
    for (int i = 0; i < 30; i++) {
    }
    Unknown80 = 1;
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", update__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Reads the rider's state for this frame (lean side, speed, direction, board axes, surface, landings) and runs the
// update of every enabled emitter.
void cDynamicSprayFX::update()
{
    if (Unknown60) {
        setupEmitters();
    }
    if (!Unknown80) {
        findBones();
    }
    Unknown12C = 0;
    if (PressMode) {
        int anim = RiderAnim->getCurrentAnimID(kSEQR_Body);
        if ((anim >= 23 && anim <= 28) || anim == 37 || anim == 38) {
            Unknown12C = IsRidingFakie ? -1.0f : 1.0f;
        } else {
            Unknown12C = IsRidingFakie ? 1.0f : -1.0f;
        }
    }
    UnknownB4 = -Lean.Value * (1.0f - EA::Math::fAbs(Brake.Value));
    if (IsRidingFakie) {
        UnknownB4 = -UnknownB4;
    }
    float speed = ~getVelocity();
    UnknownB8 = speed;
    UnknownBC = EA::Math::fAbs(speed);
    UnknownC0 = Velocity;
    if (speed > 0.0f) {
        UnknownC0 /= ~UnknownC0;
    }
    UnknownB0 = 1;
    UnknownD4 = getMotionState();
    if (UnknownD4 == 1 || UnknownD4 == 2 || UnknownD4 == 4 || getControlState() == 9) {
        UnknownB0 = 0;
    } else if (mPlayingNIS && !(DoForceBoardVisualFXForNIS() && IsOnGroundInNIS())) {
        UnknownB0 = 0;
    }
    // The board bone's axes and position. Each row goes through its own reference: retail recomputes the matrix
    // address per row, and the plain SkelMatrices[i].getXAxis() form swaps the addu operands.
    {
        const t4Matrix& board = AnimModel->SkelMatrices[BoardChildSkelIndex];
        Unknown50 = board.getXAxis();
    }
    float slowing = (Unknown74 - UnknownB8) * (1.0f / (1.0f / 60.0f));
    {
        const t4Matrix& board = AnimModel->SkelMatrices[BoardChildSkelIndex];
        Unknown30 = board.getYAxis();
    }
    {
        const t4Matrix& board = AnimModel->SkelMatrices[BoardChildSkelIndex];
        Unknown40 = board.getZAxis();
    }
    {
        const t4Matrix& board = AnimModel->SkelMatrices[BoardChildSkelIndex];
        UnknownA0 = board.getOffset();
    }
    UnknownD0 = SSXApp->getGame()->getSurfPropCache()->getSurfData(SurfaceType);
    bool landing = false;
    if (slowing > kph2cps(20.0f) && UnknownB8 > kph2cps(20.0f)) {
        landing = getControlState() != 9;
    }
    float strength = slowing * 0.5f;
    if (DoForceBoardVisualFXForNIS()) {
        landing = slowing >= kph2cps(1.0f);
        strength = slowing;
    }
    if (UnknownB0 && landing) {
        addLanding(UnknownA0 + GroundNormal * 10.0f, GroundNormal, SurfaceType, strength, 1);
    }
    Unknown74 = UnknownB8;
    if (Unknown128 != mRiderLOD) {
        updateLOD();
    }
    const tARGB& colour = cRenderStateMan::m_state[getAIIndex()].m_colour;
    Unknown90 = t4Vector(colour.R, colour.G, colour.B, colour.A);
    Unknown90 *= 2.0f;
    Unknown90.w = 1.0f;
    if (Emitters[1].m_enabled) {
        updateChunkySpray();
    }
    if (Emitters[3].m_enabled) {
        updateRockSpray();
    }
    if (Emitters[0].m_enabled) {
        updateSnowTrail();
    }
    if (Emitters[4].m_enabled) {
        updateBreathPuffs();
    }
    if (Emitters[5].m_enabled) {
        updateImpact();
    }
    if (Emitters[7].m_enabled) {
        updateCloudySpray();
    }
    if (Emitters[9].m_enabled) {
        updateHipEmitter();
    }
    if (Emitters[8].m_enabled) {
        updateSnowBuildup();
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", updateRockSpray__15cDynamicSprayFX);
#ifdef SKIP_ASM
// 99.49%: the clamps reuse fs0 for 1.0f where retail uses ft3. See docs/problematic_functions.md.
// Updates emitter 3: rock spray off the board's edge on surfaces that have it, more likely the harder the rider
// brakes or carves and the faster they go.
void cDynamicSprayFX::updateRockSpray()
{
    cDynamicColourEmitter* emitter = &Emitters[3];
    if (UnknownB0 && FXRand(1.0f) < UnknownD0->RockSprayChance) {
        t4Vector position = UnknownA0 + Unknown30 * 15.0f;
        jitterPosition(position);
        float facing = EA::Math::fAbs(DigDir * UnknownC0) * 1.5f;
        float across = facing < 1.0f ? facing : 1.0f;
        float brake = (EA::Math::fAbs(Brake.Value) - 0.2f) * 3.0f;
        float carve = (EA::Math::fAbs(UnknownB4) - -0.2f) * 0.8f + across;
        float braking = clampf(brake, 0.0f, 1.0f) * 0.3f;
        float chance = braking < clampf(carve, 0.0f, 1.0f) ? clampf(carve, 0.0f, 1.0f) : braking;
        chance *= clampf((cps2kph(UnknownB8) - 20.0f) * (1.0f / 60.0f), 0.0f, 1.0f);
        bool emit = FXRand(1.0f) < chance;
        t4Vector side = Unknown50 % GroundNormal;
        if (UnknownB4 < 0.0f) {
            side = -side;
        }
        t4Vector velocity = getVelocity() * Profiles[3].Unknown[0] + GroundNormal * Profiles[3].Unknown[1] +
                            GroundNormal * Profiles[3].Unknown[2] * UnknownBC + side * Profiles[3].Unknown[3] * UnknownBC;
        emitter->update(&position, &velocity, &Unknown90, emit, 1.0f / 60.0f);
        return;
    }
    emitter->update(&UnknownA0, 0, 0, false, 1.0f / 60.0f);
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", updateChunkySpray__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Updates emitters 2 and 1: chunky spray. Just after a landing (0xE0 strength, while 0x114 is clear) both
// burst from the landing position along its normal; otherwise, on surfaces with chunky spray, they throw chunks off
// the board edge, more likely the harder the rider carves or brakes and the faster they go. Carving chunks follow
// the board wake's velocity on surfaces that ask for it.
// 98.81%: the landing loop counts down where retail counts up, and 2.52 isn't hoisted (docs/problematic_functions.md).
void cDynamicSprayFX::updateChunkySpray()
{
    int ids[2] = { 2, 1 };
    float chances[2] = { UnknownD0->SmallChunkySprayChanceScale, UnknownD0->LargeChunkySprayChanceScale };
    if (UnknownE0 > kph2cps(2.0f) && !Unknown114) {
        for (int i = 0; i < 2; i++) {
            float maxScale = 1.0f; // the limit of both clamps below
            int id = ids[i];
            t4Vector position = UnknownF0;
            if (UnknownD4 == 2) {
                t4Vector jitter;
                jitter.z = 0.0f;
                jitter.w = 0.0f;
                jitter.x = FXRand(-55.0f, 55.0f);
                jitter.y = FXRand(-55.0f, 55.0f);
                position += jitter;
            }
            float ratio = UnknownB8 / 2.52f;
            float scale = ratio <= maxScale ? ratio : maxScale;
            scale *= scale;
            if (!UnknownD0->ImpactLarge) {
                scale *= 0.4f;
            }
            float strength = UnknownE0 / kph2cps(30.0f);
            float push = strength <= maxScale ? strength : maxScale;
            scale *= push;
            t4Vector velocity = Unknown100 * 1200.0f +
                                t4Vector(FXRand(-500.0f, 500.0f), FXRand(-500.0f, 500.0f), FXRand(500.0f), 1.0f);
            velocity *= scale;
            velocity += Velocity * 0.75f;
            Emitters[id].update(&position, &velocity, &Unknown90, true, 1.0f / 60.0f);
        }
        return;
    }
    bool chunky = UnknownD0->SmallChunkySprayChanceScale > 0.01f || UnknownD0->LargeChunkySprayChanceScale > 0.01f;
    if (UnknownB0 && chunky) {
        float facing = EA::Math::fAbs(DigDir * UnknownC0) * 1.5f;
        float across = facing < 1.0f ? facing : 1.0f;
        float carve = clampf((EA::Math::fAbs(UnknownB4) - -0.2f) * 0.8f + across, 0.0f, 1.0f);
        float brake = (EA::Math::fAbs(Brake.Value) - 0.2f) * 3.0f;
        float press = EA::Math::fAbs(BoardPressBal.Value) - 0.4f;
        brake = brake <= press ? press : brake;
        float amount;
        if (brake < carve) {
            amount = carve * clampf((UnknownB8 - kph2cps(20.0f)) / kph2cps(70.0f), 0.0f, 1.2f);
        } else {
            amount = brake * clampf((UnknownB8 - kph2cps(15.0f)) / kph2cps(30.0f), 0.0f, 1.2f);
        }
        t4Vector velocity = t4Vector::Zero;
        t4Vector side = Unknown50 % GroundNormal;
        if (UnknownB4 < 0.0f) {
            side = -side;
        }
        for (int i = 0; i < 2; i++) {
            t4Vector position = UnknownA0;
            bool emit = false;
            jitterPosition(position);
            int id = ids[i];
            if (FXRand(1.0f) < amount * chances[i]) {
                emit = true;
            }
            if (brake < carve) {
                // cBoardWakeFX::IsWakeActive and GetChunkySprayVelocity, expanded inline as retail does.
                if (UnknownD0->ChunksUseWakeVelocity && RiderHandler->mNumWakeLines > 0) {
                    cBoardWakeFX& wake = *RiderHandler;
                    t4Vector dir = wake.mWakeLines[wake.mCurrentWakeLine].mVel[wake.mWakeLineSegs - 1];
                    float len = ~dir;
                    float mult = FXRand(UnknownD0->MinChunkWakeVelocityMult, UnknownD0->MaxChunkWakeVelocityMult);
                    float spread = FXRand(-0.3f, 0.5f);
                    velocity = dir * mult + side * len * mult * spread;
                    velocity += Unknown50 * (FXRand(0.05f, -0.05f) * len) + GroundNormal * (~dir * 0.84f);
                } else {
                    velocity = getVelocity() * Profiles[ids[i]].Unknown[0] + GroundNormal * Profiles[ids[i]].Unknown[1] +
                               GroundNormal * Profiles[ids[i]].Unknown[2] * UnknownBC +
                               side * EA::Math::fAbs(UnknownB4) * Profiles[ids[i]].Unknown[3] * UnknownBC;
                }
            } else {
                float ratio = UnknownB8 / 1250.0f;
                t4Vector jitter(FXRand(-200.0f, 200.0f), FXRand(-200.0f, 200.0f), FXRand(1.0f) * 200.0f, 1.0f);
                float scale = ratio <= 1.0f ? ratio : 1.0f;
                velocity = getVelocity() * 0.8f + GroundNormal * 1100.0f * scale + jitter * scale;
            }
            Emitters[id].update(&position, &velocity, &Unknown90, emit, 1.0f / 60.0f);
        }
    } else {
        for (int i = 0; i < 2; i++) {
            Emitters[ids[i]].update(&UnknownA0, &t4Vector::Zero, 0, false, 1.0f / 60.0f);
        }
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", updateSnowTrail__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::updateSnowTrail()
{
    cDynamicColourEmitter* emitter = Emitters;
    int attached = Unknown88C->UnknownA0;
    if (UnknownB0 && UnknownBC > kph2cps(8.0f) && UnknownD0->ParticleSnowTrailActive && !attached) {
        t4Vector position = UnknownA0 + Unknown30 * 15.0f;
        jitterPosition(position);
        t4Vector velocity = getVelocity() * Profiles[0].Unknown[0] + GroundNormal * Profiles[0].Unknown[1] +
                            GroundNormal * Profiles[0].Unknown[2] * UnknownBC;
        emitter->update(&position, &velocity, &Unknown90, true, 1.0f / 60.0f);
    } else {
        emitter->update(&UnknownA0, 0, 0, false, 1.0f / 60.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", resetBlink__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::resetBlink()
{
    Unknown18 = 1;
    Unknown20 = 0;
    Unknown24 = FXRand(0.4f, 0.5f);
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", updateBreathPuffs__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Updates emitter 4: puffs from in front of the rider's head that blink on and off, brighter in animation category
// 30 and fainter the higher the temperature at the rider.
void cDynamicSprayFX::updateBreathPuffs()
{
    cDynamicColourEmitter* emitter = &Emitters[4];
    t4Matrix head = AnimModel->SkelMatrices[HeadSkelIndex];
    t4Vector position = head * t4Vector(-3.0f, 0.0f, 4.0f, 1.0f);
    if (UnknownBC > kph2cps(40.0f)) {
        Unknown14 = 0;
        emitter->update(&position, 0, 0, false, 1.0f / 60.0f);
        return;
    }
    float target = 0.0f;
    if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == 30) {
        target = 1.0f;
    }
    if (Unknown1C <= target) {
        Unknown1C = target;
    } else {
        Unknown1C -= 0.1f * (1.0f / 60.0f);
    }
    Unknown20 += 1.0f / 60.0f;
    if (Unknown20 >= Unknown24) {
        Unknown20 = 0;
        Unknown18 ^= 1;
        if (Unknown18) {
            Unknown24 = 0.4f;
        } else {
            Unknown24 = (1.0f - Unknown1C) * 0.6f + 0.4f;
        }
    }
    float temperature = cRenderStateMan::Temperature(static_cast<eRenderStateQueryId>(getAIIndex()));
    float strength = (Unknown1C + 0.5f) * (1.0f - (temperature + 5.0f) * 0.04f);
    float alpha = clampf(strength, 0.0f, 2.0f);
    t4Vector colour(1.0f, 1.0f, 1.0f, alpha);
    if (Unknown18 && alpha > 0.02f) {
        Unknown14 += FXRand(18.0f, 24.0f) * (1.0f / 60.0f);
        if (Unknown14 > 1.0f) {
            Unknown14 -= 1.0f;
            head.setOffset(t4Vector::Origin);
            t4Vector velocity = getVelocity() * Profiles[4].Unknown[0] + GroundNormal * Profiles[4].Unknown[1] +
                                GroundNormal * Profiles[4].Unknown[2] * UnknownBC;
            velocity += head * t4Vector(0.0f, 0.0f, 150.0f, 1.0f);
            emitter->update(&position, &velocity, &colour, true, 1.0f / 60.0f);
        } else {
            emitter->update(&position, 0, 0, false, 1.0f / 60.0f);
        }
    } else {
        Unknown14 = 0;
        emitter->update(&position, 0, 0, false, 1.0f / 60.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", updateImpact__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Updates emitters 5 and 6: the impact burst after a landing (0xF0 position, 0x100 normal, 0xE0 strength) on a
// surface with impacts. Emitter 5 takes the big ones on surfaces with large impacts and reports them to the
// splash managers; emitter 6 the rest.
void cDynamicSprayFX::updateImpact()
{
    const tSurfData* surf = UnknownD0;
    if (UnknownE0 > kph2cps(1.0f) && surf->ImpactActive) {
        int active = 6;
        int other = 5;
        if (surf->ImpactLarge && UnknownE0 > kph2cps(10.0f)) {
            active = 5;
            other = 6;
        }
        if (active == 5 && !mPlayingNIS) {
            cSplashManager::ReportImpact(UnknownF0, UnknownE0);
        }
        t4Vector position = UnknownF0;
        float rate = 1.0f;
        if (active == 6) {
            position += Unknown100 * 20.0f;
            rate = 0.5f;
        } else {
            position += Unknown100 * 45.0f;
        }
        float strength = clampf(UnknownE0 / kph2cps(120.0f), 0.0f, 1.0f);
        float level = Unknown04;
        if (level < 1.0f || active == 5) {
            if (UnknownD4 == 2) {
                if (level < 2.0f) {
                    float next = level + (strength + strength) * rate;
                    Unknown04 = minf(next, 2.0f);
                }
            } else if (!Unknown114) {
                if (level < 1.5f) {
                    Unknown04 = (level + strength * (rate * 1.5f)) <? 2.0f;
                }
            } else if (level < 1.0f) {
                Unknown04 = (level + strength * rate) <? 2.0f;
            }
        }
        float spread = 25.0f;
        if (surf->ImpactLarge && Unknown124) {
            spread = 60.0f;
        }
        {
            t4Vector jitter;
            jitter.z = 0.0f;
            jitter.w = 0.0f;
            jitter.x = FXRand(-spread, spread);
            jitter.y = FXRand(-spread, spread);
            position += jitter;
        }
        t4Vector slide = getVelocity() - GroundNormal * ((getVelocity() * GroundNormal) * 0.75f);
        float drag = 0.3f;
        if (!Unknown114) {
            drag = 0.4f;
        }
        t4Vector velocity = slide * drag;
        float alpha = 0.5f;
        if (!Unknown114) {
            alpha = 1.0f;
        }
        if (Unknown120 < alpha) {
            Unknown120 = alpha;
        } else {
            Unknown120 = Unknown120 * 0.8f + alpha * (1.0f - 0.8f);
        }
        t4Vector colour = Unknown90;
        colour.w = Unknown120;
        Emitters[active].update(&position, &velocity, &colour, true, 1.0f / 60.0f);
        Emitters[other].update(&UnknownF0, 0, 0, false, 1.0f / 60.0f);
        if (UnknownE0 < kph2cps(3.0f)) {
            UnknownE0 = 0;
        } else {
            float decay = surf->ImpactMultiplier;
            if (!Unknown124) {
                decay *= 0.4f;
            }
            UnknownE0 = UnknownE0 * decay;
        }
    } else {
        Emitters[6].update(&UnknownA0, 0, 0, false, 1.0f / 60.0f);
        Emitters[5].update(&UnknownA0, 0, 0, false, 1.0f / 60.0f);
        UnknownE0 = 0;
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", updateCloudySpray__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Updates emitter 7: cloudy spray off the board on surfaces that have it, more likely the more the rider leans,
// digs across 0xC0 and the faster they go.
void cDynamicSprayFX::updateCloudySpray()
{
    float facing = EA::Math::fAbs(DigDir * UnknownC0);
    facing = facing + facing;
    cDynamicColourEmitter* emitter = &Emitters[7];
    float across = EA::Math::fAbs(minf(facing, 1.0f));
    float speed = (UnknownB8 - kph2cps(15.0f)) / kph2cps(45.0f);
    float lean = EA::Math::fAbs(Lean.Value) + across - 0.1f;
    float ramp = 1.0f;
    if (speed < 1.0f) {
        ramp = speed;
    }
    ramp *= ramp;
    float chance = lean * ramp;
    float roll = FXRand(0.4f);
    if (UnknownB0 && roll <= chance && UnknownD0->CloudySprayActive && EA::Math::fAbs(Unknown12C) < 0.2f) {
        t4Vector position = UnknownA0;
        float lift = FXRand(0.5f, 1.5f);
        position += GroundNormal * (lift * UnknownD0->CloudySprayMaxHeight) - Velocity * 3.0f * (1.0f / 60.0f) * lift;
        t4Vector side = Unknown50 % GroundNormal;
        if (UnknownB4 < 0.0f) {
            side = -side;
        }
        t4Vector forward = IsRidingFakie ? -Unknown50 : Unknown50;
        t4Vector board = -forward * UnknownB8;
        t4Vector rider = -Velocity;
        t4Vector push = (board - rider) * 0.3f;
        // The sideways part is scaled by 0 in retail.
        t4Vector velocity = getVelocity() * Profiles[7].Unknown[0] + side * UnknownB8 * 0.0f +
                            GroundNormal * Profiles[7].Unknown[1] + GroundNormal * Profiles[7].Unknown[2] * UnknownBC +
                            push;
        emitter->update(&position, &velocity, &Unknown90, true, 1.0f / 60.0f);
    } else {
        emitter->update(&UnknownA0, 0, 0, false, 1.0f / 60.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", updateSnowBuildup__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::updateSnowBuildup()
{
    bool growing = false;
    cDynamicColourEmitter* emitter = &Emitters[8];
    if (!UnknownB0 || UnknownD0->SnowBuildupAmount < 0.01f) {
        Unknown10 = (Unknown10 - 1.0f / 60.0f) >? 0.0f;
    } else {
        growing = true;
        Unknown10 = (Unknown10 + 0.6f / 60.0f) <? UnknownD0->SnowBuildupAmount;
    }
    if (!UnknownB0 && getVelocity().z < -kph2cps(120.0f)) {
        Unknown10 = 0;
    } else if (UnknownBC < kph2cps(10.0f)) {
        Unknown10 = 0;
    }
    t4Vector position = UnknownA0;
    if (!growing && Unknown10 > 0.0f) {
        float strength = Unknown10 * 1.25f;
        float alpha = clampf(strength, 0.0f, 1.0f);
        if (getVelocity().z < 0.0f) {
            float fade = (getVelocity().z + kph2cps(120.0f)) / kph2cps(120.0f);
            alpha *= clampf(fade, 0.0f, 1.0f);
        }
        t4Vector colour = Unknown90;
        colour.w = alpha;
        t4Vector velocity = getVelocity() * Profiles[8].Unknown[0] + Unknown30 * Profiles[8].Unknown[1] +
                            Unknown30 * Profiles[8].Unknown[2] * UnknownBC;
        jitterPosition(position);
        emitter->update(&position, &velocity, &colour, true, 1.0f / 60.0f);
    } else {
        emitter->update(&UnknownA0, 0, 0, false, 1.0f / 60.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", updateHipEmitter__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::updateHipEmitter()
{
    cDynamicColourEmitter* emitter = &Emitters[9];
    if (Unknown04 > 0.0f && UnknownB8 > kph2cps(3.0f)) {
        float strength = Unknown04 * 1.5f;
        float alpha = clampf(strength, 0.0f, 1.0f);
        t4Vector colour = Unknown90;
        colour.w = alpha;
        t4Matrix& bone = AnimModel->SkelMatrices[Unknown7C[Unknown78]];
        t4Vector position = bone.getOffset();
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
        t4Matrix& hip = AnimModel->SkelMatrices[HipSkelIndex];
        t4Vector position = hip.getOffset();
        emitter->update(&position, 0, 0, false, 1.0f / 60.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", addLanding__15cDynamicSprayFXRC8t4VectorT1ifi);
#ifdef SKIP_ASM
void cDynamicSprayFX::addLanding(const t4Vector& pos, const t4Vector& normal, int surface, float speed, int unknown)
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

INCLUDE_ASM("visualfx/dynamicsprayfx", render__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::render()
{
    if (mIsRiderOnScreen) {
        for (int i = 0; i < 10; i++) {
            cDynamicColourEmitter* emitter = &Emitters[i];
            if (emitter->m_enabled && emitter->getEnabledCount() > 0) {
                emitter->render(GM_DRAWLAYER_TRACK_MODELS);
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/dynamicsprayfx", updateLOD__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Picks which of the ten emitters run for the rider's level of detail (cRider::mRiderLOD, copied to 0x128).
void cDynamicSprayFX::updateLOD()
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

INCLUDE_ASM("visualfx/dynamicsprayfx", resizeForView__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Resizes the particle profiles of emitters 5 and 6 for the rider's view (set at 0x124), then restarts them.
void cDynamicSprayFX::resizeForView()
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

