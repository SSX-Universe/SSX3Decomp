#include "common.h"
#include "eamath.h"
#include "path/pathsys.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"
#include "bx/memman.h"
#include "visualfx/attachedemitterfx.h"
#include "visualfx/dynamicsprayfx.h"
#include "visualfx/renderstateman.h"
#include "visualfx/splashfx.h"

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
    Profiles = new ("DynamicSprayData", 0, 0) tUnknownSprayProfile[10];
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
    Profiles[8].Data.Duration = -1.0f;
    Profiles[8].Data.Damp = 1.75001f;
    Profiles[8].Data.Size = 40.0f;
    Profiles[8].Data.Life = 0.8f;
    Profiles[8].Data.SizeR = 10.0f;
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
    Profiles[9].Data.SizeFinal = 51.22f;
    Profiles[9].Data.TextureId = 5;
    Profiles[9].Data.NumFlipTextures = 1;
    Profiles[9].Data.FlipTextureRate = 20.0f;
    Profiles[9].Unknown[0] = 0.8f;
    Profiles[9].Unknown[1] = 0.0f;
    Profiles[9].Unknown[2] = 0.0f;
    Profiles[9].Unknown[3] = 0.0f;
    Unknown7C = new ("BoneIndicies", 0, 0) int[30];
    func_002E26B8();
    func_002DF448();
    func_002DF3B0();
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
    if (UnknownB0 && UnknownBC > kph2cps(8.0f) && UnknownD0->ParticleSnowTrailActive && !attached) {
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

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E1120__15cDynamicSprayFX);
#ifdef SKIP_ASM
// Updates emitter 4: puffs from in front of the rider's head that blink on and off, brighter in animation category
// 30 and fainter the higher the temperature at the rider.
void cDynamicSprayFX::func_002E1120()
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
    if (RiderAnim->getCurrentAnimCategory(static_cast<tAIAnimSequencerID>(2)) == 30) {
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

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E1598);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E1A80);

INCLUDE_ASM("visualfx/dynamicsprayfx", func_002E1F70__15cDynamicSprayFX);
#ifdef SKIP_ASM
void cDynamicSprayFX::func_002E1F70()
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

