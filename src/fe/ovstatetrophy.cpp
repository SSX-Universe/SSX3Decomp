#include "common.h"
#include "bx/hashname.h"
#include "fe/ovstatetrophy.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("fe/ovstatetrophy", onCreateScreen__14cOVStateTrophy);
#ifdef SKIP_ASM
void cOVStateTrophy::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("34trophy"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_RODATA("fe/ovstatetrophy", D_00471CD8);

