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

INCLUDE_ASM("_Unknown/cSSXStatsObjNode", _$_16cSSXStatsObjNode);
#ifdef SKIP_ASM
cSSXStatsObjNode::~cSSXStatsObjNode()
{
    delete SSXStatsMan;
}
#endif

INCLUDE_ASM("_Unknown/cSSXStatsObjNode", update__16cSSXStatsObjNode);
#ifdef SKIP_ASM
void cSSXStatsObjNode::update()
{
    SSXStatsMan->update();
}
#endif

INCLUDE_ASM("_Unknown/cSSXStatsObjNode", render__16cSSXStatsObjNode);
#ifdef SKIP_ASM
void cSSXStatsObjNode::render()
{
    SSXStatsMan->render();
}
#endif
