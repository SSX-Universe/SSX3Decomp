#ifndef AI_COMPUTER_H
#define AI_COMPUTER_H
#pragma interface

#include "common.h"
#include "vector.h"
#include "ai/riderhandler.h"

// The computer rider's command while wiped out (PSP layout).
struct tWipeoutCmd {
    unsigned int Count : 12;
    unsigned int Reset : 1;
    unsigned int Recover : 1;
};

// The computer rider's state, saved into replays as one block. Size 0x150 on PS2 (0xD0 on PSP). Only the
// members used by decompiled code are declared.
class cComputerState {
public:
    /* 0x000 */ float mDesiredSpeed;
    /* 0x004 */ float mAccuracy;
    /* 0x008 */ float mRiderDifficulty;
    /* 0x00C */ float mTrickDifficulty;
    /* 0x010 */ short mPathDifficulty;
    /* 0x012 */ char Unknown012[0x2];
    /* 0x014 */ bool mShouldTakeShortcuts;
    /* 0x018 */ bool mShouldBeRandom;
    /* 0x01C */ int mGrabID;
    /* 0x020 */ bool mIsSpinTrick;
    /* 0x024 */ bool mIsGonnaMessUp;
    /* 0x028 */ bool mIsNaturalAir;
    /* 0x02C */ bool mToPipe;
    /* 0x030 */ bool mToRail;
    /* 0x034 */ bool mIsUber;
    /* 0x038 */ bool mIsTweak;
    /* 0x03C */ float mHoldToLandTime;
    /* 0x040 */ float mGrabStartTime;
    /* 0x044 */ float mGrabEndTime;
    /* 0x048 */ float mSpinAxis;
    /* 0x04C */ float mFlipAxis;
    /* 0x050 */ int mBoardPressTimer;
    /* 0x060 */ t4Vector mStartJumpPos;
    /* 0x070 */ t4Vector mEndJumpPos;
    /* 0x080 */ int mTargetID;
    /* 0x084 */ int mWanderTime;
    /* 0x088 */ int mBadHeadingTime;
    /* 0x08C */ int GrabHistoryCounter[15];
    /* 0x0C8 */ int UberHistoryCounter[15];
    /* 0x104 */ int TweakHistoryCounter[15];
    /* 0x140 */ float mBlockTimer;
    /* 0x144 */ bool mShouldIBlock;
    /* 0x148 */ short mCruiseLogicID; // PSP 0xC6
    /* 0x14A */ char Unknown14A[0x6];
};

// The difficulty setting. The PS2 values aren't confirmed (the PSP enum has nine levels).
enum eBEDifficultyLevel {
    kDIFF_EASY1 = 0,
};

class cInput;
struct tCruiseCmd;
class cComputer;

// A cruise behaviour: fills in the rest of the cruise command (getCruiseCmd calls it last).
typedef void (cComputer::*tCruiseLogic)(tCruiseCmd& cmd);

// A computer-controlled rider; cComputerState is at 0xDF0. Only the members used by decompiled code are
// declared.
class cComputer : public cRiderHandler, public cComputerState {
public:
    // Cruise behaviours (PSP names).
    void followPathCruise(tCruiseCmd& cmd);
    void jumpSetupCruise(tCruiseCmd& cmd);
    void avoidTargetCruise(tCruiseCmd& cmd);
    void attackTargetCruise(tCruiseCmd& cmd);
    cComputer(bool isActor);
    ~cComputer();
    virtual void getControlCmd(tControlCmd& _cmd);
    virtual float scorePath(cAIPath* CurrentPath); // cRider slot 20 (PSP name)
    void writeToReplayFrame(cReplayFramePtr* data);
    void readFromReplayFrame(cReplayFramePtr* data);
    void setCruiseLogic(int logic)
    {
        cruiseLogic = mCruiseLogic[logic];
        mCruiseLogicID = logic;
    }
    void reInit();      // see docs/unnamed_symbols.md
    // Unnamed (devvy: calcTilt): how steeply a direction runs along the rider's slope, scaled by the accuracy.
    float calcTilt(const t4Vector* direction);
    bool checkForRail();      // see docs/unnamed_symbols.md
    float calculateDifficultyScore(bool IsEasy, bool IsMedium, bool IsHard);
    void Init();
    void getCruiseCmd(tCruiseCmd& cmd);
    void setIndividualRiderDifficulty(int CurrentRiderID, eBEDifficultyLevel DifficultyLevel);
    bool checkForPunching(bool& isPunchRight);
    bool checkForBlock();
    bool checkForJumpEvent(float& approachSpeed, bool& isPrewind, bool& toPipe, bool& toRail, bool& isSpin, bool& isFlip);
    void initRiderDifficulty();
    void setupRecklessCrouch(tCruiseCmd& cmd);
    void setupCrouch(tCruiseCmd& cmd);
    void updateRiderDifficulty();
    void setAttributeLevels();
    int updateRiderPathDifficulty(int RiderID, int Heat);
    void resetCounters();
    bool checkForReset();
    bool checkForBoardPress(bool& isReversed);
    bool checkForTargets(bool& isAttack);
    bool shouldRiderUber();
    bool checkForSpeedZone(float& zoneSpeed, bool& isInZone);
    bool shouldRiderTweak();
    bool shouldRiderGrab();
    bool isAboutToRail(float airTime) const { return mToRail && airTime < 1.0f; }
    // The grab for a jump with this much air time (an uber, a tweak or a plain grab), or -1 for none.
    int chooseGrabMain(float airTime);
    int chooseRandomUberGrab(float time);
    int chooseRandomTweakGrab(float airTime);
    int chooseRandomGrab(float airTime);
    bool shouldRiderWipeout();
    void setupPrewindState(bool isSpin, bool isFlip, bool toRail, bool toPipe);
    void getWipeoutCmd(tWipeoutCmd& cmd);
    void getPrewindCmd(tPrewindCmd& cmd);
    void getBoardPressCmd(tBoardPressCmd& cmd);
    t4Vector calculateTargetPos();
    // The stick value that turns towards the target.
    float calcTurn(const t4Vector& desiredPos);
    void getRailslideCmd(tRailslideCmd& cmd);
    void getSpinCmd(tSpinCmd& cmd);
    void getNaturalAirCmd(tNaturalAirCmd& cmd);
    void getGateCmd(tGateCmd& cmd);
    float setupWarp();
    void setupEndSpin(float airTime);
    bool checkForAttack(int oppID);
    int myOpponentIndex();
    cRider* getRival();
    void setInput(cInput* input) { Input = input; } // PSP name
    int getCurrentTarget() { return mTargetID; }    // PSP name
    bool isFarBehind();
    bool isFarAhead();

    static tCruiseLogic mCruiseLogic[];

    /* 0xF40 */ cInput* Input;
    /* 0xF44 */ tCruiseLogic cruiseLogic;
};

#endif /* AI_COMPUTER_H */
