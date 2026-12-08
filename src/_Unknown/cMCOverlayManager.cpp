#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "memcard.h"
#pragma implementation "gamemodeman.h"
#endif
#include "common.h"
#include "network/gamecomm.h"
#include "main/gamemodeman.h"
#include "visualfx/aivisualeffectsman.h"
#include "object/objnode.h"
#include "main/game.h"
#include "util/ssxstatsman.h"
#include "main/memcard.h"
#include "util/bxustr.h"
#include "input/input.h"
#include "visualfx/visualeffectsman.h"
#include "main/gameobjnodes.h"
#include "main/streampause.h"

INCLUDE_ASM("_Unknown/cMCOverlayManager", getMemCard__C17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", GetState__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", isInSaveOperation__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", isInDeleteOperation__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", isInLoadOperation__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", func_00244790__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", func_002447B0__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", func_002447C0__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", forceCardStatusAck__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", func_002447D8__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", setNewFileName__17cMCOverlayManagerPCUs);
#ifdef SKIP_ASM
void cMCOverlayManager::setNewFileName(const unsigned short* name)
{
    strcpy(mNewFileName, name);
}
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", setNewFileName__17cMCOverlayManagerPCc);
#ifdef SKIP_ASM
void cMCOverlayManager::setNewFileName(const char* name)
{
    strcpy(mNewFileName, name);
}
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", getNewFileName__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", PollForFullCard__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", func_00244840__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", func_00244848__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", func_00244850__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", func_00244858__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", CallbackMemcard__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::CallbackMemcard()
{
}
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", CallbackFalse__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::CallbackFalse()
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", CallbackTrue__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::CallbackTrue()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cMCOverlayManager", Callbackpdate__17cMCOverlayManageri);
#ifdef SKIP_ASM
bool cMCOverlayManager::Callbackpdate(int)
{
    return false;
}
#endif
