#ifndef INSEQ_SCRIPTPLAYERMAIN_H
#define INSEQ_SCRIPTPLAYERMAIN_H

#include "common.h"

class cInSeq;
class cInSeqComm;
class cScriptPlayerEntity;

// The start of raw script data (names from the PSP build). Size 0x10.
struct tInSeqScriptHeader {
    /* 0x0 */ unsigned char isSmallEndian;
    /* 0x1 */ unsigned char numEntities;
    /* 0x2 */ unsigned short headerSize;
    /* 0x4 */ unsigned int projectID;
    /* 0x8 */ unsigned int size;
    /* 0xC */ char nextSectionStart;
    /* 0xD */ char dummyPad[3];
};

// Plays one in-game sequence script. Names and offsets from the PSP build up to mNumSteps (the PS2
// bools after it are 4 bytes, so later members aren't placed yet).
// A script player's state (PSP names).
enum eScriptPlayState {
    keScriptPlayState_Stopped = 0,
    keScriptPlayState_PlayPending = 1,
    keScriptPlayState_PlayExecuting = 2,
    keScriptPlayState_Playing = 3,
    keScriptPlayState_PlayEnding = 4,
};

class cScriptPlayerMain {
public:
    cScriptPlayerMain();
    ~cScriptPlayerMain();
    unsigned int Init(const char* pScriptData, cInSeq* pManager, int ID); // returns the script size
    // The script's own header inside raw script data, or null if the sequence header is shorter than 13 bytes.
    static const char* GetHeader(const char* pData);
    static int GetNumEntities(const char* pData);
    int GetNumEntities() { return mpSystemHeader->numEntities; }
    static unsigned int GetProjectID(const char* pData);
    static unsigned int GetDataSize(const char* pData);
    // The raw data of entity entityIndex in a script block (PSP DWARF name, inlined there).
    static const char* GetEntityScriptData(const char* pScriptData, int entityIndex);
    void SetLoop(bool loopScript);
    // Plays the script from the start up to its jump frame with comm as the temporary interface.
    void Preview(cInSeqComm* comm);
    void GoToFrame(int frame);
    void StepNextFrame();
    void DeInit();
    void Pause();
    void SetPlaySpeed(float playSpeed);
    void Resume();
    int GetID() { return mID; }
    bool IsLoopingScript() { return mLoopScript; }
    bool IsPlaying() { return mPlayState != keScriptPlayState_Stopped; }
    bool IsPaused() { return mNumPaused > 0; }
    bool IsFrameDataAvailable() { return mPlayState == keScriptPlayState_Playing || mPlayState == keScriptPlayState_PlayEnding; }
    bool IsStopping() { return mPlayState == keScriptPlayState_PlayEnding; } // eScriptPlayState
    int GetNumUpdatesToEndLeft();
    int GetScriptLength();
    void UpdateFrame();
    void Play(bool loopScript);
    void Play(); // keeps the current looping setting
    void Stop();
    void DoUpdateFrame();
    // Replaces the user data and returns the previous one.
    void* SetUserData(void* pUserData);
    void* GetUserData() { return mpUserData; }
    cScriptPlayerEntity* GetEntity(int entityIndex);
    // The preview interface if one is set, otherwise the sequencer's.
    cInSeqComm* GetInSeqCommInterface();
    // Moves every entity to a frame. True while any of them is still playing.
    bool DoUpdate(float currFrame, float prevFrame, float frameDelta);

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
