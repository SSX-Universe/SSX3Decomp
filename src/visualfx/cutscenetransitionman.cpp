#include "common.h"
#include "visualfx/cutscenetransitionman.h"

INCLUDE_ASM("visualfx/cutscenetransitionman", __22cCutSceneTransitionMani);

INCLUDE_ASM("visualfx/cutscenetransitionman", StartCutScene__22cCutSceneTransitionManf);

INCLUDE_ASM("visualfx/cutscenetransitionman", EndCutScene__22cCutSceneTransitionManf);

INCLUDE_ASM("visualfx/cutscenetransitionman", ForceToRegularMode__22cCutSceneTransitionMan);

INCLUDE_ASM("visualfx/cutscenetransitionman", ForceToCutSceneMode__22cCutSceneTransitionMan);

INCLUDE_ASM("visualfx/cutscenetransitionman", Pause__22cCutSceneTransitionManb);
#ifdef SKIP_ASM
// Pausing is counted; a transition in progress can't be paused.
void cCutSceneTransitionMan::Pause(bool pause)
{
    if (mCurrentState == kTransitionToRegularMode || mCurrentState == kTransitionToCutSceneMode)
    {
        mNumPause = 0;
    }
    else if (pause)
    {
        mNumPause++;
    }
    else if (mNumPause > 0)
    {
        mNumPause--;
    }
}
#endif

INCLUDE_ASM("visualfx/cutscenetransitionman", update__22cCutSceneTransitionMan);

INCLUDE_ASM("visualfx/cutscenetransitionman", FindTVParameters__22cCutSceneTransitionMan);

