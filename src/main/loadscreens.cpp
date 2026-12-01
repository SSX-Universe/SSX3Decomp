#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "eamath.h"
#include "fe/festatememcard.h"
#include "fe/feinput.h"
#include "fe/felocale.h"
#include "_Unknown/cPreStartScreen.h"
#include "main/loadscreens.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "fe/fadescreen.h"
#include "render/graphicsman.h"
#include "render/depthfog.h"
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
#include "ui/uiengine.h"
#include "visualfx/lightglow.h"
#include "render/screentint.h"

// Unnamed (its own _Unknown unit).

INCLUDE_ASM("main/loadscreens", loseFocus__24cUnknownFadeScreen47D818);
#ifdef SKIP_ASM
int cUnknownFadeScreen47D818::loseFocus()
{
    if (TheAppMan->LoadTimer.loadpercent == 100.0f)
        return cFadeScreen::loseFocus();
    return 0;
}
#endif

INCLUDE_ASM("main/loadscreens", update__24cUnknownFadeScreen47D818);
#ifdef SKIP_ASM
void cUnknownFadeScreen47D818::update()
{
    cFadeScreen::update();
}
#endif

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
#ifdef SKIP_ASM
// Darkens the whole screen by the fade's progress (fully black a fifth of a second in); returns true once black.
int cFadeScreen::drawFade()
{
    if (FadeTimer > 0.0f) {
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        cGraphicsMan::TheGraphicsMan->SetDefaultDrawState();
        cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(-1.0f, -1.0f, 1.0f, 1.0f, 0.0f, 1.0f, false, false);
        cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(31);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(2, 0, 0);
        float alpha = bracket(0.0f, FadeTimer * 5.0f, 1.0f);
        D_004A28AC->drawRect(t2Vector(-1.0f, -1.0f), t2Vector(1.0f, 1.0f), tARGB(alpha, 0.0f, 0.0f, 0.0f), 0.0f);
        cGraphicsMan::TheGraphicsMan->PopDrawState();
        return alpha >= 1.0f;
    }
    return false;
}
#endif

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

INCLUDE_ASM("main/loadscreens", loseFocus__15cPreStartScreen);
#ifdef SKIP_ASM
bool cPreStartScreen::loseFocus()
{
    if (progressivetimer < 0.75f)
        return false;
    return true;
}
#endif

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

INCLUDE_ASM("main/loadscreens", loseFocus__18cPreGameLoadScreen);
#ifdef SKIP_ASM
bool cPreGameLoadScreen::loseFocus()
{
    ending = true;
    return SSXApp->getLoadIndicator()->istransparent();
}
#endif

INCLUDE_ASM("main/loadscreens", loseFocus__16cPreFELoadScreen);
#ifdef SKIP_ASM
bool cPreFELoadScreen::loseFocus()
{
    ending = true;
    return SSXApp->getLoadIndicator()->istransparent();
}
#endif

INCLUDE_ASM("main/loadscreens", render__18cPreGameLoadScreen);
#ifdef SKIP_ASM
bool cPreGameLoadScreen::render()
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

INCLUDE_ASM("main/loadscreens", render__16cPreFELoadScreen);
#ifdef SKIP_ASM
bool cPreFELoadScreen::render()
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

INCLUDE_ASM("main/loadscreens", update__18cPreGameLoadScreen);
#ifdef SKIP_ASM
void cPreGameLoadScreen::update()
{
    SSXApp->getLoadIndicator()->update();
    if (ending) {
        SSXApp->getLoadIndicator()->fadeout();
    } else {
        SSXApp->getLoadIndicator()->fadein();
    }
    if (!SSXApp->isLoading()) {
        SSXApp->setNextModule(new ("cGameLoadScreen", 0x100, 0) cGameLoadScreen);
    }
}
#endif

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
    mEngine = 0;
}
#endif

INCLUDE_ASM("main/loadscreens", load__12cStartScreen);
#ifdef SKIP_ASM
// Builds the start screen's own UI engine (the "su" screens) and opens on the memory card check or, for the
// progressive-scan start, its prompt.
void cStartScreen::load()
{
    cGraphicsMan::TheGraphicsMan->InitTextures(0x100);
    mEngine = new ("UIEngine", 0x100, 0) cUIEngine;
    mEngine->loadFile("data/ui/su");
    mEngine->setLocaleInterface(SSXApp->FELocale);
    mEngine->setInput(new ("GLUIInput", 0x100, 0) cFEInput);
    mEngine->setFontInterface(SSXApp->FontInterface);
    if (meStartScreen_type == eStartScreen_Legal) {
        cUIState* state = new ("cFEStateMemCard", 0, 0) cFEStateMemCard(mEngine);
        mEngine->getStateStack()->push(state);
    } else if (meStartScreen_type == eStartScreen_Progressive) {
        cUIState* state = new ("cFEStateProgressive", 0, 0) cFEStateProgressive(mEngine);
        mEngine->getStateStack()->push(state);
    }
}
#endif

INCLUDE_ASM("main/loadscreens", gainFocus__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::gainFocus()
{
    cGraphicsMan::TheGraphicsMan->UploadTextures();
    DisplayTicks = 0;
    // Stored through references, as in cGameLoadScreen::gainFocus: retail stores the flags before it
    // reloads the graphics manager.
    int& fogEnable = cDepthFog::m_Enable;
    int& tintEnable = cScreenTint::m_Enable;
    int& glowEnable = cLightGlow::m_Enable;
    fogEnable = false;
    tintEnable = false;
    glowEnable = false;
    cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
}
#endif

INCLUDE_ASM("main/loadscreens", loseFocus__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::loseFocus()
{
    return cFadeScreen::loseFocus();
}
#endif

INCLUDE_ASM("main/loadscreens", update__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::update()
{
    static_cast<cUnknownFadeScreen47D818*>(static_cast<cFadeScreen*>(this))->update();
    mEngine->update();
    DisplayTicks++;
}
#endif

INCLUDE_ASM("main/loadscreens", purge__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::purge()
{
    cGraphicsMan::TheGraphicsMan->UnknownVirtual19();
    delete mEngine;
    mEngine = 0;
    func_0036A020(cGraphicsMan::TheGraphicsMan);
}
#endif

INCLUDE_ASM("main/loadscreens", render__12cStartScreen);
#ifdef SKIP_ASM
bool cStartScreen::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady())
        return false;
    if (!drawFade())
        mEngine->render2D();
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    return true;
}
#endif

INCLUDE_ASM("main/loadscreens", load__15cGameLoadScreen);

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

INCLUDE_ASM("main/loadscreens", loseFocus__15cGameLoadScreen);
#ifdef SKIP_ASM
bool cGameLoadScreen::loseFocus()
{
    return cUnknownFadeScreen47D818::loseFocus() != 0;
}
#endif

INCLUDE_ASM("main/loadscreens", purge__15cGameLoadScreen);
#ifdef SKIP_ASM
void cGameLoadScreen::purge()
{
    cGraphicsMan::TheGraphicsMan->UnknownVirtual19();
    delete mEngine;
    for (int i = 0; i < 2; i++) {
        if (mTexID[i])
            cGraphicsMan::TheGraphicsMan->RemoveTexture(mTexID[i]);
    }
    func_0036A020(cGraphicsMan::TheGraphicsMan);
    cAudioInterface::bxAudio()->func_0028FA98(1.0f);
}
#endif

INCLUDE_ASM("main/loadscreens", render__15cGameLoadScreen);
#ifdef SKIP_ASM
bool cGameLoadScreen::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady())
        return false;
    if (!drawFade())
        mEngine->render2D();
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    return true;
}
#endif

INCLUDE_ASM("main/loadscreens", update__15cGameLoadScreen);
#ifdef SKIP_ASM
void cGameLoadScreen::update()
{
    mEngine->update();
    cUnknownFadeScreen47D818::update();
}
#endif

INCLUDE_ASM("main/loadscreens", load__13cFELoadScreen);

INCLUDE_ASM("main/loadscreens", func_00233640);

