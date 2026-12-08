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

INCLUDE_ASM("_Unknown/cGMMPSlopeHandler", _$_17cGMMPSlopeHandler);
#ifdef SKIP_ASM
cGMMPSlopeHandler::~cGMMPSlopeHandler() {}
#endif

INCLUDE_ASM("_Unknown/cGMMPSlopeHandler", writeToReplayFrame__17cGMMPSlopeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMMPSlopeHandler::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("_Unknown/cGMMPSlopeHandler", readFromReplayFrame__17cGMMPSlopeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMMPSlopeHandler::readFromReplayFrame(cReplayFramePtr* frame)
{
}
#endif
