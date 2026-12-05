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

INCLUDE_ASM("_Unknown/func_00244530", riderCheckpointHit__16cGameModeHandlerii);
#ifdef SKIP_ASM
bool cGameModeHandler::riderCheckpointHit(int aiIndex, int checkpoint)
{
    return true;
}
#endif
