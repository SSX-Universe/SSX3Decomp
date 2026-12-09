#include "common.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_00245168", updateScreenFade__5cGame);
#ifdef SKIP_ASM
// Runs the fade; while a module is loading the fade may end, and the game isn't ready yet.
bool cGame::updateScreenFade()
{
    cFadeScreen::update();
    if (SSXApp->isLoading()) {
        IsEnding = true; // cFadeScreen::allowFade in the PSP build
        return false;
    }
    return true;
}
#endif
