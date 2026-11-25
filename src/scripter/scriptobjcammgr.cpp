#include "common.h"
#include "scripter/scriptobjcammgr.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "camera/camera.h"

INCLUDE_ASM("scripter/scriptobjcammgr", __23cScriptObjCameraManager);

INCLUDE_ASM("scripter/scriptobjcammgr", Update__23cScriptObjCameraManager);
#ifdef SKIP_ASM
// Moves the focus box to the view's camera and, if no player entity holds the manager, picks a camera.
void cScriptObjCameraManager::Update()
{
    if (IsInUse()) {
        mFocusBox = SSXApp->getGame()->getGameView(mViewIndex)->getPosition();
        if (GetPlayer() == 0) {
            SetupCameraObject(0, 0);
        }
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", func_00281160);

INCLUDE_ASM("scripter/scriptobjcammgr", func_00281168);

INCLUDE_ASM("scripter/scriptobjcammgr", func_00281170);

INCLUDE_ASM("scripter/scriptobjcammgr", func_00281190);

INCLUDE_ASM("scripter/scriptobjcammgr", func_002811E8);

INCLUDE_ASM("scripter/scriptobjcammgr", func_002812E0);

INCLUDE_ASM("scripter/scriptobjcammgr", func_00281370);

INCLUDE_ASM("scripter/scriptobjcammgr", func_00281400);

INCLUDE_ASM("scripter/scriptobjcammgr", func_002814F8);

INCLUDE_ASM("scripter/scriptobjcammgr", func_002816A0);

INCLUDE_ASM("scripter/scriptobjcammgr", func_00281A00);

INCLUDE_ASM("scripter/scriptobjcammgr", ResetScriptManagementVars__23cScriptObjCameraManager);
#ifdef SKIP_ASM
void cScriptObjCameraManager::ResetScriptManagementVars()
{
    for (int i = 0; i < 2; i++) {
        mAttachedCameraObject[i] = -1;
    }
    mMainCameraIndex = 0;
    mInTransition = false;
    mCutOnBeat = false;
    mBeatOccurred = true;
    mLastBeatTimeLeft = 1000000000.0f;
    t4Vector origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    origin.w = 1.0f;
    mFocusBox = origin;
    mUseFocusBox = false;
}
#endif

INCLUDE_ASM("scripter/scriptobjcammgr", SetupCameraObject__23cScriptObjCameraManagerii);

INCLUDE_ASM("scripter/scriptobjcammgr", func_00281C40);

INCLUDE_ASM("scripter/scriptobjcammgr", func_00281C68);

