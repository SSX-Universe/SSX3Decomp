#ifndef CAMERA_TRIGGER_CAMERATRIGGERLIST_H
#define CAMERA_TRIGGER_CAMERATRIGGERLIST_H

#include "common.h"
#include "eamath.h"
#include "util/comm/commendian.h"
#include "object/flexrailnode.h"

class cCTVolume;
class cCTBoundObj;
class cCTSpline;

// What a bounded camera looks at (PSP names).
enum eCTTargetType {
    eCTTargetRider = 0,
    eCTTargetPoint = 1,
    eCTTargetInstance = 2,
};

// Which triggers are live (PSP names; flags, cCameraTriggerMan::setTriggers takes one).
enum eCTGameMode {
    eCTGameModeReplay = 1,
    eCTGameModeGameplay = 2,
    eCTEnterActionMandatory = 4,
    eCTExitActionMandatory = 8,
};

// Names from the PSP build.
// The cameras a switch action can ask for (PSP enum).
enum eCTSwitchType {
    eCTSwitchMid = 0,
    eCTSwitchNear = 1,
    eCTSwitchFar = 2,
    eCTSwitchHalfPipe = 3,
    eCTSwitchIdle = 4,
    eCTSwitchTight = 5,
    eCTSwitchSlopeStyle = 6,
    eCTSwitchFirstPerson = 7,
    eCTSwitchTricky = 8,
    eCTSwitchMidLeft = 9,
    eCTSwitchMidRight = 10,
    eCTSwitchManual = 11,
    eCTSwitchMidFOV = 12,
    eCTSwitchLazy = 13,
    eCTSwitchStubborn = 14,
    eCTSwitchVeryFar = 15,
    eCTSwitchBootLeft = 16,
    eCTSwitchBootRight = 17,
    eCTSwitchDirection_N = 18,
    eCTSwitchDirection_NW = 19,
    eCTSwitchDirection_W = 20,
    eCTSwitchDirection_SW = 21,
    eCTSwitchDirection_S = 22,
    eCTSwitchDirection_SE = 23,
    eCTSwitchDirection_E = 24,
    eCTSwitchDirection_NE = 25,
    eCTSwitchPaulStubborn = 26,
    eCTSwitchLarryStubborn = 27,
    eCTSwitchDynamicLarryStubborn = 28,
    eCTSwitchDynamicPaulStubborn = 29,
    eCTSwitchDynamicStubborn = 30,
    eCTSwitchHighStubborn = 31,
    eCTSwitchLookBack = 32,
    eCTSwitchMatrix = 33,
    eCTSwitchRelativeFront = 34,
    eCTSwitchRelativeFrontLeft = 35,
    eCTSwitchRelativeLeft = 36,
    eCTSwitchRelativeRearLeft = 37,
    eCTSwitchRelativeRear = 38,
    eCTSwitchRelativeRearRight = 39,
    eCTSwitchRelativeRight = 40,
    eCTSwitchRelativeFrontRight = 41,
    eCTSwitchPreferred = 42,
    eCTSwitchCustom = 43,
    eCTSwitchARA1 = 44,
    eCTSwitchASS1 = 45,
    eCTSwitchABA1 = 46,
    eCTSwitchABC1 = 47,
    eCTSwitchBRA2 = 48,
    eCTSwitchBHP1 = 49,
    eCTSwitchCRA3 = 50,
    eCTSwitchCHP2 = 51,
    eCTSwitchCBA2 = 52,
    eCTSwitchDRA4 = 53,
    eCTSwitchDBC2 = 54,
    eCTSwitchDSS2 = 55,
    eCTSwitchERA5 = 56,
    eCTSwitchESS3 = 57,
    eCTSwitchEBA3 = 58,
    eCTSwitchEHP3 = 59,
    eCTSwitchEBC3 = 60,
    eCTSwitchDEFAULT_1 = 61,
    eCTSwitchDEFAULT_2 = 62,
    eCTSwitchDEFAULT_3 = 63,
    eCTSwitchDEFAULT_4 = 64,
    eCTSwitchDEFAULT_5 = 65,
    eCTSwitchSAFE_LOW = 66,
    eCTSwitchSAFE_HIGH = 67,
    eCTSwitchSPOKE = 68,
    eCTSwitchSUPERPIPE = 69,
    eCTSwitchPOST_RACE_1 = 70,
    eCTSwitchPOST_RACE_2 = 71,
    eCTSwitchPOST_RACE_3 = 72,
    eCTSwitchPOST_RACE_4 = 73,
    eCTSwitchPOST_RACE_5 = 74,
    eCTSwitchPOST_RACE_6 = 75,
};

enum eCTActionType {
    eCTActionSwitchCam = 0,
    eCTActionBoundedCam = 1,
    eCTActionSpline = 2,
    eCTActionNone = 3,
    eCTActionNum = 4,
};

// What a camera trigger does. Size 0x8.
class cCTAction {
public:
    /* 0x0 */ eCTActionType Type;
    /* 0x4 */ // vtable pointer
    virtual void purge(); // slot 1, by the PSP call in cCameraTriggerList::reset
};

class cCTActionNone : public cCTAction {
public:
    cCTActionNone() { Type = eCTActionNone; }
};

// A trigger action that switches the camera. PSP names; size 0x10.
class cCTActionSwitchCam : public cCTAction {
public:
    cCTActionSwitchCam()
    {
        BlendTime = 1.0f;
        Type = eCTActionSwitchCam;
        SwitchType = eCTSwitchMid;
    }

    /* 0x8 */ int SwitchType; // the PSP's eCTSwitchType
    /* 0xC */ float BlendTime;
};

// Only the members used by decompiled code are declared.
class cCTActionBoundedCam : public cCTAction {
public:
    cCTActionBoundedCam()
    {
        Type = eCTActionBoundedCam;
        BlendTime = 1.0f;
        FieldOfView = EA::Math::kPi / 6.0f;
        IdealDist = 400.0f;
        PitchOffset = 25.0f;
        HeightOffset = 70.0f;
        BoundObj = 0;
        TargetType = eCTTargetRider;
        TargetPoint = t3Vector::Zero;
        LeadDistance = 0.0f;
    }
    virtual void purge();

    /* 0x08 */ cCTBoundObj* BoundObj;
    /* 0x0C */ float BlendTime;
    /* 0x10 */ float IdealDist;
    /* 0x14 */ float FieldOfView;
    /* 0x18 */ float HeightOffset;
    /* 0x1C */ float PitchOffset;
    /* 0x20 */ float LeadDistance;
    /* 0x24 */ int TargetType; // eCTTargetType in the PSP build
    /* 0x28 */ t3Vector TargetPoint;
};

class cCTActionSpline : public cCTAction {
public:
    cCTActionSpline()
    {
        Type = eCTActionSpline;
        BlendTime = 1.0f;
        FieldOfView = EA::Math::kPi / 6.0f;
        Time = 4.0f;
        Spline = 0;
        LeadDistance = 0.0f;
        HeightOffset = 0.0f;
    }
    virtual void purge();

    /* 0x08 */ cCTSpline* Spline;
    /* 0x0C */ float BlendTime;
    /* 0x10 */ float FieldOfView;
    /* 0x14 */ float LeadDistance;
    /* 0x18 */ float Time;
    /* 0x1C */ float HeightOffset;
};

struct tCameraTrigger;

// Each reads one object from a buffer and advances it; the read functions return 0 on success.
int get_cCTActionNone(char** buffer, cCTActionNone& action);
int get_cCTActionSwitchCam(char** buffer, cCTActionSwitchCam& action);
int get_cCTActionBoundedCam(char** buffer, cCTActionBoundedCam& action);
int get_cCTActionSpline(char** buffer, cCTActionSpline& action);
int readTrigger(char** buffer, tCameraTrigger*& trigger, int version);
int readVolume(char** buffer, cCTVolume*& volume, int version);
int get_camaction(char** buffer, cCTAction*& action);
// Reads a spline, allocating it, and returns the bytes read.
int get_camspline(char** buffer, cCTSpline*& spline);
int readBoundObj(char** buffer, cCTBoundObj*& boundObj, int version);
int get_camboundobj(char** buffer, cCTBoundObj*& boundObj); // still in an asm segment (0x171690)
int readAction(char** buffer, cCTAction*& action, int version);

// A trigger's node in the spatial tree (a cTypedSpaceNode in the PSP build). Size 0x10.
class cCTNode : public cTypedSpaceNode {
public:
    cCTNode() { type = kSNT_CameraTrigger; }

    /* 0xC */ tCameraTrigger* Trigger;
};

// A camera trigger: a volume that switches camera actions when a rider enters or leaves it. Only the members
// used by decompiled code are declared.
struct tCameraTrigger {
    tCameraTrigger()
    {
        Volume = 0;
        EnterAction = 0;
        ExitAction = 0;
        TriggerID = 0;
        GameMode = 3;
    }
    ~tCameraTrigger();

    /* 0x00 */ unsigned int TriggerID;
    /* 0x04 */ unsigned int GameMode;
    /* 0x08 */ cCTVolume* Volume;
    /* 0x0C */ cCTAction* EnterAction;
    /* 0x10 */ cCTAction* ExitAction;
    /* 0x14 */ cCTNode SpaceNode;
};

// The camera triggers of a level, loaded from a file. Size 0x14.
class cCameraTriggerList {
public:
    cCameraTriggerList(); // PSP name
    ~cCameraTriggerList();
    void init();
    void reset();
    void purge();
    int loadFromFile(const char* fileName);
    int loadFromBuffer(char* buffer);
    bool insert(tCameraTrigger* trigger, int index);
    tCameraTrigger* findTrigger(unsigned int id);
    void readCookie(char** buffer);
    int readHeader(char** buffer, int version);
    void initHeader();
    int headerSize();

    /* 0x00 */ tCameraTrigger** Triggers;
    /* 0x04 */ int NumTriggers;
    /* 0x08 */ unsigned int NextID;
    /* 0x0C */ int Cookie;
    /* 0x10 */ int Time;
};

#endif /* CAMERA_TRIGGER_CAMERATRIGGERLIST_H */
