#ifndef SCRIPTER_SCRIPTOBJTRANSITION_H
#define SCRIPTER_SCRIPTOBJTRANSITION_H
#pragma interface

#include "common.h"
#include "scripter/scriptobj.h"

class cScriptObjCameraManager;

// How a scripted camera transition looks (names from the PSP build).
enum eScriptTransition {
    keScriptTransition_CameraBlend,
    keScriptTransition_Fade,
    keScriptTransition_WipeLeft,
    keScriptTransition_WipeRight,
    keScriptTransition_WipeUp,
    keScriptTransition_WipeDown,
    keScriptTransition_WipeCircle,
    keScriptTransition_CrossFade,
    keScriptTransition_Cut,
    keScriptTransition_Num
};

// The colour of a script transition (PSP names and values; cSSXScriptEngine::MakeTransitionObject).
enum eScriptTransitionColour {
    keScriptTransitionColour_Black = 0,
    keScriptTransitionColour_White = 1,
};

// The transition being run. Size 0x18.
struct tScriptObjTransitionInfo {
    /* 0x00 */ eScriptTransition transition;
    /* 0x04 */ float inTime;
    /* 0x08 */ float holdTime;
    /* 0x0C */ float outTime;
    /* 0x10 */ int transitionColour;
    /* 0x14 */ float currTime;
};

// The script object that runs camera transitions. Size 0x30.
class cScriptObjTransition : public cScriptObject {
public:
    cScriptObjTransition();
    // No declared destructor: retail has no out-of-line copy and derived destructors call ~cScriptObject directly.
    virtual void PauseObjScript();
    virtual void ResumeObjScript();
    // Slots 8 and 9: pure here; cTransitionMan implements both. The PSP calls GetViewIndex virtually where retail
    // calls slot 9.
    virtual bool IsTransitionPending() = 0; // slot 8 (cTransitionMan's name): cGFSectionLoadState::update waits on it
    virtual int GetViewIndex() = 0;
    void Update(float frameDelta);
    // The times are in 60ths of a second.
    void SetTransition(int playerID, eScriptTransition transition, float currFrame, float outFrames, float inFrames,
                       float holdFrames);
    void SetTransition(int playerID, eScriptTransition transition, int transitionColour, float currFrame,
                       float outFrames, float inFrames, float holdFrames);
    void SetCameraManager(cScriptObjCameraManager* pManager);
    bool IsInUseByPlayer(int playerID);
    // Out-of-line copies in inline/scriptobjtransition_284AA8, in this order (PSP names).
    tScriptObjTransitionInfo* GetTransitionInfo() { return &mInfo; }
    cScriptObjCameraManager* GetCameraManager() { return mpCameraManager; }
    virtual int GetNumScriptEntities() { return 0; }
    virtual cScriptEntity* GetScriptEntity(int index) { return 0; }

    /* 0x10 */ cScriptObjCameraManager* mpCameraManager;
    /* 0x14 */ int mPlayerID;
    /* 0x18 */ tScriptObjTransitionInfo mInfo;
};

#endif /* SCRIPTER_SCRIPTOBJTRANSITION_H */
