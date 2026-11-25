#ifndef SCRIPTER_SCRIPTOBJCAMMGR_H
#define SCRIPTER_SCRIPTOBJCAMMGR_H

#include "common.h"
#include "vector.h"
#include "scripter/scriptobj.h"
#include "scripter/scriptentity.h"

// Drives a view's script cameras. Only the members used by decompiled code are declared (PS2 offsets).
class cScriptObjCameraManager : public cScriptObject, public cScriptEntity {
public:
    cScriptObjCameraManager();
    virtual ~cScriptObjCameraManager();
    void Update();
    void SetViewIndex(int viewIndex);
    void SetupCameraObject(int trackIndex, int subType);

    /* 0x01C */ char Unknown1C[0xDC];
    /* 0x0F8 */ int mViewIndex;
    /* 0x100 */ t4Vector mFocusBox; // cFocusBox in the PSP build: the position the cameras look at
};

#endif /* SCRIPTER_SCRIPTOBJCAMMGR_H */
