#ifndef SCRIPTER_SCRIPTOBJEVENT_H
#define SCRIPTER_SCRIPTOBJEVENT_H

#pragma interface

#include "common.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptobj.h"

// A world script to abort (PSP layout).
struct tScriptObjEventWSAbort {
    /* 0x0 */ unsigned int hashID;
    /* 0x4 */ int worldSectionID;
};

// A sound started by a scripted event (PSP layout; the PS2 bool is 4 bytes).
struct tScriptObjEventSound {
    void Reset()
    {
        soundID = -1;
        soundHandle = -1;
        endSound = false;
    }

    /* 0x0 */ int soundHandle;
    /* 0x4 */ bool endSound;
    /* 0x8 */ int soundID;
};

struct tScriptSoundBankInfo;
class cScriptPlayerEntity;

// The script object that runs scripted events (aborting world scripts, sounds). Size 0xFC (PSP 0xF8).
// Only what decompiled code uses is declared.
class cScriptObjEvent : public cScriptEntity, public cScriptObject {
public:
    cScriptObjEvent();
    // Inline: the engine destructor expands it (linkonce in the July 17 build).
    virtual ~cScriptObjEvent() {}
    virtual void OnStartObjectUse(int playerID);
    virtual void OnEndObjectUse(int playerID);
    virtual int GetNumScriptEntities() { return 1; }
    virtual cScriptEntity* GetScriptEntity(int index) { return this; } // PSP name
    virtual void OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float currFrame, int eventBits);
    void Update();
    bool IsMatchingEntity(cScriptPlayerEntity* pEntity, int type);
    // The sound at a script index and the number of the bank it comes from (PSP name).
    void ScriptSoundIDToGameSoundInfo(int scriptSoundID, int& gameSoundIndex, int& gameSoundBankID);

    /* 0x1C */ tScriptObjEventWSAbort mAbortWorldScripts[20];
    /* 0xBC */ tScriptObjEventSound mSounds[4];
    /* 0xEC */ int mNumAbortWorldScripts;
    /* 0xF0 */ bool mHasTriggeredSpeechEvents; // PSP 0xF0
    /* 0xF4 */ bool mCheckForStopOnSpeechEnd;  // PSP 0xF1
    /* 0xF8 */ tScriptSoundBankInfo* mpSoundBankInfo; // PSP 0xF4
};

#endif /* SCRIPTER_SCRIPTOBJEVENT_H */
