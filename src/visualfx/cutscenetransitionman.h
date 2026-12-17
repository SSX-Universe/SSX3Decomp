#ifndef VISUALFX_CUTSCENETRANSITIONMAN_H
#define VISUALFX_CUTSCENETRANSITIONMAN_H
#pragma interface

#include "common.h"
#include "object/objnode.h"
#include "render/graphicsman.h"

// Switches the screen between the in-game and the cut-scene TV format. The PS2 members are 4 bytes
// further on than the PSP build's. Only the members used by decompiled code
// are declared.
class cCutSceneTransitionMan : public cObjNode {
public:
    enum eCurrentState {
        kRegularMode = 0,
        kCutSceneMode = 1,
        kTransitionToRegularMode = 2,
        kTransitionToCutSceneMode = 3,
    };

    cCutSceneTransitionMan(const int bucket);
    void FindTVParameters();
    void Pause(bool doPause);
    void StartCutScene(float time);
    void EndCutScene(float time);
    void update();
    void ForceToRegularMode();
    void ForceToCutSceneMode();

    eCurrentState GetCurrentState() { return mCurrentState; } // PSP name

    /* 0x10 */ eCurrentState mCurrentState;
    /* 0x14 */ float mfCurrentTime;
    /* 0x18 */ float mfLengthOfTime;
    /* 0x1C */ int mNumPause;
    /* 0x20 */ tTVDisplayFormat mRegularTVFormat;
    /* 0x34 */ tTVDisplayFormat mCutSceneTVFormat;
};

#endif /* VISUALFX_CUTSCENETRANSITIONMAN_H */
