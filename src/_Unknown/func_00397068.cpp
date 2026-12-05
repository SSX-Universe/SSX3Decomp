#include "common.h"
#include "render/screentint.h"

INCLUDE_ASM("_Unknown/func_00397068", Fill__11cScreenTintf);
#ifdef SKIP_ASM
// Sets the fill colour to a grey level.
void cScreenTint::Fill(float value)
{
    m_FillB = value;
    m_FillG = value;
    m_FillR = value;
}
#endif
