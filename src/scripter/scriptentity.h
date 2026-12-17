#ifndef SCRIPTER_SCRIPTENTITY_H
#define SCRIPTER_SCRIPTENTITY_H
#pragma interface

#include "common.h"
#include "inseq/scriptplayermain.h"
#include "inseq/inseq.h"

class cScriptPlayerEntity;
class cScriptPlayerChannel;
class cInSeqCommEntity;

// Something an in-game sequence can lock and release. Only a vtable.
class cInSeqCommEntity {
public:
    virtual void OnInSeqLock(cScriptPlayerEntity* entity, int arg);
    virtual void OnInSeqRelease(cScriptPlayerEntity* entity, int arg);
    // PS2 order, from cScriptPlayerEntity::ExecutePlay: the key event comes before the update.
    virtual void OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float time, int key);
    virtual void OnInSeqUpdate(cScriptPlayerEntity* pEntity, int type, float time, float deltaTime, int frame);
};

// The start of one entity's block of script data (names from the PSP build). Size 0xC.
struct tInSeqScriptEntityBlockHeader {
    /* 0x0 */ unsigned int blockSize;
    /* 0x4 */ unsigned int numVariations;
    /* 0x8 */ unsigned int varOffsetTableStart;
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

// One channel of a scripted entity's data. The virtual order is the PSP build's; the parameters of the first
// three aren't confirmed, and only the slots up to GetCustom are declared.
class cScriptPlayerChannel : public cScriptMemOp {
public:
    // The empty base takes 4 bytes at 0x0.
    // vtable pointer at 0x4
    virtual bool Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events);
    virtual void Stop();
    virtual bool Update(float currFrame, float frameDelta, int& eventBits);
    virtual void* GetValue();
    virtual void* GetCustom();
    virtual int GetNextKeyFrame();
    virtual int GetType();
    virtual cScriptPlayerEntity* GetOwner();
    virtual bool IsPlaying();
};

// The start of a spline channel's data (PSP layout). The keys follow numKeys.
struct tInSeqSplineChannelHeader {
    /* 0x0 */ unsigned int numKeys;
    /* 0x4 */ char keyStart;
    /* 0x5 */ char dummyPad[3];
};

// One spline key (PSP layout). keySize is the offset to the next key.
struct tInSeqSplineChannelKey {
    /* 0x00 */ unsigned short keySize;
    /* 0x02 */ unsigned short frameNum;
    /* 0x04 */ float splineCoef[4];
    /* 0x14 */ char customDataStart; // present when the key is bigger than 0x14
    /* 0x15 */ char dummyPad[3];
};

// The value of a cubic spline segment at t (PSP name; defined in inseq/inseq).
float GetCubicSplineValue(float paramValue, float* pCoefficientArray);

// A channel that follows a spline of keys (names from the PSP build; PS2 offsets). Play is declared first so
// that no vtable is emitted here.
class cScriptPlayerChannelSpline : public cScriptPlayerChannel {
public:
    cScriptPlayerChannelSpline();
    virtual bool Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events);
    virtual void Stop();
    virtual bool Update(float currFrameNum, float frameDelta, int& events);
    virtual void* GetValue();
    virtual void* GetCustom();
    virtual int GetNextKeyFrame();
    virtual int GetType();
    virtual cScriptPlayerEntity* GetOwner();
    virtual bool IsPlaying();

    /* 0x08 */ const char* mpData;
    /* 0x0C */ cScriptPlayerEntity* mpOwner;
    /* 0x10 */ tInSeqSplineChannelHeader* mpHeader;
    /* 0x14 */ tInSeqSplineChannelKey* mpCurrKey;
    /* 0x18 */ unsigned int mCurrKeyIndex;
    /* 0x1C */ float mCurrKeyValue;
    /* 0x20 */ const char* mpCurrKeyCustom;
    /* 0x24 */ tInSeqSplineChannelKey* mpNextKey;
};

// In front of each channel's data in an entity header; no source name.
struct tInSeqChannelBlock {
    /* 0x0 */ unsigned short type;
    /* 0x2 */ unsigned short size;
};

// Size 0x3C. Only the members used by decompiled code are declared.
class cScriptPlayerEntity : public cScriptMemOp {
public:
    cScriptPlayerEntity();
    ~cScriptPlayerEntity();
    // Returns the size of the entity's block.
    unsigned int Init(const char* pScriptData, cScriptPlayerMain* pOwner);
    cInSeqCommEntity* SetEntityComm(cInSeqCommEntity* pEntityComm);
    // Replaces the user data and returns the previous one.
    void* SetUserData(void* userData);
    int GetCurrVariation();
    int GetNumVariations();
    // These read raw entity data (GetHeader and GetDataSize: PSP DWARF names, inlined there).
    static int GetNumVariations(const char* pData);
    static int GetType(const char* pData);
    static const char* GetHeader(const char* pScriptData, int varIndex);
    static unsigned int GetDataSize(const char* pScriptData);
    unsigned int GetDataSize();
    int GetNumFrames(); // descriptive name
    int GetScriptLength();
    unsigned int GetProjectID();
    cScriptPlayerChannel* GetChannel(int channelIndex);
    void Stop();
    bool SetupPlay();
    bool ExecutePlay();
    // Plays every channel again from the start; true if any of them has keys left.
    bool Restart();
    // Runs every channel up to currFrame; true while any of them is still playing.
    bool DoFrameUpdate(float currFrameNum, float frameDelta);
    // Advances to currFrame, optionally stopping at every channel key on the way.
    bool Update(float prevFrameNum, float currFrameNum, float frameDelta, bool checkForKeyFrameBreaks);
    void DeInit();
    void SetEntityVariation(int varIndex);

    // The empty base takes 4 bytes at 0x0.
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
    /* 0x30 */ bool mSetupScriptHasKeysLeft; // PSP 0x2D
    /* 0x34 */ int mSetupScriptInitialEventBits;
    /* 0x38 */ bool mWaitingPlayExec;

    cScriptPlayerMain* GetOwner() { return mpOwner; }
    const char* GetHeader() { return mpHeader; }
    // The header of one variation, or 0 if its block is older than version 9.
    const char* GetHeader(int variation);
    int GetType();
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
    // Empty; their bodies are in scripter/scriptobjrider.h.
    void OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float currFrame, int eventBits);
    void OnInSeqUpdate(cScriptPlayerEntity* pEntity, int type, float time, float deltaTime, int frame);
    void ResumeEntityScript();
    // The next vtable slot; the body is out of line.
    virtual bool IsMatchingEntity(cScriptPlayerEntity* pEntity, int type);
    cScriptPlayerEntity* GetPlayer() { return mpEntity; }
    int GetDatabaseID() { return mDBID; }
    void SetDatabaseID(int dbID) { mDBID = dbID; }   // PSP name
    void ClearDatabaseID() { mDBID = -1; }      // PSP name

    /* 0x0 */ // vtable pointer
    /* 0x4 */ int mDBID;
    /* 0x8 */ cScriptPlayerEntity* mpEntity;
};

// The manual camera script header (PSP layout).
struct tSSXHeaderCameraManual {
    /* 0x00 */ float nearPlane;
    /* 0x04 */ float farPlane;
    /* 0x08 */ float basePosX;
    /* 0x0C */ float basePosY;
    /* 0x10 */ float basePosZ;
    /* 0x14 */ float baseRotZ;
    /* 0x18 */ float baseRotY;
    /* 0x1C */ float baseRotX;
    /* 0x20 */ signed char anchorPos;
    /* 0x21 */ signed char subType;
};

tSSXHeaderCameraManual* GetSSXCameraManualHeader(cScriptPlayerEntity* entity);

// The target camera script header (PSP layout).
struct tSSXHeaderCameraTarget {
    /* 0x00 */ float nearPlane;
    /* 0x04 */ float farPlane;
    /* 0x08 */ float basePosX;
    /* 0x0C */ float basePosY;
    /* 0x10 */ float basePosZ;
    /* 0x14 */ float baseRotZ;
    /* 0x18 */ float baseRotY;
    /* 0x1C */ float baseRotX;
    /* 0x20 */ signed char anchorPos;
    /* 0x21 */ signed char subType;
};

tSSXHeaderCameraTarget* GetSSXCameraTargetHeader(cScriptPlayerEntity* entity);

// The subject camera script header (PSP layout).
struct tSSXHeaderCameraSubject {
    /* 0x00 */ float nearPlane;
    /* 0x04 */ float farPlane;
    /* 0x08 */ float basePosX;
    /* 0x0C */ float basePosY;
    /* 0x10 */ float basePosZ;
    /* 0x14 */ float baseRotZ;
    /* 0x18 */ float baseRotY;
    /* 0x1C */ float baseRotX;
    /* 0x20 */ signed char anchorPos;
    /* 0x21 */ signed char subType;
    /* 0x22 */ signed char subject; // PSP names
    /* 0x23 */ signed char padding;
};

tSSXHeaderCameraSubject* GetSSXCameraSubjectHeader(cScriptPlayerEntity* entity);

// The algorithmic camera script header (PSP layout).
struct tSSXHeaderCameraAlgorithmic {
    /* 0x00 */ float nearPlane;
    /* 0x04 */ float farPlane;
    /* 0x08 */ float baseRotZ;
    /* 0x0C */ float baseRotY;
    /* 0x10 */ float baseRotX;
    /* 0x14 */ float stickiness;
    /* 0x18 */ float maxSpeed;
    /* 0x1C */ signed char subType;
    /* 0x1D */ signed char subject;
    /* 0x1E */ signed char areAnglesWorldRelative;
    /* 0x1F */ signed char padding;
};

tSSXHeaderCameraAlgorithmic* GetSSXCameraAlgorithmicHeader(cScriptPlayerEntity* entity);

// The camera manager script header (PSP layout).
struct tSSXHeaderCameraManager {
    /* 0x00 */ signed char musicSync;
    /* 0x01 */ signed char padding[3];
};

tSSXHeaderCameraManager* GetSSXCameraManagerHeader(cScriptPlayerEntity* entity);


class cScriptObjCameraManager;

// A scripted camera entity. Size 0x14.
class cScriptEntityCamera : public cScriptEntity {
public:
    cScriptEntityCamera();
    void OnInSeqLock(cScriptPlayerEntity* pEntity, int type);
    void OnInSeqRelease(cScriptPlayerEntity* pEntity, int type);
    bool IsMatchingEntity(cScriptPlayerEntity* pEntity, int type);
    void SetCameraManager(cScriptObjCameraManager* pCamManager) { mpCamManager = pCamManager; }
    int GetSubType() { return mSubType; } // PSP name

    /* 0x0C */ int mSubType;
    /* 0x10 */ cScriptObjCameraManager* mpCamManager;
};


// Out-of-line copies in inline/scriptentity_284888 (#pragma implementation).

inline bool cScriptEntity::IsMatchingEntity(cScriptPlayerEntity* pEntity, int type)
{
    return true;
}

#endif /* SCRIPTER_SCRIPTENTITY_H */
