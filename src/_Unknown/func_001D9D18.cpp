#include "common.h"
#include "fe/fepopup.h"

INCLUDE_ASM("_Unknown/func_001D9D18", setDefaultButton__15cFEPopupConfirmUi);
#ifdef SKIP_ASM
void cFEPopupConfirm::setDefaultButton(unsigned int button)
{
    info.setDefaultOption(button);
    if (mpScreen != 0) {
        redrawPopup();
    }
}
#endif
