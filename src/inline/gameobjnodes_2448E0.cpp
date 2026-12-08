// Out-of-line copies of the inlines in gameobjnodes.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/game_244888.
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

INCLUDE_ASM("inline/gameobjnodes_2448E0", _$_23cAIVisualEffectsObjNode);
#ifdef SKIP_ASM
cAIVisualEffectsObjNode::~cAIVisualEffectsObjNode()
{
    delete AIVisualEffectsMan;
}
#endif

INCLUDE_ASM("inline/gameobjnodes_2448E0", update__23cAIVisualEffectsObjNode);
#ifdef SKIP_ASM
void cAIVisualEffectsObjNode::update()
{
    AIVisualEffectsMan->update();
}
#endif

INCLUDE_ASM("inline/gameobjnodes_2448E0", render__23cAIVisualEffectsObjNode);
#ifdef SKIP_ASM
void cAIVisualEffectsObjNode::render()
{
    AIVisualEffectsMan->render();
}
#endif

INCLUDE_ASM("inline/gameobjnodes_2448E0", _$_16cSSXStatsObjNode);
#ifdef SKIP_ASM
cSSXStatsObjNode::~cSSXStatsObjNode()
{
    delete SSXStatsMan;
}
#endif

INCLUDE_ASM("inline/gameobjnodes_2448E0", update__16cSSXStatsObjNode);
#ifdef SKIP_ASM
void cSSXStatsObjNode::update()
{
    SSXStatsMan->update();
}
#endif

INCLUDE_ASM("inline/gameobjnodes_2448E0", render__16cSSXStatsObjNode);
#ifdef SKIP_ASM
void cSSXStatsObjNode::render()
{
    SSXStatsMan->render();
}
#endif
