#include "common.h"
#include <stdio.h>
#include "be/beintecon.h"
#include "be/be.h"
#include "fe/festatecharequip.h"
#include "ui/uitext.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "fe/festatebuyattrib.h"

INCLUDE_ASM("_Unknown/cFEStateBuyAttrib_updateCostPerLevel", updateCostPerLevel__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// The price of each attribute next level; nothing past level ten.
void cFEStateBuyAttrib::updateCostPerLevel()
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    for (int i = 0; i < 7; i++) {
        char name[32];
        sprintf(name, "cost%d", i);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (text) {
            text->setAsciiString(getDollarString(econ->func_00150E50(mExperienceLevel[i] - 1)));
            if (mExperienceLevel[i] > 10) {
                text->setVisible(false);
            }
        }
    }
}
#endif
