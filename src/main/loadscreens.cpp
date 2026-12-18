#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "eamath.h"
#include "main/gameloadstate.h"
#include "fe/festateload.h"
#include "fe/feloadstateinlodge.h"
#include "fe/feloadhintstate.h"
#include "fe/fereal.h"
#include "main/gamemodeman.h"
#include "fe/festatememcard.h"
#include "fe/feinput.h"
#include "fe/felocale.h"
#include "main/prestartscreen.h"
#include "main/loadscreens.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "be/beintnetwork.h"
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

extern char D_0047BA00[];
extern char D_004A2B30[];
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2AB8[] = "FELoad";
#ifdef VERSION_US // the progressive-scan screens' strings, which PAL removed with them
char D_004A2AC0[] = "Title";
char D_004A2AC8[] = "yes";
char D_004A2AD0[] = "no";
char D_004A2AD8[] = "supopup";
#endif
char D_004A2AE0[] = "moby";
char D_004A2AE8[] = "kaori";
char D_004A2AF0[] = "allegra";
char D_004A2AF8[] = "mac";
char D_004A2B00[] = "zoe";
char D_004A2B08[] = "griff";
char D_004A2B10[] = "elise";
char D_004A2B18[] = "nate";
char D_004A2B20[] = "psymon";
char D_004A2B28[] = "viggo";
char D_004A2B30[] = "_flat";
#endif
const char* D_004A2B38 = D_004A2B30;
#ifdef VERSION_US
const char* kpLoadScreenTexSuffix = D_0047BA00 + 0x18; // after "cFEStateProgressive"
#else
const char* kpLoadScreenTexSuffix = D_0047BA00 + 0x10; // PAL has "cFEStateMemCard" before it
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2B40[] = "ARA1";
char D_004A2B48[] = "BRA2";
char D_004A2B50[] = "CRA3";
char D_004A2B58[] = "DRA4";
char D_004A2B60[] = "ERA5";
char D_004A2B68[] = "ASS1";
char D_004A2B70[] = "DSS2";
char D_004A2B78[] = "ESS3";
char D_004A2B80[] = "ABA1";
char D_004A2B88[] = "CBA2";
char D_004A2B90[] = "EBA3";
char D_004A2B98[] = "BHP1";
char D_004A2BA0[] = "CHP2";
char D_004A2BA8[] = "EHP3";
char D_004A2BB0[] = "ABC1";
char D_004A2BB8[] = "DBC2";
char D_004A2BC0[] = "EBC3";
char D_004A2BC8[] = "%";
char D_004A2BD0[] = "%3d%%";
char D_004A2BD8[] = "%s-%S";
char D_004A2BE0[] = "et_race";
char D_004A2BE8[] = "et_SS";
char D_004A2BF0[] = "et_BA";
char D_004A2BF8[] = "et_SP";
char D_004A2C00[] = "ec_beg";
char D_004A2C08[] = "map box";
char D_004A2C10[] = "100";
char D_004A2C18[] = "0";
char D_004A2C20[] = "00pb";
char D_004A2C28[] = "%d";
char D_004A2C30[] = "|%s.ssh";
#endif

// This unit's .data: the load screen picture names (the strings are this unit's .sdata above).
extern char D_004A2AE0[]; // "moby"
extern char D_004A2AE8[];
extern char D_004A2AF0[];
extern char D_004A2AF8[];
extern char D_004A2B00[];
extern char D_004A2B08[];
extern char D_004A2B10[];
extern char D_004A2B18[];
extern char D_004A2B20[];
extern char D_004A2B28[];
extern char D_004A2B40[]; // "ARA1"
extern char D_004A2B48[];
extern char D_004A2B50[];
extern char D_004A2B58[];
extern char D_004A2B60[];
extern char D_004A2B68[];
extern char D_004A2B70[];
extern char D_004A2B78[];
extern char D_004A2B80[];
extern char D_004A2B88[];
extern char D_004A2B90[];
extern char D_004A2B98[];
extern char D_004A2BA0[];
extern char D_004A2BA8[];
extern char D_004A2BB0[];
extern char D_004A2BB8[];
extern char D_004A2BC0[];
const char* kLoadScreenCharacterPictureNames[10] = {
    D_004A2AE0, D_004A2AE8, D_004A2AF0, D_004A2AF8, D_004A2B00,
    D_004A2B08, D_004A2B10, D_004A2B18, D_004A2B20, D_004A2B28,
};
const char* kLoadScreenLocationPictureNames[17] = {
    D_004A2B40, D_004A2B48, D_004A2B50, D_004A2B58, D_004A2B60, D_004A2B68,
    D_004A2B70, D_004A2B78, D_004A2B80, D_004A2B88, D_004A2B90, D_004A2B98,
    D_004A2BA0, D_004A2BA8, D_004A2BB0, D_004A2BB8, D_004A2BC0,
};
// Not referenced by any code (purpose unknown). The word before it is alignment.
int D_00442998[32] = {
    0, 1, -1, -1, -1, 3, 0, 1, -1, -1, 4, 2, 3, 0, 1, 0,
    5, -1, -1, -1, -1, 6, -1, -1, -1, -1, 4, 2, 3, 0, 1, 0,
};

INCLUDE_ASM("main/loadscreens", loseFocus__11cLoadScreen);
#ifdef SKIP_ASM
bool cLoadScreen::loseFocus()
{
    if (cAppMan::TheAppMan->LoadTimer.loadpercent == 100.0f)
        return cFadeScreen::loseFocus();
    return false;
}
#endif

INCLUDE_ASM("main/loadscreens", update__11cLoadScreen);
#ifdef SKIP_ASM
void cLoadScreen::update()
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
bool cFadeScreen::loseFocus()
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
        cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_NONE, 0);
        float alpha = bracket(0.0f, FadeTimer * 5.0f, 1.0f);
        G2D->drawRect(t2Vector(-1.0f, -1.0f), t2Vector(1.0f, 1.0f), tARGB(alpha, 0.0f, 0.0f, 0.0f), 0.0f);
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
#ifdef SKIP_ASM
// Draws the load icon at the bottom right, its width pulsing with the phase, faded by alpha.
void cLoadIndicator::render()
{
    const float iconSize = 18.0f;
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->PushViewport();
    cGraphicsMan::TheGraphicsMan->PushView();
    cGraphicsMan::TheGraphicsMan->SetDefaultDrawState();
    cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_NONE, 0x14);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(31);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
    cGraphicsMan::TheGraphicsMan->SetViewportWindow(0.0f, 0.0f, cGraphicsMan::TheGraphicsMan->GetScreenWidth(),
                                                    cGraphicsMan::TheGraphicsMan->GetScreenHeight(), true);
    cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, true, false);
    t2Vector size((EA::Math::fCos(phase * (2.0f * EA::Math::kPi)) + 1.0f) * (iconSize * 0.5f), iconSize);
    t4Vector position(590.0f + iconSize * 0.5f, 445.0f, 0.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->SetTexture(SSXApp->LoadIconTextureID, 0);
    t2Vector uv0(0.0f, 0.0f);
    t2Vector uv1(1.0f, 1.0f);
    colour.A = alpha;
    cGraphicsMan::TheGraphicsMan->DrawSprite(position, size, uv0, uv1, colour);
    cGraphicsMan::TheGraphicsMan->PopView();
    cGraphicsMan::TheGraphicsMan->PopViewport();
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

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

INCLUDE_ASM("main/loadscreens", load__18cPreGameLoadScreen);
#ifdef SKIP_ASM
void cPreGameLoadScreen::load() {}
#endif

INCLUDE_ASM("main/loadscreens", load__16cPreFELoadScreen);
#ifdef SKIP_ASM
void cPreFELoadScreen::load() {}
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
    mpUI = 0;
}
#endif

INCLUDE_ASM("main/loadscreens", load__12cStartScreen);
#ifdef SKIP_ASM
// Builds the start screen's own UI engine (the "su" screens) and opens on the memory card check or, for the
// progressive-scan start, its prompt.
void cStartScreen::load()
{
    cGraphicsMan::TheGraphicsMan->InitTextures(0x100);
    mpUI = new ("UIEngine", 0x100, 0) cUIEngine;
    mpUI->loadFile("data/ui/su");
    mpUI->setLocaleInterface(SSXApp->FELocale);
    mpUI->setInput(new ("GLUIInput", 0x100, 0) cFEInput);
    mpUI->setFontInterface(SSXApp->FontInterface);
    if (meStartScreen_type == eStartScreen_Legal) {
        cUIState* state = new ("cFEStateMemCard", 0, 0) cFEStateMemCard(mpUI);
        mpUI->getStateStack()->push(state);
    } else if (meStartScreen_type == eStartScreen_Progressive) {
        cUIState* state = new ("cFEStateProgressive", 0, 0) cFEStateProgressive(mpUI);
        mpUI->getStateStack()->push(state);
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
bool cStartScreen::loseFocus()
{
    return cFadeScreen::loseFocus();
}
#endif

INCLUDE_ASM("main/loadscreens", update__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::update()
{
    static_cast<cLoadScreen*>(static_cast<cFadeScreen*>(this))->cLoadScreen::update();
    mpUI->update();
    DisplayTicks++;
}
#endif

INCLUDE_ASM("main/loadscreens", purge__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::purge()
{
    cGraphicsMan::TheGraphicsMan->FlushRenderer();
    delete mpUI;
    mpUI = 0;
    cGraphicsMan::TheGraphicsMan->PurgeTextures();
}
#endif

INCLUDE_ASM("main/loadscreens", render__12cStartScreen);
#ifdef SKIP_ASM
bool cStartScreen::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady())
        return false;
    if (!drawFade())
        mpUI->render2D();
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    return true;
}
#endif

// Set to show the leaving-the-lodge loading screen next (cleared once shown), and a second flag cleared with the
// world circuit one (small data; unnamed).
extern int gInLodge;
extern int gWorldCircuitFromFE;

INCLUDE_ASM("main/loadscreens", load__15cGameLoadScreen);
#ifdef SKIP_ASM
// Builds the loading screen's UI engine (the "gl" screens) and picks the state for the coming game: leaving
// the lodge (also forced once by gInLodge), a world circuit event, or the plain loading screen.
void cGameLoadScreen::load()
{
    cGraphicsMan::TheGraphicsMan->InitTextures(0x100);
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    mpUI = new ("UIEngine", 0x100, 0) cUIEngine;
    mpUI->loadFile("data/ui/gl");
    mpUI->setFontInterface(SSXApp->FontInterface);
    mpUI->setLocaleInterface(SSXApp->FELocale);
    mpUI->setInput(new ("GLUIInput", 0x100, 0) cFEInput);
    cUIState* state;
    if (gInLodge || (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT &&
                       (race->getGameMode() == kGAMEMODE_TIMECHALLENGE || race->getGameMode() == kGAMEMODE_PNTSCHALLENGE))) {
        state = new ("cGameLoadStateOutLodge", 0, 0) cGameLoadStateOutLodge(mpUI);
        gInLodge = 0;
    } else {
        // A world circuit event rather than a free ride or time challenge from the lodge, built up as a value:
        // retail tests the modes with xori/beqz.
        bool worldCircuit = false;
        if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
            bool fromLodge = race->getGameMode() == kGAMEMODE_TIMECHALLENGE;
            if (!fromLodge) {
                worldCircuit = race->getGameMode() != kGAMEMODE_PNTSCHALLENGE;
            }
        }
        if (worldCircuit) {
            state = new ("cGameLoadStateConquer", 0, 0) cGameLoadStateConquer(mpUI);
            gWorldCircuitFromFE = 0;
        } else {
            cGameLoadState* loadState = new ("cGameLoadState", 0, 0) cGameLoadState(mpUI);
            state = loadState;
            loadState->mpParentModule = this;
            loadTexture(0);
        }
    }
    mpUI->getStateStack()->push(state);
}
#endif

INCLUDE_ASM("main/loadscreens", loadTexture__15cGameLoadScreeni);
#ifdef SKIP_ASM
extern const char* kLoadScreenCharacterPictureNames[10]; // character picture names, by character ID
extern const char* kLoadScreenLocationPictureNames[17]; // course picture names, by location ID
extern const char* kpLoadScreenTexSuffix;

// Loads the loading screen's pictures: both riders for game path 2, otherwise the course. The argument is never
// read (load passes 0; the hint and plain screens' loadTexture take a kind).
void cGameLoadScreen::loadTexture(int)
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    char path[0x70];

    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        cBigFile bigFile("data/ui/charpic.big", 0x100);
        for (int i = 0; i < 2; i++) {
            sprintf(path, "|%s%s.ssh", kLoadScreenCharacterPictureNames[players->getPlayerCharID(i != 0)], kpLoadScreenTexSuffix);
            char* file = FILE_loadpackz(path, 0x3000100);
            mTexID[i] = cGraphicsMan::TheGraphicsMan->AddTexture(
                static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)), "CharaPics",
                GM_TEXTYPE_DYNAMIC, true, -1);
            delete[] file;
        }
    } else {
        cBigFile bigFile("data/ui/courspic.big", 0x100);
        signed char location = race->getLocationID();
        if (location >= kLOCATION_HUB_A) {
            location = kLOCATION_ARA1;
        }
        sprintf(path, "|%s.ssh", kLoadScreenLocationPictureNames[location]);
        char* file = FILE_loadpackz(path, 0x3000100);
        mTexID[0] = cGraphicsMan::TheGraphicsMan->AddTexture(
            static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)), "coursePics",
            GM_TEXTYPE_DYNAMIC, true, -1);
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
    cAudioInterface::bxAudio()->StartLoadScreenLoop();
}
#endif

INCLUDE_ASM("main/loadscreens", loseFocus__15cGameLoadScreen);
#ifdef SKIP_ASM
bool cGameLoadScreen::loseFocus()
{
    return cLoadScreen::loseFocus() != 0;
}
#endif

INCLUDE_ASM("main/loadscreens", purge__15cGameLoadScreen);
#ifdef SKIP_ASM
void cGameLoadScreen::purge()
{
    cGraphicsMan::TheGraphicsMan->FlushRenderer();
    delete mpUI;
    for (int i = 0; i < 2; i++) {
        if (mTexID[i])
            cGraphicsMan::TheGraphicsMan->RemoveTexture(mTexID[i]);
    }
    cGraphicsMan::TheGraphicsMan->PurgeTextures();
    cAudioInterface::bxAudio()->StopLoadScreenLoop(1.0f);
}
#endif

INCLUDE_ASM("main/loadscreens", render__15cGameLoadScreen);
#ifdef SKIP_ASM
bool cGameLoadScreen::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady())
        return false;
    if (!drawFade())
        mpUI->render2D();
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    return true;
}
#endif

INCLUDE_ASM("main/loadscreens", update__15cGameLoadScreen);
#ifdef SKIP_ASM
void cGameLoadScreen::update()
{
    mpUI->update();
    cLoadScreen::update();
}
#endif

INCLUDE_ASM("main/loadscreens", load__13cFELoadScreen);
#ifdef SKIP_ASM
// Builds the front end loading screen's UI engine (the "fl" screens) and picks its state: going into the lodge,
// the plain loading screen once results are locked in a single event or circuit, else the hint screen.
void cFELoadScreen::load()
{
    cGraphicsMan::TheGraphicsMan->InitTextures(0x100);
    mpUI = new ("UIEngine", 0x100, 0) cUIEngine;
    mpUI->loadFile("data/ui/fl");
    mpUI->setFontInterface(SSXApp->FontInterface);
    mpUI->setLocaleInterface(SSXApp->FELocale);
    mpUI->setInput(new ("FLUIInput", 0x100, 0) cFEInput);
    cGameModeMan* modes = SSXApp->GameModeMan;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cUIState* state;
    if (cRealFE::mStartState == 0x27) {
        state = new ("cFELoadStateInLodge", 0, 0) cFELoadStateInLodge(mpUI);
    } else if (!modes->bAreResultsLocked || race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        cFELoadHintState* hint = new ("cFELoadHintState", 0, 0) cFELoadHintState(mpUI);
        state = hint;
        hint->mpParentModule = this;
        loadTexture(1);
    } else {
        cFELoadState* plain = new ("cFELoadState", 0, 0) cFELoadState(mpUI);
        state = plain;
        plain->mpParentModule = this;
        loadTexture(2);
    }
    mpUI->getStateStack()->push(state);
    SplashTexID = -1;
}
#endif

INCLUDE_ASM("main/loadscreens", loadTexture__13cFELoadScreeni);
#ifdef SKIP_ASM
extern const char* D_004A2B38;

void cFELoadScreen::loadTexture(int kind)
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    char path[0x70];
    cBigFile bigFile("data/ui/charpic.big", 0x100);

    if (kind == 1) {
        const char* format = "|%s%s.ssh";
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
        if (network->getIsNetworkGame()) {
            if (network->getIsHost()) {
                sprintf(path, format, kLoadScreenCharacterPictureNames[players->getRiderCharID(0)], D_004A2B38);
            } else {
                sprintf(path, format, kLoadScreenCharacterPictureNames[players->getRiderCharID(1)], D_004A2B38);
            }
        } else {
            sprintf(path, format, kLoadScreenCharacterPictureNames[players->getRiderCharID(players->getHumanRider(false))], D_004A2B38);
        }
        char* file = FILE_loadpackz(path, 0x3000100);
        mTexID[0] = cGraphicsMan::TheGraphicsMan->AddTexture(static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)),
                                                             "CharaPics", GM_TEXTYPE_DYNAMIC, true, -1);
        delete[] file;
    } else if (kind == 2) {
        if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
            for (int i = 0; i < 2; i++) {
                sprintf(path, "|%s%s.ssh", kLoadScreenCharacterPictureNames[players->getPlayerCharID(i)], kpLoadScreenTexSuffix);
                char* file = FILE_loadpackz(path, 0x3000100);
                mTexID[i] = cGraphicsMan::TheGraphicsMan->AddTexture(
                    static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)), "CharaPics", GM_TEXTYPE_DYNAMIC,
                    true, -1);
                delete[] file;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/loadscreens", gainFocus__13cFELoadScreen);
#ifdef SKIP_ASM
void cFELoadScreen::gainFocus()
{
    cGraphicsMan::TheGraphicsMan->UploadTextures();
    SSXApp->startFELoad();
    // Stored through a reference, as in cGameLoadScreen::gainFocus.
    int& fogEnable = cDepthFog::m_Enable;
    fogEnable = false;
    cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    cAudioInterface::bxAudio()->StartLoadScreenLoop();
}
#endif

INCLUDE_ASM("main/loadscreens", purge__13cFELoadScreen);
#ifdef SKIP_ASM
void cFELoadScreen::purge()
{
    cGraphicsMan::TheGraphicsMan->FlushRenderer();
    if (SplashTexID >= 0)
        cGraphicsMan::TheGraphicsMan->RemoveTexture(SplashTexID);
    delete mpUI;
    for (int i = 0; i < 2; i++) {
        if (mTexID[i])
            cGraphicsMan::TheGraphicsMan->RemoveTexture(mTexID[i]);
    }
    cGraphicsMan::TheGraphicsMan->PurgeTextures();
    cAudioInterface::bxAudio()->StopLoadScreenLoop(1.0f);
}
#endif

INCLUDE_ASM("main/loadscreens", render__13cFELoadScreen);
#ifdef SKIP_ASM
bool cFELoadScreen::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady())
        return false;
    if (!drawFade())
        mpUI->render2D();
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    return true;
}
#endif

INCLUDE_ASM("main/loadscreens", update__13cFELoadScreen);
#ifdef SKIP_ASM
void cFELoadScreen::update()
{
    mpUI->update();
    static_cast<cLoadScreen*>(static_cast<cFadeScreen*>(this))->cLoadScreen::update();
}
#endif

INCLUDE_RODATA("main/loadscreens", D_0047B8C8);

INCLUDE_RODATA("main/loadscreens", D_0047B8D8);

INCLUDE_RODATA("main/loadscreens", D_0047B8E8);

#ifdef VERSION_US // progressive-scan screen data, which PAL removed
INCLUDE_RODATA("main/loadscreens", D_0047B8F8);
#endif

#ifdef VERSION_US // progressive-scan screen data, which PAL removed
INCLUDE_RODATA("main/loadscreens", D_0047B930);
#endif

#ifdef VERSION_US // progressive-scan screen data, which PAL removed
INCLUDE_RODATA("main/loadscreens", D_0047B968);
#endif

#ifdef VERSION_US // progressive-scan screen data, which PAL removed
INCLUDE_RODATA("main/loadscreens", D_0047B978);
#endif

#ifdef VERSION_US // progressive-scan screen data, which PAL removed
INCLUDE_RODATA("main/loadscreens", D_0047B988);
#endif

#ifdef VERSION_US // progressive-scan screen data, which PAL removed
INCLUDE_RODATA("main/loadscreens", D_0047B9C0);
#endif

INCLUDE_RODATA("main/loadscreens", D_0047B9E0);

INCLUDE_RODATA("main/loadscreens", D_0047B9F0);

INCLUDE_RODATA("main/loadscreens", D_0047BA00);

INCLUDE_RODATA("main/loadscreens", D_0047BA28);

INCLUDE_RODATA("main/loadscreens", D_0047BA38);

INCLUDE_RODATA("main/loadscreens", D_0047BA48);

INCLUDE_RODATA("main/loadscreens", D_0047BA58);

INCLUDE_RODATA("main/loadscreens", D_0047BA68);

INCLUDE_RODATA("main/loadscreens", D_0047BA78);

INCLUDE_RODATA("main/loadscreens", D_0047BA88);

INCLUDE_RODATA("main/loadscreens", D_0047BAA0);

INCLUDE_RODATA("main/loadscreens", D_0047BAB0);

INCLUDE_RODATA("main/loadscreens", D_0047BAC0);

INCLUDE_RODATA("main/loadscreens", D_0047BAD0);

INCLUDE_RODATA("main/loadscreens", D_0047BAE0);

INCLUDE_RODATA("main/loadscreens", D_0047BB28);

INCLUDE_RODATA("main/loadscreens", D_0047BB70);

INCLUDE_RODATA("main/loadscreens", D_0047BB80);

INCLUDE_RODATA("main/loadscreens", D_0047BB98);

INCLUDE_RODATA("main/loadscreens", D_0047BBA8);

INCLUDE_RODATA("main/loadscreens", D_0047BBB8);

INCLUDE_RODATA("main/loadscreens", D_0047BBC8);

INCLUDE_RODATA("main/loadscreens", D_0047BBD8);

INCLUDE_RODATA("main/loadscreens", D_0047BBE8);

INCLUDE_RODATA("main/loadscreens", D_0047BBF8);

INCLUDE_RODATA("main/loadscreens", D_0047BC08);

INCLUDE_RODATA("main/loadscreens", D_0047BC18);

INCLUDE_RODATA("main/loadscreens", D_0047BC30);

INCLUDE_RODATA("main/loadscreens", D_0047BC48);

INCLUDE_RODATA("main/loadscreens", D_0047BC60);

INCLUDE_RODATA("main/loadscreens", D_0047BC70);

INCLUDE_RODATA("main/loadscreens", D_0047BC80);

INCLUDE_RODATA("main/loadscreens", D_0047BC98);

INCLUDE_RODATA("main/loadscreens", D_0047BCA8);

INCLUDE_RODATA("main/loadscreens", D_0047BCB8);

INCLUDE_RODATA("main/loadscreens", D_0047BCC8);

INCLUDE_RODATA("main/loadscreens", D_0047BCD8);

INCLUDE_RODATA("main/loadscreens", D_0047BCE8);

INCLUDE_RODATA("main/loadscreens", D_0047BCF8);

INCLUDE_RODATA("main/loadscreens", D_0047BD08);

INCLUDE_RODATA("main/loadscreens", D_0047BD18);

INCLUDE_RODATA("main/loadscreens", D_0047BD28);

INCLUDE_RODATA("main/loadscreens", D_0047BD38);

INCLUDE_RODATA("main/loadscreens", D_0047BD50);

INCLUDE_RODATA("main/loadscreens", D_0047BD68);

INCLUDE_RODATA("main/loadscreens", D_0047BD78);

INCLUDE_RODATA("main/loadscreens", D_0047BD90);

INCLUDE_RODATA("main/loadscreens", D_0047BDA0);

INCLUDE_RODATA("main/loadscreens", D_0047BDB0);

INCLUDE_RODATA("main/loadscreens", D_0047BDC8);

INCLUDE_RODATA("main/loadscreens", D_0047BDD8);

INCLUDE_RODATA("main/loadscreens", D_0047BDE8);

INCLUDE_RODATA("main/loadscreens", D_0047BE00);

INCLUDE_RODATA("main/loadscreens", D_0047BE10);

INCLUDE_RODATA("main/loadscreens", D_0047BE20);

INCLUDE_RODATA("main/loadscreens", D_0047BE30);

INCLUDE_RODATA("main/loadscreens", D_0047BE40);

INCLUDE_RODATA("main/loadscreens", D_0047BE50);

INCLUDE_RODATA("main/loadscreens", D_0047BE60);

INCLUDE_RODATA("main/loadscreens", D_0047BE78);

INCLUDE_RODATA("main/loadscreens", D_0047BE88);

INCLUDE_RODATA("main/loadscreens", D_0047BE98);

INCLUDE_RODATA("main/loadscreens", D_0047BEA8);

INCLUDE_RODATA("main/loadscreens", D_0047BEB8);

INCLUDE_RODATA("main/loadscreens", D_0047BEC8);

INCLUDE_RODATA("main/loadscreens", D_0047BED8);

INCLUDE_RODATA("main/loadscreens", D_0047BEE8);

INCLUDE_RODATA("main/loadscreens", D_0047BF00);

INCLUDE_RODATA("main/loadscreens", D_0047BF18);

INCLUDE_RODATA("main/loadscreens", D_0047BF30);

INCLUDE_RODATA("main/loadscreens", D_0047BF48);

INCLUDE_RODATA("main/loadscreens", D_0047BF60);

INCLUDE_RODATA("main/loadscreens", D_0047BF78);

INCLUDE_RODATA("main/loadscreens", D_0047BF88);

INCLUDE_RODATA("main/loadscreens", D_0047BFA0);

INCLUDE_RODATA("main/loadscreens", D_0047BFB0);

INCLUDE_RODATA("main/loadscreens", D_0047BFC0);

INCLUDE_RODATA("main/loadscreens", D_0047BFD0);

INCLUDE_RODATA("main/loadscreens", D_0047BFE8);

INCLUDE_RODATA("main/loadscreens", D_0047C000);

