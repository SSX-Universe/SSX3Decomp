#include "common.h"
#include "be/be.h"
#include "camera/cameraalgorithms.h"
#include "be/beintoption.h"
#include "be/beintnewrace.h"
#include "be/beintnetwork.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"
#include "bx/memman.h"
#include "bx/bxutil.h"
#include "filesys.h"
#include <string.h>
#include "eamath.h"
#include "ai/rider.h"
#include "path/pathsys.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "sound/musicsys.h"
#include "ui/uistate.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "visualfx/cutscenetransitionman.h"
#include "visualfx/transitionman.h"
#include "visualfx/transitions.h"
#include "scripter/scriptobjgs.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptobjtransition.h"
#include "realmem.h"
#include <stdio.h>
#include "asyncfile.h"
#include "inseq/scriptplayermain.h"
#include "main/sectionman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "scripter/ssxscriptengine.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/computer.h"
#include "ai/player.h"
#include "input/input.h"
#include "input/inputpad.h"
#include "main/bxloadindicator.h"
#include "scripter/scriptentity.h"
#include "inseq/inseq.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "object/instancenode.h"
#include "intersect/bxnash.h"
#include "visualfx/renderstateman.h"


INCLUDE_ASM("scripter/scriptobjgs", __12cScriptObjGS);
#ifdef SKIP_ASM
// Emitted here, where cSSXScriptEngine's mObjectGameState member is constructed.
cScriptObjGS::cScriptObjGS() : cScriptObject(4)
{
}
#endif

INCLUDE_ASM("scripter/scriptobjgs", OnEndObjectUse__12cScriptObjGSi);
#ifdef SKIP_ASM
void cScriptObjGS::OnEndObjectUse(int playerID)
{
    cScriptObject::OnEndObjectUse(playerID);
}
#endif

INCLUDE_ASM("scripter/scriptobjgs", IsMatchingEntity__12cScriptObjGSP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// Only script entities of type 6 drive the game state.
bool cScriptObjGS::IsMatchingEntity(cScriptPlayerEntity* pEntity, int type)
{
    return type == 6;
}
#endif

INCLUDE_ASM("scripter/scriptobjgs", OnInSeqKeyEvent__12cScriptObjGSP19cScriptPlayerEntityifi);
#ifdef SKIP_ASM
void cScriptObjGS::OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float currFrame, int eventBits)
{
    tSSXFrameGameStateManager frame;
    GetSSXGameStateManagerFrame(pEntity, &frame);
}
#endif
