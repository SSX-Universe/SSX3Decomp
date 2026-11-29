#include "common.h"
#include <stdio.h>
#include "ui/uitext.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "fe/festatebuyattrib.h"

INCLUDE_ASM("_Unknown/cFEStateBuyAttrib_updateLevels", updateLevels__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Each attribute is shown as a level and tenths: five experience points make a level.
void cFEStateBuyAttrib::updateLevels()
{
    for (int i = 0; i < 7; i++) {
        int level = mExperience[i] / 5;
        if (level > mExperienceLevel[i]) {
            mExperienceLevel[i] = level;
        }
        int points = mExperience[i] - level * 5;
        char name[32];
        sprintf(name, "lvl%d", i);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (text) {
            char value[16];
            sprintf(value, "%d.%d", level, points * 2);
            text->setAsciiString(value);
        }
    }
}
#endif
