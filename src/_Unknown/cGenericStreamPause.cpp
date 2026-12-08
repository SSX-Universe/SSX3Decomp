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

INCLUDE_ASM("_Unknown/cGenericStreamPause", _$_19cGenericStreamPause);
#ifdef SKIP_ASM
// cStreamPause::construct makes the only one (vtable 0x0047D0E8; the base's is 0x0047DB28).
cGenericStreamPause::~cGenericStreamPause()
{
}
#endif

INCLUDE_ASM("_Unknown/cGenericStreamPause", StreamFocusRender__19cGenericStreamPauseb);
#ifdef SKIP_ASM
bool cGenericStreamPause::StreamFocusRender(bool render)
{
    return render;
}
#endif

INCLUDE_ASM("_Unknown/cGenericStreamPause", Flush__19cGenericStreamPause);
#ifdef SKIP_ASM
bool cGenericStreamPause::Flush()
{
    return true;
}
#endif
