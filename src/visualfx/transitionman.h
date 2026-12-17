#ifndef VISUALFX_TRANSITIONMAN_H
#define VISUALFX_TRANSITIONMAN_H

// Inline methods have out-of-line copies in src/inline units (#pragma implementation).
#pragma interface

#include "common.h"
#include "object/objnode.h"
#include "scripter/scriptobjtransition.h"

// What started a transition (PSP values).
enum eTransitionInitiator {
    eTransitionInitiator_Invalid = 0,
    eTransitionInitiator_Rider = 1,
    eTransitionInitiator_NIS = 2,
    eTransitionInitiator_Other = 3,
};

// Screen transition effects. The PSP build's cTransitionObj has only static data; the vtable pointer is at 0x0.
class cTransitionObj {
public:
    cTransitionObj();
    // Inline: the transition dtors expand it, and retail keeps an out-of-line copy (inline/transitionman_2F8000).
    virtual ~cTransitionObj() {}
    virtual void Draw(float alpha) = 0; // PSP name
    static void InitializeBuffers();
    // Transitions are built in a fixed set of buffers.
    void* operator new(unsigned int size);
    void operator delete(void* memory); // PSP name

    static char mBuffer[4][100];
    static bool mbBufferUsed[4];
};

// A grabbed copy of the screen (PSP layout). Size 0x8.
struct tScreenGrabHandle {
    tScreenGrabHandle()
    {
        mMemory = 0;
        mTextureId = -1;
    }
    bool initialized() { return mTextureId != -1; }

    /* 0x0 */ char* mMemory;
    /* 0x4 */ int mTextureId;
};

// A view's screen transition manager. Only what decompiled code uses is declared.
class cTransitionMan : public cObjNode, public cScriptObjTransition {
public:
    cTransitionMan(const int bucket, int viewIndex);
    virtual ~cTransitionMan();
    virtual void OnStartObjectUse(int playerID);
    virtual void OnEndObjectUse(int playerID);
    void EndTransition();
    void render();
    void update();
    void PauseTransition(bool doPause);
    bool StartTransitionIn(eTransitionInitiator initiator, cTransitionObj* transition, float inTime, float holdTime);
    bool StartTransitionOut(eTransitionInitiator initiator, cTransitionObj* transition, float outTime);
    bool StartTransition(eTransitionInitiator initiator, cTransitionObj* transitionIn, cTransitionObj* transitionOut,
                         float inTime, float holdTime, float outTime, bool useScreenGrab, float* externalTimePercentage);
    void StartTransitionScreenGrab(eTransitionInitiator initiator, cTransitionObj* transition, float transitionTime, float* externalTimePercentage);
    float GetTransitionTimeLeft();
    virtual bool IsTransitionPending();
    virtual int GetViewIndex(); // out of line with inline/splashfx_2F7F90's getters (see there)
    bool IsTransitionActive() { return mbPlayingTransition; }
    eTransitionInitiator GetTransitionInitiator() { return mCurrentInitiator; }

    // cObjNode 0x0-0xF, cScriptObjTransition 0x10-0x3F
    /* 0x40 */ int mNumPause;
    /* 0x44 */ bool mbPlayingTransition; // PSP 0x40
    /* 0x48 */ float mfCurrentTime;
    /* 0x4C */ cTransitionObj* mTransitionIn;
    /* 0x50 */ cTransitionObj* mTransitionOut;
    /* 0x54 */ float mfInTime;
    /* 0x58 */ float mfHoldTime;
    /* 0x5C */ float mfOutTime;
    /* 0x60 */ bool mUsingScreenGrab;
    /* 0x64 */ bool mRequestingScreenGrab;
    /* 0x68 */ tScreenGrabHandle mScreenGrabHandle;
    /* 0x70 */ float* mExternalTimePercentage;
    /* 0x74 */ int mViewIndex;
    /* 0x78 */ eTransitionInitiator mCurrentInitiator;
    /* 0x7C */ bool mRequestingDelete;
    /* 0x80 */ int mRequestDeleteFrame;
};

#endif /* VISUALFX_TRANSITIONMAN_H */
