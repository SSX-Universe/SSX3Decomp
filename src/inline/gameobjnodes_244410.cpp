// Out-of-line copies of the inlines in gameobjnodes.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/input_244400.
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

INCLUDE_ASM("inline/gameobjnodes_244410", _$_21cVisualEffectsObjNode);
#ifdef SKIP_ASM
cVisualEffectsObjNode::~cVisualEffectsObjNode()
{
    delete VisualEffectsMan;
}
#endif

INCLUDE_ASM("inline/gameobjnodes_244410", update__21cVisualEffectsObjNode);
#ifdef SKIP_ASM
void cVisualEffectsObjNode::update()
{
    VisualEffectsMan->update();
}
#endif

INCLUDE_ASM("inline/gameobjnodes_244410", render__21cVisualEffectsObjNode);
#ifdef SKIP_ASM
void cVisualEffectsObjNode::render()
{
    VisualEffectsMan->render();
}
#endif
