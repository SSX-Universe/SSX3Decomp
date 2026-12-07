#include "common.h"
#include "vector.h"
#include "render/tube.h"

INCLUDE_ASM("_Unknown/func_003968D0", setPosition__11cSimpleTubeiR8t4Vector);
#ifdef SKIP_ASM
void cSimpleTube::setPosition(int index, t4Vector& position)
{
    m_positions[index] = position;
}
#endif
