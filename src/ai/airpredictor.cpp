#include "common.h"
#include "ai/airpredictor.h"
#include "replay/frameptr.h"

INCLUDE_ASM("ai/airpredictor", __13cAirPredictor);
#ifdef SKIP_ASM
cAirPredictor::cAirPredictor()
{
    GuessLandPatchRID.m_ID = 0xFFFFFFFF;
    reset();
}
#endif

INCLUDE_ASM("ai/airpredictor", _$_13cAirPredictor);
#ifdef SKIP_ASM
cAirPredictor::~cAirPredictor()
{
}
#endif

INCLUDE_ASM("ai/airpredictor", reset__13cAirPredictor);
#ifdef SKIP_ASM
// Clears the prediction: no landing found yet and no air time.
void cAirPredictor::reset()
{
    SimState = 0;
    CurAirTime = 0.0f;
    TotalAirTime = 0.0f;
    ApexTime = 0.0f;
    PrevTickTime = 0.0f;
    GuessLandNormal = t4Vector::ZAxis;
    GuessLandVelocity = t4Vector::Zero;
    GuessLandSurface = -1;
    GuessLandPatchRID.m_ID = 0xFFFFFFFF; // invalid; tResourceID::Invalid() shares the -1 above and differs
    GuessLandPatchUV = t2Vector::Zero;
}
#endif

INCLUDE_ASM("ai/airpredictor", simStep__13cAirPredictor);

INCLUDE_ASM("ai/airpredictor", startLaunchIntoAir__13cAirPredictorRC8t4VectorT1f);
#ifdef SKIP_ASM
void cAirPredictor::startLaunchIntoAir(const t4Vector& launchPos, const t4Vector& launchVel, float terminalVel)
{
    reset();
    TerminalVel = terminalVel;
    initLaunch(launchPos, launchVel);
}
#endif

INCLUDE_ASM("ai/airpredictor", initLaunch__13cAirPredictorRC8t4VectorT1);
#ifdef SKIP_ASM
void cAirPredictor::initLaunch(const t4Vector& launchPos, const t4Vector& launchVel)
{
    SimState = 0;
    PrevTickPos = launchPos;
    PrevTickVel = launchVel;
    CurSimPos = launchPos;
    CurSimVel = launchVel;
    TotalAirTime = CurAirTime;
}
#endif

INCLUDE_ASM("ai/airpredictor", updateFlightPath__13cAirPredictorfR8t4VectorT2);

INCLUDE_ASM("ai/airpredictor", land__13cAirPredictorRC8t4VectorT1);

INCLUDE_ASM("ai/airpredictor", simOneTick__13cAirPredictorRC8t4VectorT1R8t4VectorT3);

INCLUDE_ASM("ai/airpredictor", func_00113A98__Fv);
#ifdef SKIP_ASM
void func_00113A98() {}
#endif

INCLUDE_ASM("ai/airpredictor", writeToReplayFrame__13cAirPredictorP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAirPredictor::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<char*>(this), sizeof(cAirPredictor));
}
#endif

INCLUDE_ASM("ai/airpredictor", readFromReplayFrame__13cAirPredictorP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAirPredictor::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(this), sizeof(cAirPredictor));
}
#endif
