#ifndef INSEQ_SCRIPTPLAYERMAIN_H
#define INSEQ_SCRIPTPLAYERMAIN_H

#include "common.h"

class cInSeq;
class cInSeqComm;
class cScriptPlayerEntity;
struct tInSeqScriptHeader;

// Plays one in-game sequence script. Names and offsets from the PSP build up to mNumSteps (the PS2
// bools after it are 4 bytes, so later members aren't placed yet).
class cScriptPlayerMain {
public:
    // The header inside raw script data, or null if the data's version is below 13.
    static const char* GetHeader(const char* pData);
    void Pause();
    void Resume();
    int GetID() { return mID; }
    bool IsLoopingScript() { return mLoopScript; }
    bool IsPlaying() { return mPlayState != 0; }
    bool IsPaused() { return mNumPaused > 0; }
    int GetNumUpdatesToEndLeft();
    void UpdateFrame();
    void Play(bool loopScript);
    void Stop();

    /* 0x00 */ int mID;
    /* 0x04 */ const char* mpData;
    /* 0x08 */ cInSeq* mpManager;
    /* 0x0C */ void* mpUserData;
    /* 0x10 */ tInSeqScriptHeader* mpSystemHeader;
    /* 0x14 */ const char* mpDataHeader;
    /* 0x18 */ cScriptPlayerEntity* mpEntityPlayers;
    /* 0x1C */ bool mLoopScript;
    /* 0x20 */ int mPlayState; // eScriptPlayState
    /* 0x24 */ float mPlaySpeed;
    /* 0x28 */ float mCurrFrame;
    /* 0x2C */ int mNumPaused;
    /* 0x30 */ int mScriptLength;
    /* 0x34 */ int mJumpFrame;
    /* 0x38 */ int mNumSteps;
    /* 0x3C */ bool mEntityUpdateInProgress;
    /* 0x40 */ bool mDoStopInEntityUpdate;
    /* 0x44 */ cInSeqComm* mpPreviewCommInterface;
};

#endif /* INSEQ_SCRIPTPLAYERMAIN_H */
