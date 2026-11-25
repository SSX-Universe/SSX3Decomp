#ifndef VISUALFX_CUTSCENETRANSITIONMAN_H
#define VISUALFX_CUTSCENETRANSITIONMAN_H

#include "common.h"
#include "object/objnode.h"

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

    cCutSceneTransitionMan(const int id);
    void FindTVParameters();
    void Pause(bool pause);
    void EndCutScene(float time);
    void ForceToRegularMode();
    void ForceToCutSceneMode();

    /* 0x10 */ eCurrentState mCurrentState;
    /* 0x14 */ float mfCurrentTime;
    /* 0x18 */ float mfLengthOfTime;
    /* 0x1C */ int mNumPause;
};

#endif /* VISUALFX_CUTSCENETRANSITIONMAN_H */
