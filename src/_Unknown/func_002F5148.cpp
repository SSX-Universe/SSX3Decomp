#include "common.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "visualfx/worldlightman.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/func_002F5148", func_002F5148__FP15tInstanceRecord);
#ifdef SKIP_ASM
// Looks up an instance's irradiance in the world light manager (bit 12 of its flags asks for a refresh).
cIrradiance* func_002F5148(tInstanceRecord* instance)
{
    return SSXApp->Game->WorldLightMan->func_002F5400(instance, (instance->m_iFlags >> 12) & 1);
}
#endif
