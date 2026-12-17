#ifndef AI_AIRPREDICTOR_H
#define AI_AIRPREDICTOR_H

#include "common.h"
#include "vector.h"
#include "wscript/wscriptman.h"

// Predicts a rider's flight and landing. Size 0xB0. Only the members used by decompiled code are declared.
class cReplayFramePtr;

class cAirPredictor {
public:
    // The flight simulation's state (PSP names and values; July 17 asserts "SimState == kSS_Sim || SimState ==
    // kSS_SimCheckObjects").
    enum eSimState {
        kSS_Sim = 0,
        kSS_SimDone = 1,
        kSS_SimCheckObjects = 2,
        kSS_SimCheckObjectsDone = 3,
    };

    cAirPredictor();
    ~cAirPredictor();
    void reset();
    void startLaunchIntoAir(const t4Vector& launchPos, const t4Vector& launchVel, float terminalVel);
    void initLaunch(const t4Vector& launchPos, const t4Vector& launchVel);
    void updateFlightPath(float dt, t4Vector& airPos, t4Vector& airVel);
    void land(const t4Vector& landPos, const t4Vector& landVel);
    // Advances a position and velocity by one 60th of a second; returns the new speed.
    float simOneTick(const t4Vector& curPos, const t4Vector& curVel, t4Vector& nextPos, t4Vector& nextVel);
    void simStep();
    void debugRender(); // PSP name; empty in retail
    void writeToReplayFrame(cReplayFramePtr* data);
    void readFromReplayFrame(cReplayFramePtr* data);
    bool isSimDone() const { return SimState == kSS_SimDone || SimState == kSS_SimCheckObjectsDone; }
    float getAirTimeLeft() const { return TotalAirTime - CurAirTime; }
    float getCurrentAirTime() const { return CurAirTime; } // PSP name
    const t4Vector& getLandNormal() const { return GuessLandNormal; }
    const t4Vector& getLandVelocity() const { return GuessLandVelocity; }

    /* 0x00 */ t4Vector GuessLandPosition;
    /* 0x10 */ t4Vector GuessLandVelocity;
    /* 0x20 */ t4Vector GuessLandNormal;
    /* 0x30 */ tResourceID GuessLandPatchRID;
    /* 0x34 */ t2Vector GuessLandPatchUV;
    /* 0x3C */ char Unknown3C[0x4];
    /* 0x40 */ t4Vector ApexPos; // PSP getApexPos
    /* 0x50 */ t4Vector CurSimPos;
    /* 0x60 */ t4Vector CurSimVel;
    /* 0x70 */ t4Vector PrevTickPos;
    /* 0x80 */ t4Vector PrevTickVel;
    /* 0x90 */ int GuessLandSurface;
    /* 0x94 */ short SurfaceFlags;
    /* 0x98 */ float TotalAirTime;
    /* 0x9C */ float ApexTime;
    /* 0xA0 */ float CurAirTime;
    /* 0xA4 */ float PrevTickTime;
    /* 0xA8 */ float TerminalVel;
    /* 0xAC */ int SimState;
};

#endif /* AI_AIRPREDICTOR_H */
