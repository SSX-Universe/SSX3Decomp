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

INCLUDE_ASM("_Unknown/func_00244888", func_00244888__5cGame);
#ifdef SKIP_ASM
bool cGame::func_00244888()
{
    ViewMan->updateStreamFocus();
    if (IsStreamPaused) {
        return false;
    }
    if (!ViewMan->isStreamReady()) {
        IsStreamPaused = 1;
        m_bFlushStreamer = 1;
        return false;
    }
    return true;
}
#endif
