// Out-of-line copies of the inlines in scriptobjcammgr.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/scriptentity_284890.
#include "common.h"
#include "scripter/scriptobjcammgr.h"

INCLUDE_ASM("inline/scriptobjcammgr_2848A0", _$_23cScriptObjCameraManager);
#ifdef SKIP_ASM
cScriptObjCameraManager::~cScriptObjCameraManager() {}
#endif

INCLUDE_ASM("inline/scriptobjcammgr_2848A0", GetViewIndex__23cScriptObjCameraManager);
#ifdef SKIP_ASM
int cScriptObjCameraManager::GetViewIndex()
{
    return mViewIndex;
}
#endif
