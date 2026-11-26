#ifndef WSCRIPT_WSCRIPTTASK_H
#define WSCRIPT_WSCRIPTTASK_H

#include "common.h"

class cWScriptProcess;

// The part of a task's state that is saved into replays. Size 0x4.
class cWScriptTaskState {
public:
    /* 0x0 */ int State; // tTaskState
};

// One task of a world-script process. Size 0x44 (PSP layout).
class cWScriptTask : public cWScriptTaskState {
public:
    unsigned int getTaskId() const { return TaskId; }

    /* 0x04 */ unsigned int TaskId;
    /* 0x08 */ const char* TaskScriptCode[3];
    /* 0x14 */ const char* EventScriptCode[10];
    /* 0x3C */ cWScriptProcess* Process;
    /* 0x40 */ char Unknown40[0x4];
};

#endif /* WSCRIPT_WSCRIPTTASK_H */
