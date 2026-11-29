#include "common.h"
#include "visualfx/cutscenetransitionman.h"
#include "render/graphicsman.h"
#include "bx/appman.h"

INCLUDE_ASM("visualfx/cutscenetransitionman", __22cCutSceneTransitionMani);
#ifdef SKIP_ASM
cCutSceneTransitionMan::cCutSceneTransitionMan(const int id) : cObjNode(id)
{
    mCurrentState = kRegularMode;
    mNumPause = 0;
    FindTVParameters();
}
#endif

INCLUDE_ASM("visualfx/cutscenetransitionman", StartCutScene__22cCutSceneTransitionManf);
#ifdef SKIP_ASM
// The reverse of EndCutScene: transitions to the cut-scene TV format over the given time.
void cCutSceneTransitionMan::StartCutScene(float time)
{
    switch (mCurrentState)
    {
    case kRegularMode:
        FindTVParameters();
        mfCurrentTime = 0.0f;
        mfLengthOfTime = time;
        break;
    case kCutSceneMode:
        return;
    case kTransitionToRegularMode:
        mfCurrentTime = (1.0f - mfCurrentTime / mfLengthOfTime) * time;
        mfLengthOfTime = time;
        break;
    case kTransitionToCutSceneMode:
        mfCurrentTime = mfCurrentTime / mfLengthOfTime * time;
        mfLengthOfTime = time;
        break;
    }
    mCurrentState = kTransitionToCutSceneMode;
}
#endif

INCLUDE_ASM("visualfx/cutscenetransitionman", EndCutScene__22cCutSceneTransitionManf);
#ifdef SKIP_ASM
// Starts the transition back to the regular TV format over the given time, continuing from wherever a
// transition already in progress has got to.
void cCutSceneTransitionMan::EndCutScene(float time)
{
    switch (mCurrentState)
    {
    case kRegularMode:
        return;
    case kCutSceneMode:
        mfLengthOfTime = time;
        mfCurrentTime = 0.0f;
        break;
    case kTransitionToRegularMode:
        mfCurrentTime = mfCurrentTime / mfLengthOfTime * time;
        mfLengthOfTime = time;
        break;
    case kTransitionToCutSceneMode:
        mfCurrentTime = (1.0f - mfCurrentTime / mfLengthOfTime) * time;
        mfLengthOfTime = time;
        break;
    }
    mCurrentState = kTransitionToRegularMode;
}
#endif

INCLUDE_ASM("visualfx/cutscenetransitionman", ForceToRegularMode__22cCutSceneTransitionMan);
#ifdef SKIP_ASM
void cCutSceneTransitionMan::ForceToRegularMode()
{
    if (mCurrentState != kRegularMode) {
        mCurrentState = kRegularMode;
        cGraphicsMan::TheGraphicsMan->SetTVDisplayFormat(mRegularTVFormat);
    }
}
#endif

INCLUDE_ASM("visualfx/cutscenetransitionman", ForceToCutSceneMode__22cCutSceneTransitionMan);
#ifdef SKIP_ASM
void cCutSceneTransitionMan::ForceToCutSceneMode()
{
    if (mCurrentState == kRegularMode) {
        FindTVParameters();
    }
    mCurrentState = kCutSceneMode;
    cGraphicsMan::TheGraphicsMan->SetTVDisplayFormat(mCutSceneTVFormat);
}
#endif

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
#ifdef SKIP_ASM
// Advances a transition and gives the renderer the TV format part way between the regular and cut-scene ones.
void cCutSceneTransitionMan::update()
{
    if (mNumPause != 0) {
        return;
    }
    if (mCurrentState == kTransitionToRegularMode || mCurrentState == kTransitionToCutSceneMode) {
        mfCurrentTime += 1.0f / static_cast<float>(cAppMan::getAppMan()->getTimerHz());
        if (mfCurrentTime > mfLengthOfTime) {
            if (mCurrentState == kTransitionToRegularMode) {
                ForceToRegularMode();
            } else {
                ForceToCutSceneMode();
            }
            return;
        }
        float t = mfCurrentTime / mfLengthOfTime;
        if (mCurrentState == kTransitionToRegularMode) {
            t = 1.0f - t;
        }
        tTVDisplayFormat format;
        format.mDisplayFormat = mRegularTVFormat.mDisplayFormat;
        format.mfXAspectAdjust = mRegularTVFormat.mfXAspectAdjust
            + (mCutSceneTVFormat.mfXAspectAdjust - mRegularTVFormat.mfXAspectAdjust) * t;
        format.mfYAspectAdjust = mRegularTVFormat.mfYAspectAdjust
            + (mCutSceneTVFormat.mfYAspectAdjust - mRegularTVFormat.mfYAspectAdjust) * t;
        format.mfTVYOffset = mRegularTVFormat.mfTVYOffset
            + (mCutSceneTVFormat.mfTVYOffset - mRegularTVFormat.mfTVYOffset) * t;
        format.mfTVYScale = mRegularTVFormat.mfTVYScale
            + (mCutSceneTVFormat.mfTVYScale - mRegularTVFormat.mfTVYScale) * t;
        D_004A5B80->SetTVDisplayFormat(format);
    }
}
#endif

INCLUDE_ASM("visualfx/cutscenetransitionman", FindTVParameters__22cCutSceneTransitionMan);
#ifdef SKIP_ASM
// Takes the current TV format as the regular one, and makes the cut-scene one to match.
void cCutSceneTransitionMan::FindTVParameters()
{
    mRegularTVFormat = D_004A5B80->GetTVDisplayFormat();
    float xAspectAdjust = 0.75f;
    float yAspectAdjust = 0.63f;
    if (mRegularTVFormat.mDisplayFormat == GM_ANIMORPHIC) {
        mCutSceneTVFormat.mDisplayFormat = GM_ANIMORPHIC;
        mCutSceneTVFormat.mfTVYOffset = 0.0f;
        mCutSceneTVFormat.mfTVYScale = 1.0f;
        mCutSceneTVFormat.mfXAspectAdjust = xAspectAdjust;
        mCutSceneTVFormat.mfYAspectAdjust = yAspectAdjust;
    } else {
        mCutSceneTVFormat.mDisplayFormat = GM_WIDESCREEN;
        mCutSceneTVFormat.mfTVYOffset = 0.125f;
        mCutSceneTVFormat.mfTVYScale = 0.75f;
        mCutSceneTVFormat.mfXAspectAdjust = xAspectAdjust;
        mCutSceneTVFormat.mfYAspectAdjust = yAspectAdjust;
    }
}
#endif

