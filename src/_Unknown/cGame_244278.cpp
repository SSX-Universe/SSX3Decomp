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

INCLUDE_ASM("_Unknown/cGame_244278", getCurrentState__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getPreviousState__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getCurrentStateInstance__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getNash__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getWorld__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getDebugFont__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getMenuSys__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getAI__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getUI__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getReplay__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getFXLoader__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getSurfPropCache__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getWorldSound__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getAIVisualEffectsObjNode__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getVisualEffectsObjNode__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getCutSceneTransitionman__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getFlagManager__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getSnowFall__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getPlaybackMan__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getSectionMan__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getInputSync__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getSkyBox__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getCrowdMan2d__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getCrowdMan3d__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getMultiParticleMan__C5cGame);
#ifdef SKIP_ASM
cMultiParticleMan* cGame::getMultiParticleMan() const
{
    return MultiParticleMan;
}
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getInstanceMan__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getOcclusionMan__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getWorldLightMan__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getLoadIndicator__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getControllerUnplugged__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getViewMan__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getGameView__5cGameUi);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getNumGameView__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getCurrentRenderView__5cGame);
#ifdef SKIP_ASM
cCamera* cGame::getCurrentRenderView()
{
    return ViewMan->getCurrentView();
}
#endif

INCLUDE_ASM("_Unknown/cGame_244278", getCurrentRenderViewNum__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif
