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

INCLUDE_ASM("_Unknown/cAIVisualEffectsObjNode", _$_23cAIVisualEffectsObjNode);
#ifdef SKIP_ASM
cAIVisualEffectsObjNode::~cAIVisualEffectsObjNode()
{
    delete AIVisualEffectsMan;
}
#endif

INCLUDE_ASM("_Unknown/cAIVisualEffectsObjNode", update__23cAIVisualEffectsObjNode);
#ifdef SKIP_ASM
void cAIVisualEffectsObjNode::update()
{
    AIVisualEffectsMan->update();
}
#endif

INCLUDE_ASM("_Unknown/cAIVisualEffectsObjNode", render__23cAIVisualEffectsObjNode);
#ifdef SKIP_ASM
void cAIVisualEffectsObjNode::render()
{
    AIVisualEffectsMan->render();
}
#endif
