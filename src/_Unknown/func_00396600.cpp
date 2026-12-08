#include "common.h"
#include "render/particle.h"

INCLUDE_ASM("_Unknown/func_00396600", enabled__C15cDynamicEmitter);
#ifdef SKIP_ASM
bool cDynamicEmitter::enabled() const
{
    return m_enabled;
}
#endif
