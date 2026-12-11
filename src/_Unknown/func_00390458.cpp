#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/screentint.h"

INCLUDE_ASM("_Unknown/func_00390458", SaveScreenTint__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SaveScreenTint(int index)
{
    tUnknownScreenTintState* state = &Unknown6CA4[index];
    state->ColourR = cScreenTint::ColourR();
    state->ColourG = cScreenTint::ColourG();
    state->ColourB = cScreenTint::ColourB();
    state->FillR = cScreenTint::FillR();
    state->FillG = cScreenTint::FillG();
    state->FillB = cScreenTint::FillB();
}
#endif
