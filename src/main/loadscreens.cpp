#include "common.h"
#include "eamath.h"
#include "_Unknown/cPreStartScreen.h"
#include "main/loadscreens.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "fe/fadescreen.h"
#include "render/graphicsman.h"
#include "visualfx/depthfog.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "input/padcache.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "bx/bigfile.h"
#include "filesys.h"
#include "shape.h"
#include "stdio.h"

INCLUDE_ASM("main/loadscreens", func_00231C70);

INCLUDE_ASM("main/loadscreens", func_00231CB0);

INCLUDE_ASM("main/loadscreens", __11cFadeScreen);
#ifdef SKIP_ASM
cFadeScreen::cFadeScreen()
{
    FadeTimer = 0.2f;
    IsEnding = false;
}
#endif

INCLUDE_ASM("main/loadscreens", loseFocus__11cFadeScreen);
#ifdef SKIP_ASM
// Starts the fade out; focus can be given up once the fade timer is full.
int cFadeScreen::loseFocus()
{
    IsEnding = true;
    return FadeTimer >= 0.2f;
}
#endif

INCLUDE_ASM("main/loadscreens", update__11cFadeScreen);
#ifdef SKIP_ASM
// Fades in or out by 1/60 of the fade time per frame; the fade out stops at 0.
void cFadeScreen::update()
{
    if (IsEnding) {
        FadeTimer += 1.0f / 60.0f;
    } else {
        FadeTimer -= 1.0f / 60.0f;
        if (FadeTimer < 0.0f) {
            FadeTimer = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("main/loadscreens", drawFade__11cFadeScreen);

INCLUDE_ASM("main/loadscreens", update__14cLoadIndicator);
#ifdef SKIP_ASM
// Advances the spinner's phase, kept in [0, 1).
void cLoadIndicator::update()
{
    phase += 1.0f / 60.0f;
    phase -= EA::Math::fFloor(phase);
}
#endif

INCLUDE_ASM("main/loadscreens", render__14cLoadIndicator);

INCLUDE_ASM("main/loadscreens", __15cPreStartScreen);
#ifdef SKIP_ASM
cPreStartScreen::cPreStartScreen()
{
    progressivetimer = 0.0f;
    nextscreen = 0;
}
#endif

INCLUDE_ASM("main/loadscreens", update__15cPreStartScreen);
#ifdef SKIP_ASM
// Fades in the load indicator and brings up the initial loading screen once nothing else is loading. Holding
// buttons 8 and 10 on the first pad asks that screen for a progressive-scan display.
void cPreStartScreen::update()
{
    SSXApp->getLoadIndicator()->update();
    SSXApp->getLoadIndicator()->fadein();
    if (!SSXApp->isLoading()) {
        nextscreen = new ("InitLoadScreen", 0x100, 0) cInitLoadScreen;
        SSXApp->setNextModule(nextscreen);
    }
    progressivetimer += 1.0f / 60.0f;
    if (PadCache->numPads() > 0) {
        progressivetimer += 0.15f;
        if (PadCache->numButtons(0) >= 11) {
            if (PadCache->buttonValues(0)[8] != 0.0f && PadCache->buttonValues(0)[10] != 0.0f) {
                nextscreen->progressive = true;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/loadscreens", render__15cPreStartScreen);
#ifdef SKIP_ASM
// Draws the load indicator over a black screen once the renderer is ready. The PSP build clears to white.
bool cPreStartScreen::render()
{
    bool drawn;
    if (cGraphicsMan::TheGraphicsMan->IsRenderReady()) {
        cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
        SSXApp->getLoadIndicator()->render();
        cGraphicsMan::TheGraphicsMan->DrawFrame();
        drawn = true;
    } else {
        drawn = false;
    }
    return drawn;
}
#endif

INCLUDE_ASM("main/loadscreens", func_00232510);

INCLUDE_ASM("main/loadscreens", _$_15cInitLoadScreen);
#ifdef SKIP_ASM
cInitLoadScreen::~cInitLoadScreen()
{
}
#endif

INCLUDE_ASM("main/loadscreens", load__15cInitLoadScreen);
#ifdef SKIP_ASM
void cInitLoadScreen::load()
{
    SSXApp->initload();
}
#endif

INCLUDE_ASM("main/loadscreens", update__15cInitLoadScreen);
#ifdef SKIP_ASM
// Fades the load indicator, and brings up the start screen once nothing else is loading.
void cInitLoadScreen::update()
{
    SSXApp->getLoadIndicator()->update();
    if (ending) {
        SSXApp->getLoadIndicator()->fadeout();
    } else {
        SSXApp->getLoadIndicator()->fadein();
    }
    if (SSXApp->LoadingModule == 0) {
        // Type 2 for a progressive-scan display, else 0.
        SSXApp->setNextModule(new ("StartScreen", 0x100, 0)
                                  cStartScreen(static_cast<eStartScreenType>(progressive ? 2 : 0)));
    }
}
#endif

INCLUDE_ASM("main/loadscreens", render__15cInitLoadScreen);
#ifdef SKIP_ASM
// Draws the load indicator over a black screen once the renderer is ready.
bool cInitLoadScreen::render()
{
    bool drawn;
    if (cGraphicsMan::TheGraphicsMan->IsRenderReady()) {
        cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
        SSXApp->getLoadIndicator()->render();
        cGraphicsMan::TheGraphicsMan->DrawFrame();
        drawn = true;
    } else {
        drawn = false;
    }
    return drawn;
}
#endif

INCLUDE_ASM("main/loadscreens", loseFocus__15cInitLoadScreen);
#ifdef SKIP_ASM
// Starts ending the screen; focus can be given up once the load indicator has faded out.
bool cInitLoadScreen::loseFocus()
{
    ending = true;
    return SSXApp->getLoadIndicator()->istransparent();
}
#endif

INCLUDE_ASM("main/loadscreens", func_00232710__Fv);
#ifdef SKIP_ASM
void func_00232710() {}
#endif

INCLUDE_ASM("main/loadscreens", func_00232718__Fv);
#ifdef SKIP_ASM
void func_00232718() {}
#endif

INCLUDE_ASM("main/loadscreens", __18cPreGameLoadScreen);
#ifdef SKIP_ASM
cPreGameLoadScreen::cPreGameLoadScreen()
{
    ending = false;
}
#endif

INCLUDE_ASM("main/loadscreens", __16cPreFELoadScreen);
#ifdef SKIP_ASM
cPreFELoadScreen::cPreFELoadScreen()
{
    ending = false;
}
#endif

INCLUDE_ASM("main/loadscreens", _$_18cPreGameLoadScreen);
#ifdef SKIP_ASM
cPreGameLoadScreen::~cPreGameLoadScreen() {}
#endif

INCLUDE_ASM("main/loadscreens", _$_16cPreFELoadScreen);
#ifdef SKIP_ASM
cPreFELoadScreen::~cPreFELoadScreen() {}
#endif

INCLUDE_ASM("main/loadscreens", func_002327B0);

INCLUDE_ASM("main/loadscreens", func_002327E8);

INCLUDE_ASM("main/loadscreens", func_00232820);

INCLUDE_ASM("main/loadscreens", func_002328A8);

INCLUDE_ASM("main/loadscreens", func_00232930);

INCLUDE_ASM("main/loadscreens", update__16cPreFELoadScreen);
#ifdef SKIP_ASM
// Fades the loading text, and moves on to the front end's loading screen once nothing is loading.
void cPreFELoadScreen::update()
{
    SSXApp->getLoadIndicator()->update();
    if (ending) {
        SSXApp->getLoadIndicator()->fadeout();
    } else {
        SSXApp->getLoadIndicator()->fadein();
    }
    if (!SSXApp->isLoading()) {
        SSXApp->setNextModule(new ("FELoad", 0x100, 0) cFELoadScreen);
    }
}
#endif

INCLUDE_ASM("main/loadscreens", __12cStartScreen16eStartScreenType);
#ifdef SKIP_ASM
cStartScreen::cStartScreen(eStartScreenType type)
{
    meStartScreen_type = type;
    Unknown0C = 0;
}
#endif

INCLUDE_ASM("main/loadscreens", func_00232B28);

INCLUDE_ASM("main/loadscreens", func_00232C98);

INCLUDE_ASM("main/loadscreens", func_00232CF8);

INCLUDE_ASM("main/loadscreens", func_00232D18);

INCLUDE_ASM("main/loadscreens", func_00232D50);

INCLUDE_ASM("main/loadscreens", func_00232DA8);

INCLUDE_ASM("main/loadscreens", func_00232E20);

INCLUDE_ASM("main/loadscreens", loadTexture__15cGameLoadScreen);
#ifdef SKIP_ASM
extern const char* D_00442928[10]; // character picture names, by character ID
extern const char* D_00442950[17]; // course picture names, by location ID
extern const char* D_004A2B3C;

// Loads the loading screen's pictures: both riders for game path 2, otherwise the course.
void cGameLoadScreen::loadTexture()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    char path[0x70];

    if (race->getGamePath() == 2) {
        cBigFile bigFile("data/ui/charpic.big", 0x100);
        for (int i = 0; i < 2; i++) {
            sprintf(path, "|%s%s.ssh", D_00442928[players->getPlayerCharID(i != 0)], D_004A2B3C);
            char* file = FILE_loadpackz(path, 0x3000100);
            mTexID[i] = cGraphicsMan::TheGraphicsMan->AddTexture(
                static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)), "CharaPics",
                static_cast<eGMTexLockType>(0), true, -1);
            delete[] file;
        }
    } else {
        cBigFile bigFile("data/ui/courspic.big", 0x100);
        signed char location = race->getLocationID();
        if (location >= 17) {
            location = 0;
        }
        sprintf(path, "|%s.ssh", D_00442950[location]);
        char* file = FILE_loadpackz(path, 0x3000100);
        mTexID[0] = cGraphicsMan::TheGraphicsMan->AddTexture(
            static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)), "coursePics",
            static_cast<eGMTexLockType>(0), true, -1);
        delete[] file;
    }
}
#endif

INCLUDE_ASM("main/loadscreens", gainFocus__15cGameLoadScreen);
#ifdef SKIP_ASM
void cGameLoadScreen::gainFocus()
{
    cGraphicsMan::TheGraphicsMan->UploadTextures();
    SSXApp->startGameLoad();
    // Stored through a reference: retail stores the flag before it reloads the graphics manager.
    int& fogEnable = cDepthFog::m_Enable;
    fogEnable = false;
    cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    cAudioInterface::bxAudio()->func_0028F768();
}
#endif

INCLUDE_ASM("main/loadscreens", func_002332C8);

INCLUDE_ASM("main/loadscreens", func_002332E8);

INCLUDE_ASM("main/loadscreens", func_00233390);

INCLUDE_ASM("main/loadscreens", func_00233408);

INCLUDE_ASM("main/loadscreens", cFELoadScreen_load);

INCLUDE_ASM("main/loadscreens", func_00233640);

