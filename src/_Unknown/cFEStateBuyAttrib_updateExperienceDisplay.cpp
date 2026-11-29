#include "common.h"
#include "bx/hashname.h"
#include "fe/festatebuyattrib.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "vector.h"
#include <stdio.h>

INCLUDE_ASM("_Unknown/cFEStateBuyAttrib_updateExperienceDisplay", updateExperienceDisplay__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Draws each attribute's experience bar and the bar with the bought experience added.
void cFEStateBuyAttrib::updateExperienceDisplay()
{
    for (int i = 0; i < 7; i++) {
        char name[32];
        sprintf(name, "Vector%d", i);
        cUIThing* bar = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (bar) {
            t3Vector size;
            size.y = 12.0f;
            size.z = 0.0f;
            size.x = mExperience[i] * (370.0f / 110.0f);
            bar->setSize(size);
            bar->setVisible(true);
        }
        sprintf(name, "under%d", i);
        cUIThing* potential = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (potential) {
            t3Vector size;
            size.y = 12.0f;
            size.z = 0.0f;
            size.x = (mPotentialExperience[i] + mExperience[i]) * (370.0f / 110.0f);
            potential->setSize(size);
            potential->setVisible(true);
        }
    }
}
#endif
