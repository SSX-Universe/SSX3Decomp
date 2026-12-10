#include "common.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "visualfx/worldlightman.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/func_002F5148", getInstanceLights__FP15tInstanceRecord);
#ifdef SKIP_ASM
// Looks up an instance's irradiance in the world light manager (bit 12 of its flags asks for a refresh).
cIrradiance* getInstanceLights(tInstanceRecord* instance)
{
    return SSXApp->Game->WorldLightMan->getRealTimeLights(instance, (instance->m_iFlags >> 12) & 1);
}
#endif
