#ifndef SCRIPTER_SCRIPTOBJEVENT_H
#define SCRIPTER_SCRIPTOBJEVENT_H

#include "common.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptobj.h"

// The script object that runs scripted events (aborting world scripts, sounds). Size 0xF8 in the PSP build,
// where its own members start at 0x1C. Only what decompiled code uses is declared.
class cScriptObjEvent : public cScriptEntity, public cScriptObject {
public:
    cScriptObjEvent();
    virtual ~cScriptObjEvent();
};

#endif /* SCRIPTER_SCRIPTOBJEVENT_H */
