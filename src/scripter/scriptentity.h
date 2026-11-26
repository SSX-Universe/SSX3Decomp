#ifndef SCRIPTER_SCRIPTENTITY_H
#define SCRIPTER_SCRIPTENTITY_H

#include "common.h"
#include "inseq/scriptplayermain.h"

class cScriptPlayerEntity;
class cScriptPlayerChannel;
class cInSeqCommEntity;
struct tInSeqScriptEntityBlockHeader;

// Something an in-game sequence can lock and release. Only a vtable.
class cInSeqCommEntity {
public:
    virtual void OnInSeqLock(cScriptPlayerEntity* entity, int arg);
    virtual void OnInSeqRelease(cScriptPlayerEntity* entity, int arg);
};

// One entity's header inside raw script data (names from the PSP build). Size 0xC.
struct tInSeqEntityHeader {
    /* 0x0 */ unsigned short headerSize;
    /* 0x2 */ unsigned char numChannels;
    /* 0x3 */ unsigned char type;
    /* 0x4 */ int numFrames;
    /* 0x8 */ char nextSectionStart;
    /* 0x9 */ char dummyPad[3];
};

// Size 0x3C. Only the members used by decompiled code are declared.
class cScriptPlayerEntity {
public:
    cScriptPlayerEntity();
    void SetEntityComm(cInSeqCommEntity* comm);
    int GetCurrVariation();
    int GetScriptLength();
    unsigned int GetProjectID();
    cScriptPlayerChannel* GetChannel(int index);

    /* 0x0 */ char Unknown0[0x4];
    /* 0x4 */ const char* mpData;
    /* 0x8 */ cScriptPlayerMain* mpOwner;
    /* 0xC */ void* mpUserData;
    /* 0x10 */ tInSeqScriptEntityBlockHeader* mpBlockHeader;
    /* 0x14 */ unsigned int* mpVariationTable;
    /* 0x18 */ int mCurrVariation;
    /* 0x1C */ tInSeqEntityHeader* mpSystemHeader;
    /* 0x20 */ const char* mpHeader;
    /* 0x24 */ cScriptPlayerChannel** mpChannelPlayers;
    /* 0x28 */ bool mIsPlaying;
    /* 0x2C */ cInSeqCommEntity* mpEntityComm;
    /* 0x30 */ char Unknown30[0xC];

    cScriptPlayerMain* GetOwner() { return mpOwner; }
};

// A scripted object in the world that a script player can drive. Size 0xC.
class cScriptEntity : public cInSeqCommEntity {
public:
    cScriptEntity();
    bool IsPlaying();
    void DetachEntity();
    void PauseEntityScript();
    void OnInSeqLock(cScriptPlayerEntity* pEntity, int type);
    void OnInSeqRelease(cScriptPlayerEntity* pEntity, int type);
    void ResumeEntityScript();
    cScriptPlayerEntity* GetPlayer() { return mpEntity; }
    int GetDatabaseID() { return mDBID; }

    /* 0x0 */ // vtable pointer
    /* 0x4 */ int mDBID;
    /* 0x8 */ cScriptPlayerEntity* mpEntity;
};

class cScriptObjCameraManager;

// A scripted camera entity. Size 0x14.
class cScriptEntityCamera : public cScriptEntity {
public:
    cScriptEntityCamera();
    void OnInSeqLock(cScriptPlayerEntity* pEntity, int type);
    void OnInSeqRelease(cScriptPlayerEntity* pEntity, int type);

    /* 0x0C */ int mSubType;
    /* 0x10 */ cScriptObjCameraManager* mpCamManager;
};

#endif /* SCRIPTER_SCRIPTENTITY_H */
