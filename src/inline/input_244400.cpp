// Out-of-line copies of the inlines in input.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cGenericStreamPause.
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

INCLUDE_ASM("inline/input_244400", setPad__6cInputP9cInputPad);
#ifdef SKIP_ASM
void cInput::setPad(cInputPad* pad)
{
    Pad = pad;
}
#endif

INCLUDE_ASM("inline/input_244400", setMap__6cInputP9cInputMap);
#ifdef SKIP_ASM
void cInput::setMap(cInputMap* map)
{
    Map = map;
}
#endif
