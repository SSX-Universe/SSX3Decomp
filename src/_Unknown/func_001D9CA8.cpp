#include "common.h"
#include "fe/fepopup.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/func_001D9CA8", setMessage__15cFEPopupConfirmPUs);
#ifdef SKIP_ASM
// Copies a non-empty message and shows it, redrawing the popup if it is already on screen.
void cFEPopupConfirm::setMessage(unsigned short* message)
{
    if (message != 0 && strlen(message) != 0) {
        strcpy(mDisplayText, message);
        info.setPopupMessage(mDisplayText);
        if (mpScreen != 0) {
            redrawPopup();
        }
    }
}
#endif
