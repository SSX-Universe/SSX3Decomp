#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "avalanche.h"
#endif
#include "visualfx/avalanche.h"

// Out-of-line copies of the inlines in visualfx/avalanche.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cAvalanche", Enable__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", Recalc__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", Brightness__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", UseLightMapColour__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", UseEndColour__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", SquareLerp__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", Save__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", Load__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", MinImpactVelocity__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", RenderEmitters__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", RenderLines__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", Trigger__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", Update__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", UpdateTimeStep__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", RotationalVelocityScale__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", RandomBounceChance__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", RandomBounceVelocityScaleXY__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", RandomBounceVelocityScaleZ__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", RandomBounceVelocityScale__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", AvalancheId__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", Gravity__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", VelocityDamping__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", NormalVelocityScale__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", ForwardVelocityScale__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", NormalToForwardScale__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", MaxVelocity__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", Damping__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", NumParticles__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", DefaultSize__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", PatchColourScale__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", PatchColourScale2__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", Seed__10cAvalanche);

INCLUDE_ASM("_Unknown/cAvalanche", unresolve__10cAvalanche);
#ifdef SKIP_ASM
void cAvalanche::unresolve()
{
    reset();
}
#endif
