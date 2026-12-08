#include "common.h"
#include "fe/fereal.h"
#include "animation/animdatabase.h"
#include "animation/gameanimmap.h"
#include "bx/memman.h"
#include "fe/feflowstate.h"
#include "movie/movieplayer.h"
#include "filesys.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "be/berules.h"
#include "fe/felocale.h"
#include "fe/feasyncfile.h"
#include "input/input.h"
#include "bx/appman.h"
#include "fe/fecustom.h"
#include "fe/feinput.h"
#include "be/beintbolt.h"
#include "render/graphicsman.h"
#include "main/ssxapp.h"
#include "online/lobbyman.h"
#include "realmem.h"
#include "render/depthfog.h"
#include "render/irradiance.h"
#include "render/screentint.h"
#include "sound/audiointerface.h"
#include "sound/musicsys.h"
#include "sound/ssxaudio.h"
#include "ui/uiengine.h"
#include "visualfx/lightglow.h"
#include "util/menu.h"
#include "argb.h"
#include "be/beintnetwork.h"
#include "fe/festatebackground.h"
#include "fe/festatelodge.h"
#include "fe/festaterelogin.h"
#include "fe/festatetitle.h"
#include "network/commsystem.h"
#include "network/gamecomm.h"
#include "online/voipman.h"
#include "ui/uistatestack.h"

// The files of the movies the front end plays: [0] and [1] for play flags 1 and 2, [2] and [3] the two for flag 4
// (see docs/unnamed_symbols.md). The strings are this unit's INCLUDE_RODATA constants.
extern const char D_004612B8[];
extern const char D_004612D0[];
extern const char D_004612E8[];
extern const char D_00461308[];
const char* D_00441248[4] = { D_004612B8, D_004612D0, D_004612E8, D_00461308 };

// This unit's small data, in retail order (see docs/unnamed_symbols.md). D_00460B68 is the front end's character
// animation list file ("|data/char/fe.afl"); D_004A1408 is the empty string in fe/festatecharsetup's small data.
extern const char D_00460B68[];
extern const char D_004A1408[];
bool D_004A19B8 = false;
const char* D_004A19C0[1] = { D_00460B68 };
int cRealFE::mStartState = 0;
int D_004A19C8 = 1; // no users
unsigned int cRealFE::mMovieList = 7;
int D_004A19D0 = 0; // the movie being played, as a movie play flag
int D_004A19D4 = 0;
int D_004A19D8 = 0;
int D_004A19DC = 0;
const char* D_004A19E0 = D_004A1408; // the last movie's two sound tracks
const char* D_004A19E4 = D_004A1408;

INCLUDE_ASM("fe/fereal", __7cRealFE);
#ifdef SKIP_ASM
cRealFE::cRealFE()
{
    mpMoviePlayer = 0;
    mMovieSkippable = false;
    mWaitRenderNum = 0;
}
#endif

INCLUDE_ASM("fe/fereal", _$_7cRealFE);
#ifdef SKIP_ASM
cRealFE::~cRealFE()
{
}
#endif

INCLUDE_ASM("fe/fereal", gainFocus__7cRealFE);
#ifdef SKIP_ASM
// D_004A19B8 (be/be.h) has the next gainFocus start from new profiles and cleared rules.

void cRealFE::gainFocus()
{
    if (D_004A19B8) {
        cBE::getBE()->newProfile(0);
        cBE::getBE()->newProfile(1);
        cBE::getBE()->newProfile(2);
        MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
        D_004A19B8 = false;
    }
    mMovieSkippable = false;
    mWaitRenderNum = 0;
    cBE::setState(0);
    cGraphicsMan::TheGraphicsMan->UploadTextures();
    SSXApp->FELocale->unloadOV();
    cDepthFog::Enable() = 0;
    cScreenTint::Enable() = 0;
    cLightGlow::Enable() = 0;
    cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    gFlowState.setNumStates(0x56);
    loadStartState();
}
#endif

INCLUDE_ASM("fe/fereal", load__7cRealFE);
#ifdef SKIP_ASM
void cRealFE::load()
{
    cAppMan::TheAppMan->LoadTimer.startload(3.5f);
    cAppMan::TheAppMan->LoadTimer.setnextpercent(20.0f);
    cBEBoltInterface* bolts = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(static_cast<eBE_Interface>(9)));
    bolts->func_0014BD78();
    bolts->func_0014AF10();
    SSXApp->FELocale->loadFE();
    cAppMan::TheAppMan->LoadTimer.setnextpercent(50.0f);
    cGraphicsMan::TheGraphicsMan->InitTextures(0);
    const char path[11] = "data/ui/fe";
    mpUIEngine->loadFile(path);
    cAppMan::TheAppMan->LoadTimer.setnextpercent(75.0f);
    func_001A2B00();
    mBoltFiles.func_0019CE68();
    mRiders.init();
    cRealFE* apt = SSXApp->m_pAptFE;
    tPose pose;
    pose.P = t4Vector(0.0f, 0.0f, -195.0f, 0.0f);
    pose.Q = t4Vector(0.0f, 1.0f, 0.0f, 1.0f);
    cSimpleCamera* camera = &apt->mCamera;
    camera->Pose = pose;
    camera->update();
    cAppMan::TheAppMan->LoadTimer.setnextpercent(99.0f);
    mpUIEngine->setInput(new ("FEUIInput", 0, 0) cFEInput());
    cFECustom* custom = new ("FEUICustom", 0, 0) cFECustom(mpUIEngine);
    mpUIEngine->mpCustomInterface = custom;
    tUnknownFEUISound* sound = new ("FEUISound", 0, 0) tUnknownFEUISound();
    cSSXApp* app = SSXApp;
    mpUIEngine->mpSound = sound;
    cUILocaleInterface* locale = app->FELocale;
    mpUIEngine->mpLocaleInterface = locale;
    cUIFontInterface* font = app->FontInterface;
    mpUIEngine->mpFontInterface = font;
    cIrradianceDataBase::TheDataBase.Load();
    cAudioInterface::bxAudio()->FrontEndLoad();
}
#endif

INCLUDE_ASM("fe/fereal", loseFocus__7cRealFE);
#ifdef SKIP_ASM
// Once the fade is done, drops the movie player and the front end's flow state.
bool cRealFE::loseFocus()
{
    if (!cFadeScreen::loseFocus()) {
        return false;
    }
    if (mpMoviePlayer) {
        delete mpMoviePlayer;
        mpMoviePlayer = 0;
    }
    mMovieSkippable = false;
    mMovieList = 0;
    mWaitRenderNum = 0;
    gFlowState.purge();
    return true;
}
#endif

INCLUDE_ASM("fe/fereal", purge__7cRealFE);
#ifdef SKIP_ASM
void cRealFE::purge()
{
    cGraphicsMan::TheGraphicsMan->FlushRenderer();
    purgeCharAnimations();
    mRiders.purge();
    mBoltFiles.func_0019CF40();
    cIrradianceDataBase::TheDataBase.Purge();
    SSXApp->m_pAptFE = 0;
    SSXApp->DebugFE = 0;
    cAudioInterface::bxAudio()->FrontEndPurge();
}
#endif

INCLUDE_ASM("fe/fereal", render__7cRealFE);
#ifdef SKIP_ASM
// Draws the front end: a fade or the playing movie if one is up, a black screen while movies are still queued,
// otherwise the riders and the UI.
bool cRealFE::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady()) {
        return false;
    }
    if (mWaitRenderNum) {
        mWaitRenderNum--;
    }
    if (drawFade()) {
        cGraphicsMan::TheGraphicsMan->DrawFrame();
        return true;
    }
    if (mpMoviePlayer) {
        mpMoviePlayer->asyncRender(false);
        cGraphicsMan::TheGraphicsMan->DrawFrame();
        return true;
    }
    if (mMovieList) {
        float width = cGraphicsMan::TheGraphicsMan->GetScreenWidth();
        float height = cGraphicsMan::TheGraphicsMan->GetScreenHeight();
        cGraphicsMan::TheGraphicsMan->PushViewport();
        cGraphicsMan::TheGraphicsMan->PushView();
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, width, height, 0.0f, 1.0f, false, false);
        cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(9);
        tUnknownMenuVertex vertices[4];
        for (int i = 0; i < 4; i++) {
            vertices[i].A = 128;
            vertices[i].R = 0;
            vertices[i].G = 0;
            vertices[i].B = 0;
            vertices[i].Uv.z = 1.0f;
        }
        t4Vector position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        position.w = 1.0f;
        vertices[0].Position = position;
        position.x = 0.0f;
        position.y = width;
        position.z = 0.0f;
        vertices[1].Position = position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = height;
        vertices[2].Position = position;
        position.x = 0.0f;
        position.y = width;
        position.z = height;
        vertices[3].Position = position;
        cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
        cGraphicsMan::TheGraphicsMan->PopViewport();
        cGraphicsMan::TheGraphicsMan->PopView();
        cGraphicsMan::TheGraphicsMan->PopDrawState();
        cGraphicsMan::TheGraphicsMan->DrawFrame();
        return true;
    }
    cGraphicsMan::TheGraphicsMan->PushViewport();
    cGraphicsMan::TheGraphicsMan->PushView();
    cGraphicsMan::TheGraphicsMan->SetViewportPerspective(mCamera.View, mCamera.Near, mCamera.Far);
    cGraphicsMan::TheGraphicsMan->SetView(mCamera.CamMat);
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->SetDefaultDrawState();
    cGraphicsMan::TheGraphicsMan->SetDepthMask(0);
    cGraphicsMan::TheGraphicsMan->SetPixelTest(1, 3, 13);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(21);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(5);
    mpUIEngine->render3D();
    mRiders.render();
    cGraphicsMan::TheGraphicsMan->PopDrawState();
    cGraphicsMan::TheGraphicsMan->PopView();
    cGraphicsMan::TheGraphicsMan->PopViewport();
    mpUIEngine->render2D();
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    cAudioInterface::bxAudio()->Update(0.02f, false);
    return true;
}
#endif

INCLUDE_ASM("fe/fereal", update__7cRealFE);
#ifdef SKIP_ASM
// Starts and runs the movies the front end was asked to play; without one, updates the UI and the scene.
void cRealFE::update()
{
    if (mWaitRenderNum != 0) {
        return;
    }
    cFadeScreen::update();
    if (mpMoviePlayer == 0 && mMovieList != 0) {
        mpMoviePlayer = new ("MoviePlayer", 0x100, 0) cMoviePlayer;
        cAudioInterface::bxAudio()->GetMusicSys()->func_002B3A70();
        tMoviePlayOptions options;
        options.SetDefaults();
        mMovieSkippable = false;
        if (mMovieList & 1) {
            options.sVideoFileName = D_00441248[0];
            mMovieList &= ~1u;
            D_004A19D0 = 1;
        } else if (mMovieList & 2) {
            options.sVideoFileName = D_00441248[1];
            mMovieList &= ~2u;
            D_004A19D0 = 2;
        } else if (mMovieList & 4) {
            cBE::getBE()->getInterface(kInt_Option);
            int language = cBEOptionInterface::mOption.iLanguage;
            if (language == 0 && cAudioInterface::bxAudio()->func_00289DE0()) {
                options.sVideoFileName = D_00441248[2];
                options.sAudioFileName = D_004A19E0;
            } else {
                options.sVideoFileName = D_00441248[3];
                options.sAudioFileName = D_004A19E4;
            }
            mMovieList &= ~4u;
            D_004A19D0 = 4;
            mMovieSkippable = true;
        }
        options.bSoundOn = true;
        mpMoviePlayer->init(options);
        mpMoviePlayer->asyncPlay();
    }
    if (mpMoviePlayer != 0) {
        bool finished = mpMoviePlayer->mbMovieFinished;
        if (!finished) {
            mpMoviePlayer->asyncUpdate();
            if (mMovieSkippable) {
                for (int i = 0; i < 2; i++) {
                    cInput* input = SSXApp->Inputs[i];
                    if (input->isActive()
                        && (input->getState(kIS_UIStart)
                            || input->getState(kIS_UINext))) {
                        finished = true;
                        break;
                    }
                }
            }
        }
        if (finished) {
            delete mpMoviePlayer;
            mWaitRenderNum = 1;
            mpMoviePlayer = 0;
            mMovieSkippable = false;
            if (mMovieList == 0) {
                func_002B3A98(cAudioInterface::bxAudio()->GetMusicSys());
            }
        }
    } else {
        if (!SSXApp->isLoading()) {
            mpUIEngine->update();
        } else {
            IsEnding = 1;
        }
        cSimpleCamera& camera = mCamera;
        camera.update();
        mBoltFiles.func_0019D250();
        mRiders.update();
        if (SSXApp->FEAsyncManager != 0) {
            SSXApp->FEAsyncManager->Update();
        }
        if (EnableOnline) {
            ConnMan.func_00263828();
            GameConnMan.func_00263CF0();
            if (LobbyMan::mLobbyMan != 0) {
                LobbyMan::mLobbyMan->func_0025AC50();
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fereal", func_001A2B00__7cRealFE);
#ifdef SKIP_ASM
void cRealFE::func_001A2B00()
{
    int handle;
    FILESYS_addbigsync("data/char/anm.big", 0, 100, &handle);
    for (int i = 0; i < 1; i++) {
        cAdfDataSource* source = new ("AdfDataSourceFE", 0, 0) cAdfDataSource(D_004A19C0[i]);
        cAnimDataBase::TheAnimDataBase->DataSources[static_cast<unsigned char>(i)] = source;
        cGameAnimMap::TheGameAnimMap->addSource(i, source);
    }
    cGameAnimMap::TheGameAnimMap->testResolve();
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

INCLUDE_ASM("fe/fereal", loadStartState__7cRealFE);
#ifdef SKIP_ASM
// Pushes the background and the screen the front end starts on: the title, the lodge (after a race) or the online
// login again (after an online race, which also shuts the session down).
void cRealFE::loadStartState()
{
    cFEStateBackground* background = new ("cFEStateBackground", 0, 0) cFEStateBackground(mpUIEngine);
    background->onCreateScreen();
    mpUIEngine->getStateStack()->pushExplicit(background);
    switch (mStartState) {
    case 0: {
        D_004A19D8 = 0;
        cFEStateTitle* title = new ("cFEStateTitle", 0, 0) cFEStateTitle(mpUIEngine);
        mpUIEngine->getStateStack()->push(title);
        break;
    }
    case 0x27: {
        D_004A19D8 = 1;
        cFEStateLodge* lodge = new ("cFEStateLodge", 0, 0) cFEStateLodge(mpUIEngine);
        mpUIEngine->getStateStack()->push(lodge);
        mStartState = 0;
        break;
    }
    case 0x34: {
        D_004A19D8 = 0;
        cFEStateRelogin* relogin = new ("cFEStateRelogin", 0, 0) cFEStateRelogin(mpUIEngine);
        mpUIEngine->getStateStack()->push(relogin);
        cCommSystem::mCommSystem->closeChannel(cGameComm::mGameComm->mChannel);
        func_00266E88(D_004A33F4);
        func_00266DF8(D_004A33F4);
        LobbyMan::mLobbyMan->func_0025B6D8(1);
        static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network))->restoreCharProfile(0);
        cBE::getBE()->newProfile(1);
        cBE::getBE()->newProfile(2);
        mStartState = 0;
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fereal", __17tUnknownFEUISound);
#ifdef SKIP_ASM
tUnknownFEUISound::tUnknownFEUISound()
{
    Unknown04 = 0;
}
#endif

// Plays a menu sound through cSSXAudio (cSSXAudio::MenuSound).
INCLUDE_RODATA("fe/fereal", D_00461278);

INCLUDE_RODATA("fe/fereal", D_00461288);

INCLUDE_RODATA("fe/fereal", D_00461298);

INCLUDE_RODATA("fe/fereal", D_004612A8);

INCLUDE_RODATA("fe/fereal", D_004612B8);

INCLUDE_RODATA("fe/fereal", D_004612D0);

INCLUDE_RODATA("fe/fereal", D_004612E8);

INCLUDE_RODATA("fe/fereal", D_00461308);

INCLUDE_RODATA("fe/fereal", D_00461320);

INCLUDE_RODATA("fe/fereal", D_00461330);

INCLUDE_RODATA("fe/fereal", D_00461348);

INCLUDE_RODATA("fe/fereal", D_00461358);

INCLUDE_RODATA("fe/fereal", D_00461370);

INCLUDE_ASM("fe/fereal", playSound__17tUnknownFEUISoundi);
#ifdef SKIP_ASM
void tUnknownFEUISound::playSound(int sound)
{
    switch (sound) {
    case 1:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FELeftRight);
        break;
    case 2:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEUpDown);
        break;
    case 3:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEBack);
        break;
    case 4:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEError);
        break;
    case 5:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEForward);
        break;
    case 6:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEForward);
        break;
    }
}
#endif
