#include "common.h"
#include "bx/appman.h"

INCLUDE_ASM("bx/appman", __7cAppMan);
#ifdef SKIP_ASM
cAppMan::cAppMan()
{
    MaxUpdateSteps = 12;
    GameRate = 1.0f;
    FrameRateDamp = 0.9f;
    mLock30Fps = false;
    ActiveModule = 0;
    LoadingModule = 0;
    Tick = 0;
    TimerTick = 0;
    FracTick = 0.0f;
    FrameRate = 0.0f;
    AIUpdatesPerRender = 0;
    TheAppMan = this;
}
#endif

INCLUDE_ASM("bx/appman", _$_7cAppMan);
#ifdef SKIP_ASM
cAppMan::~cAppMan()
{
    TheAppMan = 0;
}
#endif

INCLUDE_ASM("bx/appman", run__7cAppManP13cExecutionManiPPc);

INCLUDE_ASM("bx/appman", setNextModule__7cAppManP10cAppModule);
#ifdef SKIP_ASM
void cAppMan::setNextModule(cAppModule* module)
{
    LoadingModule = module;
}
#endif

INCLUDE_ASM("bx/appman", mainLoop__7cAppMan);

INCLUDE_ASM("bx/appman", func_00317308);

INCLUDE_ASM("bx/appman", checkHalt__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::checkHalt()
{
    ExecutionMan->checkHalt(true);
}
#endif

INCLUDE_ASM("bx/appman", timerFunction__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::timerFunction()
{
    TimerTick++;
    int lastTick = static_cast<int>(FracTick);
    FracTick += GameRate;
    int ticks = static_cast<int>(FracTick) - lastTick;
    FracTick -= ticks;
    while (ticks--) {
        timerCallback();
    }
    ExecutionMan->wakeup();
}
#endif

INCLUDE_ASM("bx/appman", loadexecpurge__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::loadexecpurge()
{
    ExecutionMan->purge();
    delete ExecutionMan;
}
#endif

INCLUDE_ASM("bx/appman", __13cExecutionMan);
#ifdef SKIP_ASM
cExecutionMan::cExecutionMan()
{
    HaltCallback = 0;
    HaltData = 0;
}
#endif

INCLUDE_ASM("bx/appman", func_00317478);

INCLUDE_ASM("bx/appman", checkHalt__13cExecutionManb);
#ifdef SKIP_ASM
void cExecutionMan::checkHalt(bool signal)
{
    if (HaltCallback != 0) {
        HaltCallback(HaltData);
        if (signal) {
            signalHalt();
        }
    }
}
#endif

INCLUDE_ASM("bx/appman", func_00317500);

INCLUDE_ASM("bx/appman", getTheExecutionMan__13cExecutionMan);
#ifdef SKIP_ASM
cExecutionMan* cExecutionMan::getTheExecutionMan()
{
    return TheAppMan->ExecutionMan;
}
#endif

INCLUDE_ASM("bx/appman", func_00317530);

INCLUDE_ASM("bx/appman", func_00317550);

INCLUDE_ASM("bx/appman", func_003175A0);

INCLUDE_ASM("bx/appman", func_00317600);

