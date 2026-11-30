#include "common.h"
#include "fe/fereal.h"
#include "animation/animdatabase.h"
#include "animation/gameanimmap.h"
#include "bx/memman.h"
#include "fe/feflowstate.h"
#include "movie/movieplayer.h"
#include "filesys.h"

INCLUDE_ASM("fe/fereal", func_001A1D50);

INCLUDE_ASM("fe/fereal", func_001A1DC0);

INCLUDE_ASM("fe/fereal", cRealFE_load);

INCLUDE_ASM("fe/fereal", loseFocus__7cRealFE);
#ifdef SKIP_ASM
// Once the fade is done, drops the movie player and the front end's flow state.
int cRealFE::loseFocus()
{
    if (!cFadeScreen::loseFocus()) {
        return 0;
    }
    if (mpMoviePlayer) {
        delete mpMoviePlayer;
        mpMoviePlayer = 0;
    }
    mMovieSkippable = false;
    D_004A19CC = 0;
    mWaitRenderNum = 0;
    gFlowState.purge();
    return 1;
}
#endif

INCLUDE_ASM("fe/fereal", func_001A2190);

INCLUDE_ASM("fe/fereal", func_001A2208);

INCLUDE_ASM("fe/fereal", func_001A27A0);

INCLUDE_ASM("fe/fereal", func_001A2B00__7cRealFE);
#ifdef SKIP_ASM
// Small data (unnamed; see docs/unnamed_symbols.md).
extern const char* D_004A19C0[1];

void cRealFE::func_001A2B00()
{
    int handle;
    FILESYS_addbigsync("data/char/anm.big", 0, 100, &handle);
    for (int i = 0; i < 1; i++) {
        cAdfDataSource* source = new ("AdfDataSourceFE", 0, 0) cAdfDataSource(D_004A19C0[i]);
        cAnimDataBase::TheAnimDataBase->DataSources[static_cast<unsigned char>(i)] = source;
        cGameAnimMap::TheGameAnimMap->func_00314F30(i, source);
    }
    cGameAnimMap::TheGameAnimMap->func_003150B0();
    FILESYS_delbigsync(handle, 100);
}
#endif

INCLUDE_ASM("fe/fereal", purgeCharAnimations__7cRealFE);
#ifdef SKIP_ASM
// Takes the animation sources loaded by func_001A2B00 out of the game's map and the database again.
void cRealFE::purgeCharAnimations()
{
    for (int i = 0; i < 1; i++) {
        cAdfDataSource* source = cAnimDataBase::TheAnimDataBase->DataSources[static_cast<unsigned char>(i)];
        if (source != 0) {
            cGameAnimMap::TheGameAnimMap->remSource(source);
            cAnimDataBase::TheAnimDataBase->DataSources[static_cast<unsigned char>(i)] = 0;
            cAnimDataBase::TheAnimDataBase->purgeChanCache();
            delete source;
        }
    }
}
#endif

INCLUDE_ASM("fe/fereal", cRealFE_loadStartState);

INCLUDE_ASM("fe/fereal", func_001A2E20);

