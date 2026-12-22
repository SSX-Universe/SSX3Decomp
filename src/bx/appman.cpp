#include "common.h"
#include "bx/appman.h"
#include "eamath.h"
#include "bx/appmodule.h"
#include "synctask.h"

int betweenModules(int, int);
void func_00319D10();

#ifdef SKIP_ASM
cAppMan* cAppMan::TheAppMan; // a gp-addressed common
#endif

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
    cAppMan::TheAppMan = this;
}
#endif

INCLUDE_ASM("bx/appman", _$_7cAppMan);
#ifdef SKIP_ASM
cAppMan::~cAppMan()
{
    cAppMan::TheAppMan = 0;
}
#endif

INCLUDE_ASM("bx/appman", run__7cAppManP13cExecutionManiPPc);
#ifdef SKIP_ASM
// Starts the execution manager at 60 Hz, initialises the application, loads the first module (pumping the sync
// tasks until it is loaded), runs it, then shuts everything down.
int cAppMan::run(cExecutionMan* ex, int ac, char** av)
{
    TimerHz = 60;
    TimerPeriod = 1.0f / 60.0f;
    ExecutionMan = ex;
    ex->init(TimerHz);
    init(ac, av);
    ExecutionMan->load(LoadingModule);
    while (!ExecutionMan->isLoadDone()) {
        ExecutionMan->prepause();
        SYNCTASK_run(0);
        ExecutionMan->postpause();
        ExecutionMan->wait();
        checkHalt();
    }
    ActiveModule = LoadingModule;
    LoadingModule = 0;
    ActiveModule->gainFocus();
    LoadState = kLoadIdle;
    mainLoop();
    purge();
    ExecutionMan->purge();
    delete ExecutionMan;
    return 0;
}
#endif

INCLUDE_ASM("bx/appman", setNextModule__7cAppManP10cAppModule);
#ifdef SKIP_ASM
void cAppMan::setNextModule(cAppModule* next)
{
    LoadingModule = next;
}
#endif

INCLUDE_ASM("bx/appman", mainLoop__7cAppMan);
#ifdef SKIP_ASM
// Runs the active module until it asks to quit: pumps the sync tasks, steps the module-load state machine,
// runs up to MaxUpdateSteps updates per frame (one per timer tick that is due), then renders, keeping a
// damped frame rate, or sleeps until the next tick.
void cAppMan::mainLoop()
{
    int updates = 0;
    flush();
    while (true) {
        ExecutionMan->prepause();
        SYNCTASK_run(0);
        ExecutionMan->postpause();
        switch (LoadState) {
        case kLoadActive:
            if (ExecutionMan->isLoadDone()) {
                LoadState = kLoadFinished;
                LoadTimer.endload();
            } else {
                LoadTimer.update();
            }
            break;
        case kLoadFinished:
            if (ActiveModule->loseFocus()) {
                checkHalt();
                ActiveModule->purge();
                checkHalt();
                delete ActiveModule;
                betweenModules(1, 1);
                func_00319D10();
                updates = 0;
                ActiveModule = LoadingModule;
                LoadingModule = 0;
                ActiveModule->gainFocus();
                checkHalt();
                flush();
                FrameRate = 0.0f;
                LoadState = kLoadIdle;
            }
            break;
        case kLoadEnd:
            if (ActiveModule->loseFocus()) {
                checkHalt();
                ActiveModule->purge();
                checkHalt();
                delete ActiveModule;
                ActiveModule = 0;
                return;
            }
            break;
        case kLoadIdle:
            if (LoadingModule) {
                LoadTimer.startload(10.0f);
                ExecutionMan->load(LoadingModule);
                LoadState = kLoadActive;
            }
            break;
        }
        while (preUpdate()) {
            updates++;
            checkHalt();
            if (updates > MaxUpdateSteps) {
                updates += flush();
                break;
            }
            Tick++;
            ActiveModule->update();
            checkHalt();
        }
        if ((mLock30Fps == 1 && updates >= 2 && ActiveModule->render())
            || (!mLock30Fps && updates != 0 && ActiveModule->render())) {
            checkHalt();
            if (FrameRate > 0.0f) {
                FrameRate = (1.0f - FrameRateDamp) * GameRate * TimerHz / updates + FrameRateDamp * FrameRate;
            } else {
                FrameRate = GameRate * TimerHz / updates;
            }
            updates = 0;
        } else {
            ExecutionMan->wait();
            checkHalt();
        }
    }
}
#endif

INCLUDE_ASM("bx/appman", halt__7cAppManPFPv_vPv);
#ifdef SKIP_ASM
void cAppMan::halt(void (*callback)(void* data), void* data)
{
    ExecutionMan->halt(callback, data);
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

INCLUDE_ASM("bx/appman", halt__13cExecutionManPFPv_vPv);
#ifdef SKIP_ASM
// Sets the callback that checkHalt runs, then halts.
void cExecutionMan::halt(void (*callback)(void* data), void* data)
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
    cAppMan::TheAppMan->timerFunction();
}
#endif

INCLUDE_ASM("bx/appman", getTheExecutionMan__13cExecutionMan);
#ifdef SKIP_ASM
cExecutionMan* cExecutionMan::getTheExecutionMan()
{
    return cAppMan::TheAppMan->ExecutionMan;
}
#endif

INCLUDE_ASM("bx/appman", startload__10cLoadTimerf);
#ifdef SKIP_ASM
void cLoadTimer::startload(float estimate)
{
    loadtime = estimate;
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

