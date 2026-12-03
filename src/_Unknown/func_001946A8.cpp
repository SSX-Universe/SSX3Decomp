#include "common.h"
#include "fe/festatetransition.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_001946A8", handleEvent__18cFEStateTransitioniPv);
#ifdef SKIP_ASM
// Event 0 shows and plays the snow transition (with its sound), event 1 the white one.
int cFEStateTransition::handleEvent(int event, void* data)
{
    if (event == 0) {
        if (mpSnow) {
            mpSnow->mRootGroup.mAttr.mVisible = 1;
            mpSnow->playFrame(0, cUIThread::kTHREAD_PRIMARY);
            cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_SnowSwoosh);
        }
    } else if (event == 1) {
        if (mpWhite) {
            mpWhite->mRootGroup.mAttr.mVisible = 1;
            mpWhite->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        }
    }
    return 0;
}
#endif
