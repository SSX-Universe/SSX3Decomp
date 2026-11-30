#include "common.h"
#include "bx/appman.h"
#include "eamath.h"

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

INCLUDE_ASM("bx/appman", func_00317308__7cAppManPFPv_vPv);
#ifdef SKIP_ASM
void cAppMan::func_00317308(void (*callback)(void* data), void* data)
{
    ExecutionMan->func_00317478(callback, data);
}
#endif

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

INCLUDE_ASM("bx/appman", func_00317478__13cExecutionManPFPv_vPv);
#ifdef SKIP_ASM
// Sets the callback that checkHalt runs, then halts.
void cExecutionMan::func_00317478(void (*callback)(void* data), void* data)
{
    HaltData = data;
    HaltCallback = callback;
    halt();
}
#endif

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

INCLUDE_ASM("bx/appman", timerFunction__13cExecutionMan);
#ifdef SKIP_ASM
void cExecutionMan::timerFunction()
{
    TheAppMan->timerFunction();
}
#endif

INCLUDE_ASM("bx/appman", getTheExecutionMan__13cExecutionMan);
#ifdef SKIP_ASM
cExecutionMan* cExecutionMan::getTheExecutionMan()
{
    return TheAppMan->ExecutionMan;
}
#endif

INCLUDE_ASM("bx/appman", startload__10cLoadTimerf);
#ifdef SKIP_ASM
void cLoadTimer::startload(float time)
{
    loadtime = time;
    loadpercent = 0.0f;
    target = 0.0f;
    offset = 0.0f;
    scale = 0.0f;
    decay = 0.0f;
}
#endif

INCLUDE_ASM("bx/appman", setnextpercent__10cLoadTimerf);
#ifdef SKIP_ASM
void cLoadTimer::setnextpercent(float percent)
{
    targettick = cAppMan::getAppMan()->getTick();
    lasttarget = target;
    target = percent;
    float duration = loadtime * (target - lasttarget) * 0.01f;
    decay = -1.5f / duration;
    offset = target;
    scale = loadpercent - target;
}
#endif

INCLUDE_ASM("bx/appman", update__10cLoadTimer);
#ifdef SKIP_ASM
// Eases loadpercent from where it was towards the target.
void cLoadTimer::update()
{
    float time = (cAppMan::getAppMan()->getTick() - targettick) * cAppMan::getAppMan()->TimerPeriod;
    loadpercent = offset + scale * EA::Math::fExp(time * decay);
}
#endif

INCLUDE_ASM("bx/appman", endload__10cLoadTimer);
#ifdef SKIP_ASM
void cLoadTimer::endload()
{
    offset = 100.0f;
    loadpercent = 100.0f;
    scale = 0.0f;
}
#endif

