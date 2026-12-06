#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/screentint.h"

INCLUDE_ASM("_Unknown/func_00390458", func_00390458__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// Not matching (about 37%): same reads and writes, but retail loads each static right before its store.
// See docs/problematic_functions.md.
void cPS2GraphicsMan::func_00390458(int index)
{
    tUnknownScreenTintState* state = &Unknown6CA4[index];
    state->ColourR = cScreenTint::m_ColourR;
    state->ColourG = cScreenTint::m_ColourG;
    state->ColourB = cScreenTint::m_ColourB;
    state->FillR = cScreenTint::m_FillR;
    state->FillG = cScreenTint::m_FillG;
    state->FillB = cScreenTint::m_FillB;
}
#endif
