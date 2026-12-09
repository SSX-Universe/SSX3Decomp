#include "common.h"
#include "world/worldinterface.h"
#include "visualfx/lensfx.h"

INCLUDE_ASM("world/worldinterface", flushWorldLightCache__15cWorldInterface);

INCLUDE_ASM("world/worldinterface", getHaloRadius__15cWorldInterfacei);
#ifdef SKIP_ASM
float cWorldInterface::getHaloRadius(int type)
{
    return cLensFxMan::getHaloRadius(type);
}
#endif

