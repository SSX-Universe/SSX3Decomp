#include "common.h"
#include "bx/memman.h"
#include "realmem.h"
#include "wscript/wscriptman.h"
#include "luno/lunotable.h"
#include "wscript/wscripttask.h"
#include "wscript/wscriptprocess.h"
#include "replay/frameptr.h"
#include "world/world.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("wscript/wscripttask", __12cWScriptTask);
#ifdef SKIP_ASM
cWScriptTask::cWScriptTask()
{
    MEM_fill(TaskScriptCode, 0, sizeof(TaskScriptCode));
    Process = 0;
    TaskId = 0;
    State = kTaskState_Init;
}
#endif

INCLUDE_ASM("wscript/wscripttask", initTask__12cWScriptTaskP15cWScriptProcessP16tWScriptTaskData);
#ifdef SKIP_ASM
// Looks up the task's and its events' script code in the process.
void cWScriptTask::initTask(cWScriptProcess* process, tWScriptTaskData* data)
{
    Process = process;
    TaskId = data->TaskId;
    for (int i = 0; i < 3; i++) {
        TaskScriptCode[i] = Process->getScriptCode(data->TaskScriptId[i]);
    }
    for (int i = 0; i < 10; i++) {
        EventScriptCode[i] = Process->getScriptCode(data->EventScriptId[i]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", update__12cWScriptTask);
#ifdef SKIP_ASM
// A started task moves to update; an updating task runs its update script.
void cWScriptTask::update()
{
    switch (State) {
    case kTaskState_Init:
        break;
    case kTaskState_Start:
        State = kTaskState_Update;
        taskUpdate();
        break;
    case kTaskState_Update:
        taskUpdate();
        break;
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", dispatchTaskEvent__12cWScriptTaskRC13tWScriptEvent);
#ifdef SKIP_ASM
// While the task updates, the low half of the event ID picks the handler, as in cWScriptProcess.
void cWScriptTask::dispatchTaskEvent(const tWScriptEvent& event)
{
    if (State == kTaskState_Update) {
        switch (event.EventId & 0xFFFF) {
        case 0:
            eventOnCollide();
            break;
        case 1:
            eventOnJump();
            break;
        case 2:
            eventOnLand();
            break;
        case 3:
            Process->Manager->TrickDef = &event.Trick;
            eventOnTrick();
            Process->Manager->TrickDef = 0;
            break;
        case 4:
            eventOnWipeout();
            break;
        case 5:
            eventOnReset();
            break;
        case 6:
            eventOnCollect();
            break;
        case 7:
            eventOnEvent1();
            break;
        case 8:
            eventOnEvent2();
            break;
        case 9:
            eventOnEvent3();
            break;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnCollide__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnCollide()
{
    if (EventScriptCode[0] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[0]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnJump__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnJump()
{
    if (EventScriptCode[1] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[1]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnLand__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnLand()
{
    if (EventScriptCode[2] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[2]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnTrick__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnTrick()
{
    if (EventScriptCode[3] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[3]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnWipeout__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnWipeout()
{
    if (EventScriptCode[4] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[4]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnReset__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnReset()
{
    if (EventScriptCode[5] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[5]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnCollect__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnCollect()
{
    if (EventScriptCode[6] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[6]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnEvent1__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnEvent1()
{
    if (EventScriptCode[7] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[7]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnEvent2__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnEvent2()
{
    if (EventScriptCode[8] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[8]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", eventOnEvent3__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnEvent3()
{
    if (EventScriptCode[9] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[9]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", taskStart__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::taskStart()
{
    if (State != kTaskState_Start) {
        State = kTaskState_Start;
        if (TaskScriptCode[0] != 0) {
            Process->Manager->runScriptCode(this, TaskScriptCode[0]);
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", taskUpdate__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::taskUpdate()
{
    if (TaskScriptCode[1] != 0) {
        Process->Manager->runScriptCode(this, TaskScriptCode[1]);
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", taskEnd__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::taskEnd()
{
    if (State != kTaskState_End) {
        State = kTaskState_End;
        if (TaskScriptCode[2] != 0) {
            Process->Manager->runScriptCode(this, TaskScriptCode[2]);
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscripttask", writeToReplayFrame__12cWScriptTaskP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWScriptTask::writeToReplayFrame(cReplayFramePtr* frame)
{
    const cWScriptTaskState* state = this;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cWScriptTaskState));
}
#endif

INCLUDE_ASM("wscript/wscripttask", readFromReplayFrame__12cWScriptTaskP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWScriptTask::readFromReplayFrame(cReplayFramePtr* frame)
{
    cWScriptTaskState* state = this;
    frame->read(reinterpret_cast<char*>(state), sizeof(cWScriptTaskState));
}
#endif

INCLUDE_RODATA("wscript/wscripttask", _vt$12cWScriptTask);

INCLUDE_RODATA("wscript/wscripttask", _vt$15cWScriptProcess);

INCLUDE_RODATA("wscript/wscripttask", _vt$11cWScriptMan);

