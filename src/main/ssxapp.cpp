#include "common.h"
#include "realmem.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "bx/hashname.h"
#include "sound/audiointerface.h"
#include "be/beintnewrace.h"
#include "ai/rideranim.h"
#include "animation/animdatabase.h"
#include "animation/gameanimmap.h"
#include "input/input.h"
#include "input/inputparse.h"
#include "input/inputmap.h"
#include "bx/memman.h"
#include "fe/fereal.h"
#include "fe/debugfe.h"
#include "fe/fepopup.h"
#include "main/memcard.h"
#include "input/padcache.h"
#include "input/inputpad.h"
#include "network/commsystem.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "fe/felocale.h"
#include "fe/feasyncfile.h"
#include "ui/uiengine.h"
#include "scripter/ssxscriptengine.h"
#include "render/graphicsman.h"
#include "util/consoleconfig.h"
#include "sound/icepick/worldtriggermanager.h"
#include "sound/ssxaudio.h"
#include "filesys.h"
#include "main/loadscreens.h"
#include "render/lightman.h"
#include "render/bezierman.h"
#include "shape.h"
#include "main/prestartscreen.h"
#include <string.h>
#include <stdio.h>
#include "bx/ps2main.h"
#include "thread.h"
#include "libmrpc.h"
#include "dirtysock.h"
#include "online/usbkeyboard.h"
#include "render/rendertoggles.h"

// Set when the command line turns the HUD off.

// The 2D renderer object (one byte; created here, its class isn't named yet).
extern void* G2D;
// The load icon's embedded shape file (this unit's .rodata, below).
extern const unsigned char kLoadIconShape[0x7E0]; // descriptive name

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A28B0[] = "load";
char D_004A28B8[] = "Spin";
char D_004A28C0[] = "Flip";
char D_004A28C8[] = "Tweak";
char D_004A28D0[] = "Trick1";
char D_004A28D8[] = "Trick2";
char D_004A28E0[] = "Trick3";
char D_004A28E8[] = "Trick4";
char D_004A28F0[] = "Trick5";
char D_004A28F8[] = "Trick6";
char D_004A2900[] = "Trick7";
char D_004A2908[] = "Trick8";
char D_004A2910[] = "Trick9";
char D_004A2918[] = "Trick10";
char D_004A2920[] = "Trick11";
char D_004A2928[] = "Trick12";
char D_004A2930[] = "Trick13";
char D_004A2938[] = "Trick14";
char D_004A2940[] = "Trick15";
char D_004A2948[] = "MenuKey";
char D_004A2950[] = "MenuUp";
char D_004A2958[] = "NISSkip";
char D_004A2960[] = "UIStart";
char D_004A2968[] = "UIUp";
char D_004A2970[] = "UIDown";
char D_004A2978[] = "UILeft";
char D_004A2980[] = "UIRight";
char D_004A2988[] = "UIUp2";
char D_004A2990[] = "UIDown2";
char D_004A2998[] = "UILeft2";
char D_004A29A0[] = "UINext";
char D_004A29A8[] = "UIMisc";
char D_004A29B0[] = "track";
char D_004A29B8[] = "realfe";
char D_004A29C0[] = "nohud";
#endif
#ifdef SKIP_ASM
const char* kpModelBigFile = "data/char/mdlps2.big";
const char* kpRewardsBigFile = "data/char/rwrdps2.big";
#else
// The asm build has the strings in this unit's .rodata block D_0047A888 (INCLUDE_RODATA below, where retail has
// them); literals here would put them in .rodata a second time, at the wrong place.
extern char D_0047A888[];
const char* kpModelBigFile = D_0047A888 + 0x18;
const char* kpRewardsBigFile = D_0047A888 + 0x30;
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A29D0[] = "Input";
char D_004A29D8[] = "fefont";
char D_004A29E0[] = "hudfont";
#endif
#ifndef SKIP_ASM
char D_004A29E8[] = "";
#endif
bool EnableOnline = true;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A29F0[] = ";1";
char D_004A29F8[] = "PPP.IRX";
#endif

// This unit's .data: the texture big files initload adds (names in this unit's .rodata).
#ifdef SKIP_ASM
const char* kTextureBigFileNames[11] = {
    "data/char/mobytxp.big",
    "data/char/kaoritxp.big",
    "data/char/allegtxp.big",
    "data/char/mactxp.big",
    "data/char/zoetxp.big",
    "data/char/grifftxp.big",
    "data/char/elisetxp.big",
    "data/char/natetxp.big",
    "data/char/psymotxp.big",
    "data/char/viggotxp.big",
    "data/char/othertxp.big",
};
#else
// The asm build has the names as INCLUDE_RODATA lines below, where retail has them.
extern char D_00479938[];
extern char D_00479950[];
extern char D_00479968[];
extern char D_00479980[];
extern char D_00479998[];
extern char D_004799B0[];
extern char D_004799C8[];
extern char D_004799E0[];
extern char D_004799F8[];
extern char D_00479A10[];
extern char D_00479A28[];
const char* kTextureBigFileNames[11] = {
    D_00479938, D_00479950, D_00479968, D_00479980, D_00479998, D_004799B0,
    D_004799C8, D_004799E0, D_004799F8, D_00479A10, D_00479A28,
};
#endif

INCLUDE_ASM("main/ssxapp", __7cSSXApp);
#ifdef SKIP_ASM
cSSXApp::cSSXApp()
{
    mAudioBigFile = 0;
    mMusicBigFile = 0;
    mMusic2BigFile = 0;
    mSpeechBigFile = 0;
    mScriptDataBigFile = 0;
    mModelBigFile = 0;
    for (int i = 0; i < 11; i++) {
        mTextureBigFile[i] = 0;
    }
    mRewardsBigFile = 0;
    AutoLobby = 0;
    Unknown68 = 0;
    Unknown6C = 0;
    Unknown70 = 0;
    UseRealFE = true;
    ShowHUD = 1;
    MEM_fill(InputPads, 0, sizeof(InputPads));
    MEM_fill(InputMaps, 0, sizeof(InputMaps));
    MEM_fill(Inputs, 0, sizeof(Inputs));
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cPadCache* PadCache = 0;
cSSXScriptEngine* ScriptEngine = 0;
cSSXApp* SSXApp = 0;
void* G2D = 0;
#endif

INCLUDE_ASM("main/ssxapp", init__7cSSXAppiPPc);
#ifdef SKIP_ASM
// Sets up the application: the core managers, the input pads, the load icon and indicator, then queues the
// pre-start screen and creates the async front-end loader.
void cSSXApp::init(int ac, char** av)
{
    SSXApp = this;
    ConsoleConfig = cConsoleConfig::construct();
    // volatile: retail keeps the new cache pointer in a stack slot across init().
    cPadCache* volatile padCache = new ("PadCache", 0, 0) cPadCache;
    padCache->init();
    PadCache = padCache;
    cGraphicsMan::TheGraphicsMan = cGraphicsMan::construct();
    cGraphicsMan::TheGraphicsMan->Init();
    cLightMan::construct();
    cBezierMan::construct();
    G2D = new ("2DRender", 0, 0) char;
    for (int i = 0; i < 2; i++) {
        InputPads[i] = new ("InputPad", 0, 0) cInputPad;
    }
    Game = 0;
    DebugFE = 0;
    m_pAptFE = 0;
    parseCommandLine(ac, av);
    cGraphicsMan::TheGraphicsMan->InitTextures(0x100);
    SSXApp->LoadIconTextureID = cGraphicsMan::TheGraphicsMan->AddTexture(
        SHAPE_locate(const_cast<unsigned char*>(kLoadIconShape), "load"), "loadicon", GM_TEXTYPE_DYNAMIC, true, -1);
    cGraphicsMan::TheGraphicsMan->UploadTextures();
    LoadIndicator = new ("LoadIndicator", 0, 0) cLoadIndicator;
    setNextModule(new ("PreStartScreen", 0x100, 0) cPreStartScreen);
    GameModeMan = cGameModeMan::getGM();
    FEAsyncManager = new ("FEAsyncManager", 0, 0) cFEAsyncManager;
    FEAsyncManager->Init();
}
#endif

INCLUDE_ASM("main/ssxapp", loadInputMap__7cSSXAppPCc);
#ifdef SKIP_ASM
// Loads an input map file and compiles every game action from it by name.
cInputMap* cSSXApp::loadInputMap(const char* fn)
{
    cInputPreProcessor loader;
    int size;
    char* data = loader.loadFileSize(fn, &size);
    cInputMap* map = new ("InputMap", 0, 0) cInputMap;
    map->init(kIS_Num);
    map->loadMapFile(data, size);
    delete[] data;
    map->compileMap(kIS_CruiseTurn, "CruiseTurn");
    map->compileMap(kIS_CruiseCrouch, "CruiseCrouch");
    map->compileMap(kIS_CruiseBrake, "CruiseBrake");
    map->compileMap(kIS_BoardPress, "BoardPress");
    map->compileMap(kIS_BoardPivot, "BoardPivot");
    map->compileMap(kIS_AttackLeft, "AttackLeft");
    map->compileMap(kIS_AttackRight, "AttackRight");
    map->compileMap(kIS_PrewindTurn, "PrewindTurn");
    map->compileMap(kIS_PrewindSpin, "PrewindSpin");
    map->compileMap(kIS_PrewindFlip, "PrewindFlip");
    map->compileMap(kIS_AirAdjRotFB, "AirAdjRotFB");
    map->compileMap(kIS_AirAdjRotLR, "AirAdjRotLR");
    map->compileMap(kIS_LateSpin, "LateSpin");
    map->compileMap(kIS_RailSpin, "RailSpin");
    map->compileMap(kIS_Spin, "Spin");
    map->compileMap(kIS_Flip, "Flip");
    map->compileMap(kIS_WipeoutRecover, "WipeoutRecover");
    map->compileMap(kIS_JumpPressed, "JumpPressed");
    map->compileMap(kIS_JumpHeld, "JumpHeld");
    map->compileMap(kIS_BoostPressed, "BoostPressed");
    map->compileMap(kIS_BoostHeld, "BoostHeld");
    map->compileMap(kIS_Tweak, "Tweak");
    map->compileMap(kIS_OllieHeld, "OllieHeld");
    map->compileMap(kIS_RailBalance, "RailBalance");
    map->compileMap(kIS_HandplantBalance, "HandplantBalance");
    map->compileMap(kIS_Handplant, "Handplant");
    map->compileMap(kIS_GateAnticipate, "GateAnticipate");
    map->compileMap(kIS_UberGrind1, "UberGrind1");
    map->compileMap(kIS_UberGrind2, "UberGrind2");
    map->compileMap(kIS_UberGrind3, "UberGrind3");
    map->compileMap(kIS_UberGrind4, "UberGrind4");
    map->compileMap(kIS_Trick1, "Trick1");
    map->compileMap(kIS_Trick2, "Trick2");
    map->compileMap(kIS_Trick3, "Trick3");
    map->compileMap(kIS_Trick4, "Trick4");
    map->compileMap(kIS_Trick5, "Trick5");
    map->compileMap(kIS_Trick6, "Trick6");
    map->compileMap(kIS_Trick7, "Trick7");
    map->compileMap(kIS_Trick8, "Trick8");
    map->compileMap(kIS_Trick9, "Trick9");
    map->compileMap(kIS_Trick10, "Trick10");
    map->compileMap(kIS_Trick11, "Trick11");
    map->compileMap(kIS_Trick12, "Trick12");
    map->compileMap(kIS_Trick13, "Trick13");
    map->compileMap(kIS_Trick14, "Trick14");
    map->compileMap(kIS_Trick15, "Trick15");
    map->compileMap(kIS_ResetPath, "ResetPath");
    map->compileMap(kIS_CameraActivate, "CameraActivate");
    map->compileMap(kIS_CameraTurn, "CameraTurn");
    map->compileMap(kIS_CameraPitch, "CameraPitch");
    map->compileMap(kIS_CameraMove, "CameraMove");
    map->compileMap(kIS_CameraStrafe, "CameraStrafe");
    map->compileMap(kIS_CameraBoost, "CameraBoost");
    map->compileMap(kIS_CameraInGameTurn, "CameraInGameTurn");
    map->compileMap(kIS_CameraInGamePitch, "CameraInGamePitch");
    map->compileMap(kIS_CameraInGameZoom, "CameraInGameZoom");
    map->compileMap(kIS_CameraInGameNext, "CameraInGameNext");
    map->compileMap(kIS_CameraNextStatCam, "CameraNextStatCam");
    map->compileMap(kIS_CameraPrevStatCam, "CameraPrevStatCam");
    map->compileMap(kIS_CameraGoToStatCam, "CameraGoToStatCam");
    map->compileMap(kIS_MenuButton, "MenuButton");
    map->compileMap(kIS_MenuKey, "MenuKey");
    map->compileMap(kIS_MenuLeft, "MenuLeft");
    map->compileMap(kIS_MenuRight, "MenuRight");
    map->compileMap(kIS_MenuUp, "MenuUp");
    map->compileMap(kIS_MenuDown, "MenuDown");
    map->compileMap(kIS_MenuLeftShift, "MenuLeftShift");
    map->compileMap(kIS_MenuRightShift, "MenuRightShift");
    map->compileMap(kIS_EditorHelp, "EditorHelp");
    map->compileMap(kIS_EditorCursorSnap, "EditorCursorSnap");
    map->compileMap(kIS_EditorRotateLeft, "EditorRotateLeft");
    map->compileMap(kIS_EditorRotateRight, "EditorRotateRight");
    map->compileMap(kIS_EditorRotateUp, "EditorRotateUp");
    map->compileMap(kIS_EditorRotateDown, "EditorRotateDown");
    map->compileMap(kIS_EditorRotateHold, "EditorRotateHold");
    map->compileMap(kIS_EditorZoomIn, "EditorZoomIn");
    map->compileMap(kIS_EditorZoomOut, "EditorZoomOut");
    map->compileMap(kIS_EditorModeOrient, "EditorModeOrient");
    map->compileMap(kIS_EditorModeSlow, "EditorModeSlow");
    map->compileMap(kIS_EditorModeFast, "EditorModeFast");
    map->compileMap(kIS_EditorModeFaster, "EditorModeFaster");
    map->compileMap(kIS_EditorModeLeft, "EditorModeLeft");
    map->compileMap(kIS_EditorModeRight, "EditorModeRight");
    map->compileMap(kIS_EditorModeUp, "EditorModeUp");
    map->compileMap(kIS_EditorModeDown, "EditorModeDown");
    map->compileMap(kIS_EditorTeleportAI, "EditorTeleportAI");
    map->compileMap(kIS_PEAddEvent, "PEAddEvent");
    map->compileMap(kIS_PEStartPath, "PEStartPath");
    map->compileMap(kIS_PEMoveNode, "PEMoveNode");
    map->compileMap(kIS_PEDeleteNode, "PEDeleteNode");
    map->compileMap(kIS_PEWaitForNoInput, "PEWaitForNoInput");
    map->compileMap(kIS_CVToggleDisplayMode, "CVToggleDisplayMode");
    map->compileMap(kIS_CVMoveCursor, "CVMoveCursor");
    map->compileMap(kIS_CVTriggerHeld, "CVTriggerHeld");
    map->compileMap(kIS_CVTriggerReleased, "CVTriggerReleased");
    map->compileMap(kIS_CVMoveModelChangeAxis, "CVMoveModelChangeAxis");
    map->compileMap(kIS_CVMoveModelToggle, "CVMoveModelToggle");
    map->compileMap(kIS_CVMoveModelCancel, "CVMoveModelCancel");
    map->compileMap(kIS_CVEditModelSelect, "CVEditModelSelect");
    map->compileMap(kIS_CVEditModelHideMenu, "CVEditModelHideMenu");
    map->compileMap(kIS_CVEditModelZeroValue, "CVEditModelZeroValue");
    map->compileMap(kIS_FEAdvance, "FEAdvance");
    map->compileMap(kIS_ReplayExit, "ReplayExit");
    map->compileMap(kIS_ReplayPlay, "ReplayPlay");
    map->compileMap(kIS_ReplayFForward, "ReplayFForward");
    map->compileMap(kIS_ReplayFBackward, "ReplayFBackward");
    map->compileMap(kIS_ReplayStepForward, "ReplayStepForward");
    map->compileMap(kIS_ReplayStepSlow, "ReplayStepSlow");
    map->compileMap(kIS_ReplayCycleCamera, "ReplayCycleCamera");
    map->compileMap(kIS_ReplayDebugLoad, "ReplayDebugLoad");
    map->compileMap(kIS_ReplayDebugSave, "ReplayDebugSave");
    map->compileMap(kIS_NISSkip, "NISSkip");
    map->compileMap(kIS_UIStart, "UIStart");
    map->compileMap(kIS_UISelect, "UISelect");
    map->compileMap(kIS_UIUp, "UIUp");
    map->compileMap(kIS_UIDown, "UIDown");
    map->compileMap(kIS_UILeft, "UILeft");
    map->compileMap(kIS_UIRight, "UIRight");
    map->compileMap(kIS_UIUp2, "UIUp2");
    map->compileMap(kIS_UIDown2, "UIDown2");
    map->compileMap(kIS_UILeft2, "UILeft2");
    map->compileMap(kIS_UIRight2, "UIRight2");
    map->compileMap(kIS_UINext, "UINext");
    map->compileMap(kIS_UIPrevious, "UIPrevious");
    map->compileMap(kIS_UIOption, "UIOption");
    map->compileMap(kIS_UIMisc, "UIMisc");
    map->compileMap(kIS_UIRShift1, "UIRShift1");
    map->compileMap(kIS_UIRShift2, "UIRShift2");
    map->compileMap(kIS_UILShift1, "UILShift1");
    map->compileMap(kIS_UILShift2, "UILShift2");
    map->compileMap(kIS_UIRShift1Held, "UIRShift1Held");
    map->compileMap(kIS_UIRShift2Held, "UIRShift2Held");
    map->compileMap(kIS_UILShift1Held, "UILShift1Held");
    map->compileMap(kIS_UILShift2Held, "UILShift2Held");
    map->compileMap(kIS_UICheatMode, "UICheatMode");
    map->compileMap(kIS_UICheatUp, "UICheatUp");
    map->compileMap(kIS_UICheatDown, "UICheatDown");
    map->compileMap(kIS_UICheatLeft, "UICheatLeft");
    map->compileMap(kIS_UICheatRight, "UICheatRight");
    map->compileMap(kIS_UICheatButton1, "UICheatButton1");
    map->compileMap(kIS_UICheatButton2, "UICheatButton2");
    map->compileMap(kIS_UICheatButton3, "UICheatButton3");
    map->compileMap(kIS_UICheatButton4, "UICheatButton4");
    map->compileMap(kIS_UICheatAnyKey, "UICheatAnyKey");
    map->compileMap(kIS_UICamZoom, "UICamZoom");
    map->compileMap(kIS_UICamRotate, "UICamRotate");
    map->compileMap(kIS_UICamPan, "UICamPan");
    map->compileMap(kIS_UIUpHeld, "UIUpHeld");
    map->compileMap(kIS_UIDownHeld, "UIDownHeld");
    map->compileMap(kIS_UILeftHeld, "UILeftHeld");
    map->compileMap(kIS_UIRightHeld, "UIRightHeld");
    map->compileMap(kIS_UINextHeld, "UINextHeld");
    map->compileMap(kIS_UIPreviousHeld, "UIPreviousHeld");
    map->compileMap(kIS_UIOptionHeld, "UIOptionHeld");
    map->compileMap(kIS_UIMiscHeld, "UIMiscHeld");
    map->compileMap(kIS_UINextReleased, "UINextReleased");
    map->compileMap(kIS_UIPreviousReleased, "UIPreviousReleased");
    map->compileMap(kIS_UIOptionReleased, "UIOptionReleased");
    map->compileMap(kIS_UIMiscReleased, "UIMiscReleased");
    map->compileMap(kIS_ScriptMenuKey, "ScriptMenuKey");
    map->compileMap(kIS_ScriptEditHelp, "ScriptEditHelp");
    map->compileMap(kIS_ScriptEditHeadingDelta, "ScriptEditHeadingDelta");
    map->compileMap(kIS_ScriptEditPitchDelta, "ScriptEditPitchDelta");
    map->compileMap(kIS_ScriptEditFOVDelta, "ScriptEditFOVDelta");
    map->compileMap(kIS_ScriptEditRollDelta, "ScriptEditRollDelta");
    map->compileMap(kIS_ScriptEditJitterDelta, "ScriptEditJitterDelta");
    map->compileMap(kIS_ScriptEditJitterRollDelta, "ScriptEditJitterRollDelta");
    map->compileMap(kIS_ScriptEditManualForwardMove, "ScriptEditManualForwardMove");
    map->compileMap(kIS_ScriptEditManualSideMove, "ScriptEditManualSideMove");
    map->compileMap(kIS_ScriptEditManualUpMove, "ScriptEditManualUpMove");
    map->compileMap(kIS_ScriptEditTargetForwardMove, "ScriptEditTargetForwardMove");
    map->compileMap(kIS_ScriptEditTargetSideMove, "ScriptEditTargetSideMove");
    map->compileMap(kIS_ScriptEditTargetUpMove, "ScriptEditTargetUpMove");
    map->compileMap(kIS_ScriptEditTargetCamDistDelta, "ScriptEditTargetCamDistDelta");
    map->compileMap(kIS_ScriptEditSubjectLeadDistDelta, "ScriptEditSubjectLeadDistDelta");
    map->compileMap(kIS_ScriptEditSubjectLeadHeightDelta, "ScriptEditSubjectLeadHeightDelta");
    map->compileMap(kIS_ScriptEditSubjectMoveCamForward, "ScriptEditSubjectMoveCamForward");
    map->compileMap(kIS_ScriptEditAlgoLeadDistDelta, "ScriptEditAlgoLeadDistDelta");
    map->compileMap(kIS_ScriptEditAlgoLeadHeightDelta, "ScriptEditAlgoLeadHeightDelta");
    map->compileMap(kIS_ScriptEditAlgoCamDistDelta, "ScriptEditAlgoCamDistDelta");
    map->compileMap(kIS_ScreenCapture, "ScreenCapture");
    map->compileMap(kIS_VideoCapture, "VideoCapture");
    map->compileMap(kIS_NetRiderAnalyzerToggle, "NetRiderAnalyzerToggle");
    map->compileMap(kIS_MemCardKey, "MemCardKey");
    map->compileMap(kIS_TestCameraFB, "TestCameraFB");
    map->compileMap(kIS_TestCameraLR, "TestCameraLR");
    map->compileMap(kIS_TestCameraOnOff, "TestCameraOnOff");
    map->compileMap(kIS_ChaseCamZoom, "ChaseCamZoom");
    map->compileMap(kIS_ChaseCamLR, "ChaseCamLR");
    map->compileMap(kIS_ChaseCam, "ChaseCam");
    map->compileMap(kIS_ChaseManualCamHeading, "ChaseManualCamHeading");
    map->compileMap(kIS_ChaseManualCamPitch, "ChaseManualCamPitch");
    map->compileMap(kIS_ChaseManualCamStrafe, "ChaseManualCamStrafe");
    map->compileMap(kIS_ChaseManualCamForward, "ChaseManualCamForward");
    map->compileMap(kIS_ChaseManualCamFast, "ChaseManualCamFast");
    map->compileMap(kIS_TestTerrainType, "TestTerrainType");
    map->compileMap(kIS_MissionDebugPlay, "MissionDebugPlay");
    map->compileMap(kIS_MissionDebugPreview, "MissionDebugPreview");
    map->compileMap(kIS_MissionDebugRecord, "MissionDebugRecord");
    map->compileMap(kIS_MissionDebugAnyPressed, "MissionDebugAnyPressed");
    map->compileMap(kIS_VoipOnOff, "VoipOnOff");
    map->compileMap(kIS_ConsoleReset, "ConsoleReset");
    map->compileMap(kIS_ReplayMenuUp, "ReplayMenuUp");
    map->compileMap(kIS_ReplayMenuDown, "ReplayMenuDown");
    map->compileMap(kIS_ReplayTimeLine, "ReplayTimeLine");
    map->purgeMapFile();
    return map;
}
#endif

INCLUDE_ASM("main/ssxapp", parseCommandLine__7cSSXAppiPPc);
#ifdef SKIP_ASM
// Reads -track <path>, -username <name>, -password <word>, -realfe, -nohud and -autolobby.
void cSSXApp::parseCommandLine(int ac, char** av)
{
    for (int i = 1; i < ac; i++) {
        if (av[i][0] == '-') {
            char* option = av[i] + 1;
            if (strcasecmp(option, "track") == 0) {
                if (++i >= ac) {
                    break;
                }
                cBXString track(av[i]);
                int slash = track.reverseFind('/');
                int backslash = track.reverseFind('\\');
                int colon = track.reverseFind(':');
                int separator = (colon >? backslash) >? slash;
                if (separator >= 0) {
                    track = track.right(track.length() - separator - 1);
                }
                int dot = track.find('.', 0);
                if (dot >= 0) {
                    track = track.left(dot);
                }
                CommandLineTrack = track;
            } else if (strcasecmp(option, "username") == 0) {
                if (++i >= ac) {
                    break;
                }
                UserName = av[i];
            } else if (strcasecmp(option, "password") == 0) {
                if (++i >= ac) {
                    break;
                }
                Password = av[i];
            } else if (strcasecmp(option, "realfe") == 0) {
                UseRealFE = true;
            } else if (strcasecmp(option, "nohud") == 0) {
                ShowHUD = 0;
            } else if (strcasecmp(option, "autolobby") == 0) {
                AutoLobby = 1;
            }
        }
    }
    cRenderToggles::m_DisableHUD = ShowHUD == 0;
}
#endif

INCLUDE_ASM("main/ssxapp", flush__C7cSSXApp);
#ifdef SKIP_ASM
// Flushes buffered pad input, if there is a pad cache.
int cSSXApp::flush() const
{
    if (PadCache != 0) {
        return PadCache->flush();
    }
    return 0;
}
#endif

INCLUDE_ASM("main/ssxapp", preUpdate__7cSSXApp);
#ifdef SKIP_ASM
// Feeds the next frame of buffered pad input to both pads (updateInput is inline on PS2).
bool cSSXApp::preUpdate()
{
    if (PadCache && PadCache->nextInput()) {
        if (cCommSystem::mCommSystem) {
            cCommSystem::mCommSystem->update();
        }
        if (gpUsbKeyboard) {
            gpUsbKeyboard->poll();
        }
        for (int i = 0; i < 2; i++) {
            InputPads[i]->update(PadCache->numButtons(i), PadCache->buttonValues(i));
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("main/ssxapp", timerCallback__7cSSXApp);
#ifdef SKIP_ASM
void cSSXApp::timerCallback()
{
    if (PadCache != 0) {
        PadCache->cacheInput();
    }
}
#endif

INCLUDE_ASM("main/ssxapp", getMCManager__7cSSXApp);
#ifdef SKIP_ASM
cMCOverlayManager* cSSXApp::getMCManager()
{
    return cMCOverlayManager::getManager();
}
#endif

INCLUDE_ASM("main/ssxapp", hasMCManager__7cSSXApp);
#ifdef SKIP_ASM
bool cSSXApp::hasMCManager()
{
    return cMCOverlayManager::hasManager();
}
#endif

INCLUDE_ASM("main/ssxapp", purge__7cSSXApp);
#ifdef SKIP_ASM
// Frees the application's managers and loaded big files.
void cSSXApp::purge()
{
    for (int i = 0; i < 2; i++) {
        if (InputMaps[i]) {
            operator delete(InputMaps[i]);
        }
    }
    delete FontInterface;
    FontInterface = 0;
    cPadCache* padCache = PadCache;
    PadCache = 0;
    padCache->purge();
    delete padCache;
    if (ScriptEngine) {
        ScriptEngine->DeInitOnce();
        delete ScriptEngine;
        ScriptEngine = 0;
    }
    cGraphicsMan::TheGraphicsMan->Purge();
    delete cGraphicsMan::TheGraphicsMan;
    cGraphicsMan::TheGraphicsMan = 0;
    if (mScriptDataBigFile) {
        FILESYS_delbigsync(mScriptDataBigFile, 100);
    }
    if (mModelBigFile) {
        FILESYS_delbigsync(mModelBigFile, 100);
    }
    for (int i = 0; i < 11; i++) {
        if (mTextureBigFile[i]) {
            FILESYS_delbigsync(mTextureBigFile[i], 100);
        }
    }
    if (mRewardsBigFile) {
        FILESYS_delbigsync(mRewardsBigFile, 100);
    }
    WORLDTRIGGERMANAGER_DeInit();
    SSXAUDIO_DeInit();
    if (mAudioBigFile) {
        FILESYS_delbigsync(mAudioBigFile, 100);
    }
    if (mMusicBigFile) {
        FILESYS_delbigsync(mMusicBigFile, 100);
    }
    if (mMusic2BigFile) {
        FILESYS_delbigsync(mMusic2BigFile, 100);
    }
    if (mSpeechBigFile) {
        FILESYS_delbigsync(mSpeechBigFile, 100);
    }
    if (BE) {
        BE->purgeBE();
    }
    GameModeMan->purgeGM();
    delete FEAsyncManager;
    delete ConsoleConfig;
    SSXApp = 0;
}
#endif

INCLUDE_ASM("main/ssxapp", startGameLoad__7cSSXApp);
#ifdef SKIP_ASM
// Creates the game and makes it the next module to run.
void cSSXApp::startGameLoad()
{
    Game = new ("GameModule", 0, 0) cGame;
    setNextModule(Game);
    GameModeMan = cGameModeMan::getGM();
}
#endif

INCLUDE_ASM("main/ssxapp", startFELoad__7cSSXApp);
#ifdef SKIP_ASM
// Creates the front end (the real one, or the debug menu) and makes it the next module to run.
void cSSXApp::startFELoad()
{
    cFEPopupConfirm::setUsePreFE(false);
    if (UseRealFE) {
        m_pAptFE = new ("FEModule", 0, 0) cRealFE;
        setNextModule(m_pAptFE);
    } else {
        DebugFE = new ("FEModule", 0, 0) cDebugFE;
        setNextModule(DebugFE);
    }
}
#endif

INCLUDE_ASM("main/ssxapp", initload__7cSSXApp);
#ifdef SKIP_ASM
// Adds the big files, then builds the script engine, inputs, fonts, locale, animation tables and audio.
void cSSXApp::initload()
{
    initOnline();
    if (BXFILE_exists("data/audio/music.big")) {
        FILESYS_addbigsync("data/audio/music.big", 0, 100, &mMusicBigFile);
    }
    if (BXFILE_exists("data/audio/music2.big")) {
        FILESYS_addbigsync("data/audio/music2.big", 0, 100, &mMusic2BigFile);
    }
    if (BXFILE_exists("data/audio/audio.big")) {
        FILESYS_addbigsync("data/audio/audio.big", 0, 100, &mAudioBigFile);
    }
    if (BXFILE_exists("data/audio/speech.big")) {
        FILESYS_addbigsync("data/audio/speech.big", 0, 100, &mSpeechBigFile);
    }
    loadOverlayBig();
    FILESYS_addbigsync("data/scripts/scdat.big", 0, 100, &mScriptDataBigFile);
    FILESYS_addbigsync(kpModelBigFile, 0, 100, &mModelBigFile);
    for (int i = 0; i < 11; i++) {
        FILESYS_addbigsync(kTextureBigFileNames[i], 0, 100, &mTextureBigFile[i]);
    }
    FILESYS_addbigsync(kpRewardsBigFile, 0, 100, &mRewardsBigFile);

    ScriptEngine = new ("ScriptEngine", 0, 0) cSSXScriptEngine;
    ScriptEngine->InitOnce();

    InputMaps[0] = loadInputMap("data/config/input.map");
    InputMaps[1] = loadInputMap("data/config/input2.map");
    for (int pad = 0; pad < 2; pad++) {
        Inputs[pad] = new ("Input", 0, 0) cInput(InputPads[pad], static_cast<cInputMap*>(InputMaps[0]));
    }

    FontInterface = new ("cUIFontInterface", 0, 0) cUIFontInterface;
    FontInterface->addFontEntry(0, "data/fonts/fefont.sfn", GetHashValue32("fefont"));
    FontInterface->addFontEntry(1, "data/fonts/hudfont.sfn", GetHashValue32("hudfont"));
    FontInterface->loadFonts();

    BE = cBE::getBE();
    activateBEOptions();
    initLocale();
    cRiderAnimBase::initAIAnimEventMap();
    GameAnimMap = new ("GameAnimMap", 0, 0) cGameAnimMap;
    GameAnimMap->initMap();
    AnimDataBase = new ("AnimDataBase", 0, 0) cAnimDataBase;

    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    SSXAUDIO_Init(cAudioInterface::bxAudio()->BEAudioModeToAudioMode(cBEOptionInterface::mOption.iSoundMode));
    raiseMainThreadPriority();
    cAudioInterface::bxAudio()->SetMusicVolume(option->getOptions().iRadioBigVolume);
    cAudioInterface::bxAudio()->SetSFXVolume(option->getOptions().iSFXVolume);
    cAudioInterface::bxAudio()->SetCharacterVolume(option->getOptions().iCharVolume);
    cAudioInterface::bxAudio()->SetUseDJSpeech(option->getOptions().iUseDJSpeech);
    cAudioInterface::bxAudio()->SetArcadeSFX(option->getOptions().iUseArcadeSFX);
    WORLDTRIGGERMANAGER_Init();

    if (strcmp(CommandLineTrack, "") != 0) {
        cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        newRace->commandLineTrack = static_cast<const char*>(CommandLineTrack);
    }
}
#endif

INCLUDE_ASM("main/ssxapp", initLocale__7cSSXApp);
#ifdef SKIP_ASM
// Creates the string tables if needed and loads the common one in the saved language.
void cSSXApp::initLocale()
{
    if (!FELocale) {
        FELocale = new ("FELocale", 0, 0) cFELocale;
    }
    cBEOptionInterface* pBEOption = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    FELocale->setLanguage(pBEOption->getOptions().iLanguage);
    FELocale->loadCommon();
}
#endif

INCLUDE_ASM("main/ssxapp", loadexecpurge__7cSSXApp);
#ifdef SKIP_ASM
void cSSXApp::loadexecpurge()
{
    WORLDTRIGGERMANAGER_DeInit();
    SSXAUDIO_DeInit();
    cAppMan::loadexecpurge();
    GrMan->loadexecpurge();
}
#endif

INCLUDE_ASM("main/ssxapp", activateBEOptions__7cSSXApp);
#ifdef SKIP_ASM
// Applies the saved display options: the TV display format (a value above 2 counts as 0) and the screen offset.
void cSSXApp::activateBEOptions()
{
    cBEOptionInterface* pBEOption = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    switch (pBEOption->getOptions().iUseWidescreen) {
    case 0:
        GrMan->SetTVDisplayFormat(GM_FULLSCREEN);
        break;
    case 1:
        GrMan->SetTVDisplayFormat(GM_WIDESCREEN);
        break;
    case 2:
        GrMan->SetTVDisplayFormat(GM_ANIMORPHIC);
        break;
    default:
        GrMan->SetTVDisplayFormat(GM_FULLSCREEN);
        break;
    }
    GrMan->SetScreenOffset(pBEOption->getOptions().iHzDelta, pBEOption->getOptions().iVtDelta);
}
#endif

INCLUDE_ASM("main/ssxapp", initOnline__Fv);
#ifdef SKIP_ASM
// Online is on when the network adaptor (SMAP) or the USB modem (SPDUART) driver loads; PPPoE needs SMAP.
void initOnline()
{
    char args[256];
    gpIopLoader->loadModule("USBD.IRX", 0, 0x2B, "hub=1\0dev=11\0ed=32\0gtd=64\0itd=64\0ioreq=128");
    int smap = 0;
    gpIopLoader->loadModule("USBKB.IRX", 0, 0x10, "keybd=2\0debug=0");
    gpIopLoader->loadModule("DEV9.IRX", 0, 0, 0);
    gpIopLoader->startPowerOffThread();
    gpIopLoader->loadModule("INET.IRX", 1, 0x12, "mem=96KB\0debug=00");
    int length = sprintf(args, "icon=%sCNF\\SYS_NET.ICO%s%ciconsys=%sCNF\\ICON.SYS%s", "cdrom0:\\", ";1", 0,
                         "cdrom0:\\", ";1");
    gpIopLoader->loadModule("NETCNF.IRX", 1, length + 1, args);
    gpIopLoader->loadModule("INETCTL.IRX", 1, 0x14, "-no_auto\0-no_decode");
    EnableOnline = false;
    if (gpIopLoader->loadModule("SMAP.IRX", 0, 0, 0) >= 0) {
        EnableOnline = true;
        smap = 1;
    }
    gpIopLoader->loadModule("PPP.IRX", 1, 0, 0);
    length = sprintf(args, "dial=%sCNF\\DIAL_SPD.CNF%s%c-nogci", "cdrom0:\\", ";1", 0);
    if (gpIopLoader->loadModule("SPDUART.IRX", 0, length + 1, args) >= 0) {
        EnableOnline = true;
    }
    if (EnableOnline && smap) {
        gpIopLoader->loadModule("PPPOE.IRX", 1, 0, 0);
    }
    THREAD_yieldticks(10);
    if (EnableOnline) {
        gpIopLoader->loadMsifRpc();
        gpIopLoader->loadModule("LIBNET.IRX", 1, 0, 0);
        sceSifMInitRpc(0);
        gpIopLoader->loadModule("DRTYSCKF.IRX", 1, 0, 0);
        gpIopLoader->loadModule("LGAUD.IRX", 0, 0x12, "rpc=0\0maxstream=0");
        if (gpIopLoader->loadModule("VOIPF.IRX", 0, 0, 0) >= 0) {
            IopRpcInit();
        } else {
            IopRpcShutdown();
        }
    }
    createUsbKeyboard();
}
#endif

INCLUDE_RODATA("main/ssxapp", D_00479918);

INCLUDE_RODATA("main/ssxapp", D_00479938);

INCLUDE_RODATA("main/ssxapp", D_00479950);

INCLUDE_RODATA("main/ssxapp", D_00479968);

INCLUDE_RODATA("main/ssxapp", D_00479980);

INCLUDE_RODATA("main/ssxapp", D_00479998);

INCLUDE_RODATA("main/ssxapp", D_004799B0);

INCLUDE_RODATA("main/ssxapp", D_004799C8);

INCLUDE_RODATA("main/ssxapp", D_004799E0);

INCLUDE_RODATA("main/ssxapp", D_004799F8);

INCLUDE_RODATA("main/ssxapp", D_00479A10);

INCLUDE_RODATA("main/ssxapp", D_00479A28);

INCLUDE_RODATA("main/ssxapp", D_00479A40);

INCLUDE_RODATA("main/ssxapp", D_00479A50);

INCLUDE_RODATA("main/ssxapp", D_00479A60);

INCLUDE_RODATA("main/ssxapp", D_00479A70);

INCLUDE_RODATA("main/ssxapp", D_00479A80);

INCLUDE_RODATA("main/ssxapp", D_00479A90);

INCLUDE_RODATA("main/ssxapp", D_00479AA0);

INCLUDE_RODATA("main/ssxapp", D_00479AB0);

INCLUDE_RODATA("main/ssxapp", D_00479AC0);

INCLUDE_RODATA("main/ssxapp", D_00479AD0);

INCLUDE_RODATA("main/ssxapp", D_00479AE0);

INCLUDE_RODATA("main/ssxapp", D_00479AF0);

INCLUDE_RODATA("main/ssxapp", D_00479B00);

INCLUDE_RODATA("main/ssxapp", D_00479B10);

INCLUDE_RODATA("main/ssxapp", D_00479B20);

INCLUDE_RODATA("main/ssxapp", D_00479B30);

INCLUDE_RODATA("main/ssxapp", D_00479B40);

INCLUDE_RODATA("main/ssxapp", D_00479B50);

INCLUDE_RODATA("main/ssxapp", D_00479B60);

INCLUDE_RODATA("main/ssxapp", D_00479B70);

INCLUDE_RODATA("main/ssxapp", D_00479B80);

INCLUDE_RODATA("main/ssxapp", D_00479B90);

INCLUDE_RODATA("main/ssxapp", D_00479BA0);

INCLUDE_RODATA("main/ssxapp", D_00479BB0);

INCLUDE_RODATA("main/ssxapp", D_00479BC0);

INCLUDE_RODATA("main/ssxapp", D_00479BD0);

INCLUDE_RODATA("main/ssxapp", D_00479BE0);

INCLUDE_RODATA("main/ssxapp", D_00479BF0);

INCLUDE_RODATA("main/ssxapp", D_00479C00);

INCLUDE_RODATA("main/ssxapp", D_00479C10);

INCLUDE_RODATA("main/ssxapp", D_00479C28);

INCLUDE_RODATA("main/ssxapp", D_00479C38);

INCLUDE_RODATA("main/ssxapp", D_00479C48);

INCLUDE_RODATA("main/ssxapp", D_00479C58);

INCLUDE_RODATA("main/ssxapp", D_00479C68);

INCLUDE_RODATA("main/ssxapp", D_00479C78);

INCLUDE_RODATA("main/ssxapp", D_00479C88);

INCLUDE_RODATA("main/ssxapp", D_00479C98);

INCLUDE_RODATA("main/ssxapp", D_00479CA8);

INCLUDE_RODATA("main/ssxapp", D_00479CB8);

INCLUDE_RODATA("main/ssxapp", D_00479CC8);

INCLUDE_RODATA("main/ssxapp", D_00479CD8);

INCLUDE_RODATA("main/ssxapp", D_00479CE8);

INCLUDE_RODATA("main/ssxapp", D_00479CF8);

INCLUDE_RODATA("main/ssxapp", D_00479D10);

INCLUDE_RODATA("main/ssxapp", D_00479D28);

INCLUDE_RODATA("main/ssxapp", D_00479D40);

INCLUDE_RODATA("main/ssxapp", D_00479D58);

INCLUDE_RODATA("main/ssxapp", D_00479D70);

INCLUDE_RODATA("main/ssxapp", D_00479D88);

INCLUDE_RODATA("main/ssxapp", D_00479DA0);

INCLUDE_RODATA("main/ssxapp", D_00479DB0);

INCLUDE_RODATA("main/ssxapp", D_00479DC0);

INCLUDE_RODATA("main/ssxapp", D_00479DD0);

INCLUDE_RODATA("main/ssxapp", D_00479DE0);

INCLUDE_RODATA("main/ssxapp", D_00479DF0);

INCLUDE_RODATA("main/ssxapp", D_00479E00);

INCLUDE_RODATA("main/ssxapp", D_00479E10);

INCLUDE_RODATA("main/ssxapp", D_00479E28);

INCLUDE_RODATA("main/ssxapp", D_00479E40);

INCLUDE_RODATA("main/ssxapp", D_00479E58);

INCLUDE_RODATA("main/ssxapp", D_00479E68);

INCLUDE_RODATA("main/ssxapp", D_00479E80);

INCLUDE_RODATA("main/ssxapp", D_00479E98);

INCLUDE_RODATA("main/ssxapp", D_00479EA8);

INCLUDE_RODATA("main/ssxapp", D_00479EB8);

INCLUDE_RODATA("main/ssxapp", D_00479ED0);

INCLUDE_RODATA("main/ssxapp", D_00479EE0);

INCLUDE_RODATA("main/ssxapp", D_00479EF0);

INCLUDE_RODATA("main/ssxapp", D_00479F08);

INCLUDE_RODATA("main/ssxapp", D_00479F18);

INCLUDE_RODATA("main/ssxapp", D_00479F28);

INCLUDE_RODATA("main/ssxapp", D_00479F38);

INCLUDE_RODATA("main/ssxapp", D_00479F48);

INCLUDE_RODATA("main/ssxapp", D_00479F60);

INCLUDE_RODATA("main/ssxapp", D_00479F70);

INCLUDE_RODATA("main/ssxapp", D_00479F80);

INCLUDE_RODATA("main/ssxapp", D_00479F90);

INCLUDE_RODATA("main/ssxapp", D_00479FA0);

INCLUDE_RODATA("main/ssxapp", D_00479FB8);

INCLUDE_RODATA("main/ssxapp", D_00479FD0);

INCLUDE_RODATA("main/ssxapp", D_00479FE0);

INCLUDE_RODATA("main/ssxapp", D_00479FF0);

INCLUDE_RODATA("main/ssxapp", D_0047A008);

INCLUDE_RODATA("main/ssxapp", D_0047A020);

INCLUDE_RODATA("main/ssxapp", D_0047A038);

INCLUDE_RODATA("main/ssxapp", D_0047A050);

INCLUDE_RODATA("main/ssxapp", D_0047A068);

INCLUDE_RODATA("main/ssxapp", D_0047A080);

INCLUDE_RODATA("main/ssxapp", D_0047A098);

INCLUDE_RODATA("main/ssxapp", D_0047A0A8);

INCLUDE_RODATA("main/ssxapp", D_0047A0B8);

INCLUDE_RODATA("main/ssxapp", D_0047A0C8);

INCLUDE_RODATA("main/ssxapp", D_0047A0D8);

INCLUDE_RODATA("main/ssxapp", D_0047A0E8);

INCLUDE_RODATA("main/ssxapp", D_0047A100);

INCLUDE_RODATA("main/ssxapp", D_0047A110);

INCLUDE_RODATA("main/ssxapp", D_0047A128);

INCLUDE_RODATA("main/ssxapp", D_0047A138);

INCLUDE_RODATA("main/ssxapp", D_0047A148);

INCLUDE_RODATA("main/ssxapp", D_0047A158);

INCLUDE_RODATA("main/ssxapp", D_0047A168);

INCLUDE_RODATA("main/ssxapp", D_0047A178);

INCLUDE_RODATA("main/ssxapp", D_0047A188);

INCLUDE_RODATA("main/ssxapp", D_0047A198);

INCLUDE_RODATA("main/ssxapp", D_0047A1A8);

INCLUDE_RODATA("main/ssxapp", D_0047A1B8);

INCLUDE_RODATA("main/ssxapp", D_0047A1C8);

INCLUDE_RODATA("main/ssxapp", D_0047A1D8);

INCLUDE_RODATA("main/ssxapp", D_0047A1E8);

INCLUDE_RODATA("main/ssxapp", D_0047A1F8);

INCLUDE_RODATA("main/ssxapp", D_0047A208);

INCLUDE_RODATA("main/ssxapp", D_0047A218);

INCLUDE_RODATA("main/ssxapp", D_0047A228);

INCLUDE_RODATA("main/ssxapp", D_0047A238);

INCLUDE_RODATA("main/ssxapp", D_0047A248);

INCLUDE_RODATA("main/ssxapp", D_0047A258);

INCLUDE_RODATA("main/ssxapp", D_0047A268);

INCLUDE_RODATA("main/ssxapp", D_0047A278);

INCLUDE_RODATA("main/ssxapp", D_0047A288);

INCLUDE_RODATA("main/ssxapp", D_0047A298);

INCLUDE_RODATA("main/ssxapp", D_0047A2A8);

INCLUDE_RODATA("main/ssxapp", D_0047A2B8);

INCLUDE_RODATA("main/ssxapp", D_0047A2C8);

INCLUDE_RODATA("main/ssxapp", D_0047A2D8);

INCLUDE_RODATA("main/ssxapp", D_0047A2E8);

INCLUDE_RODATA("main/ssxapp", D_0047A2F8);

INCLUDE_RODATA("main/ssxapp", D_0047A308);

INCLUDE_RODATA("main/ssxapp", D_0047A318);

INCLUDE_RODATA("main/ssxapp", D_0047A328);

INCLUDE_RODATA("main/ssxapp", D_0047A338);

INCLUDE_RODATA("main/ssxapp", D_0047A348);

INCLUDE_RODATA("main/ssxapp", D_0047A358);

INCLUDE_RODATA("main/ssxapp", D_0047A368);

INCLUDE_RODATA("main/ssxapp", D_0047A380);

INCLUDE_RODATA("main/ssxapp", D_0047A398);

INCLUDE_RODATA("main/ssxapp", D_0047A3A8);

INCLUDE_RODATA("main/ssxapp", D_0047A3B8);

INCLUDE_RODATA("main/ssxapp", D_0047A3C8);

INCLUDE_RODATA("main/ssxapp", D_0047A3E0);

INCLUDE_RODATA("main/ssxapp", D_0047A3F8);

INCLUDE_RODATA("main/ssxapp", D_0047A410);

INCLUDE_RODATA("main/ssxapp", D_0047A428);

INCLUDE_RODATA("main/ssxapp", D_0047A440);

INCLUDE_RODATA("main/ssxapp", D_0047A460);

INCLUDE_RODATA("main/ssxapp", D_0047A480);

INCLUDE_RODATA("main/ssxapp", D_0047A4A0);

INCLUDE_RODATA("main/ssxapp", D_0047A4B8);

INCLUDE_RODATA("main/ssxapp", D_0047A4D8);

INCLUDE_RODATA("main/ssxapp", D_0047A4F8);

INCLUDE_RODATA("main/ssxapp", D_0047A510);

INCLUDE_RODATA("main/ssxapp", D_0047A530);

INCLUDE_RODATA("main/ssxapp", D_0047A550);

INCLUDE_RODATA("main/ssxapp", D_0047A578);

INCLUDE_RODATA("main/ssxapp", D_0047A598);

INCLUDE_RODATA("main/ssxapp", D_0047A5B8);

INCLUDE_RODATA("main/ssxapp", D_0047A5D8);

INCLUDE_RODATA("main/ssxapp", D_0047A5F8);

INCLUDE_RODATA("main/ssxapp", D_0047A608);

INCLUDE_RODATA("main/ssxapp", D_0047A618);

INCLUDE_RODATA("main/ssxapp", D_0047A630);

INCLUDE_RODATA("main/ssxapp", D_0047A640);

INCLUDE_RODATA("main/ssxapp", D_0047A650);

INCLUDE_RODATA("main/ssxapp", D_0047A660);

INCLUDE_RODATA("main/ssxapp", D_0047A670);

INCLUDE_RODATA("main/ssxapp", D_0047A680);

INCLUDE_RODATA("main/ssxapp", D_0047A690);

INCLUDE_RODATA("main/ssxapp", D_0047A6A0);

INCLUDE_RODATA("main/ssxapp", D_0047A6B8);

INCLUDE_RODATA("main/ssxapp", D_0047A6D0);

INCLUDE_RODATA("main/ssxapp", D_0047A6E8);

INCLUDE_RODATA("main/ssxapp", D_0047A700);

INCLUDE_RODATA("main/ssxapp", D_0047A718);

INCLUDE_RODATA("main/ssxapp", D_0047A728);

INCLUDE_RODATA("main/ssxapp", D_0047A740);

INCLUDE_RODATA("main/ssxapp", D_0047A758);

INCLUDE_RODATA("main/ssxapp", D_0047A770);

INCLUDE_RODATA("main/ssxapp", D_0047A788);

INCLUDE_RODATA("main/ssxapp", D_0047A798);

INCLUDE_RODATA("main/ssxapp", D_0047A7A8);

INCLUDE_RODATA("main/ssxapp", D_0047A7B8);

INCLUDE_RODATA("main/ssxapp", D_0047A7C8);

INCLUDE_RODATA("main/ssxapp", D_0047A7D8);

INCLUDE_RODATA("main/ssxapp", D_0047A7E8);

INCLUDE_RODATA("main/ssxapp", D_0047A7F8);

INCLUDE_RODATA("main/ssxapp", D_0047A808);

INCLUDE_RODATA("main/ssxapp", D_0047A818);

INCLUDE_RODATA("main/ssxapp", D_0047A828);

INCLUDE_RODATA("main/ssxapp", D_0047A840);

INCLUDE_RODATA("main/ssxapp", D_0047A858);

INCLUDE_RODATA("main/ssxapp", D_0047A870);

INCLUDE_RODATA("main/ssxapp", D_0047A888);

INCLUDE_RODATA("main/ssxapp", D_0047A8D0);

INCLUDE_RODATA("main/ssxapp", D_0047A8E0);

INCLUDE_RODATA("main/ssxapp", D_0047A8F8);

INCLUDE_RODATA("main/ssxapp", D_0047A910);

INCLUDE_RODATA("main/ssxapp", D_0047A928);

INCLUDE_RODATA("main/ssxapp", D_0047A940);

INCLUDE_RODATA("main/ssxapp", D_0047A958);

INCLUDE_RODATA("main/ssxapp", D_0047A968);

INCLUDE_RODATA("main/ssxapp", D_0047A978);

INCLUDE_RODATA("main/ssxapp", D_0047A988);

INCLUDE_RODATA("main/ssxapp", D_0047A998);

INCLUDE_RODATA("main/ssxapp", D_0047A9C8);

INCLUDE_RODATA("main/ssxapp", D_0047A9D8);

INCLUDE_RODATA("main/ssxapp", D_0047A9E8);

INCLUDE_RODATA("main/ssxapp", D_0047A9F8);

INCLUDE_RODATA("main/ssxapp", D_0047AA08);

INCLUDE_RODATA("main/ssxapp", D_0047AA20);

INCLUDE_RODATA("main/ssxapp", D_0047AA58);

INCLUDE_RODATA("main/ssxapp", D_0047AA68);

INCLUDE_RODATA("main/ssxapp", D_0047AA78);

INCLUDE_RODATA("main/ssxapp", D_0047AA90);

#ifdef VERSION_US // PAL has no SPD dial-up modem support
INCLUDE_RODATA("main/ssxapp", D_0047AAA0);
#endif

#ifdef VERSION_US // PAL has no SPD dial-up modem support
INCLUDE_RODATA("main/ssxapp", D_0047AAC8);
#endif

INCLUDE_RODATA("main/ssxapp", D_0047AAD8);

INCLUDE_RODATA("main/ssxapp", D_0047AAE8);

INCLUDE_RODATA("main/ssxapp", D_0047AAF8);

INCLUDE_RODATA("main/ssxapp", D_0047AB08);

INCLUDE_RODATA("main/ssxapp", D_0047AB18);

INCLUDE_RODATA("main/ssxapp", D_0047AB30);

INCLUDE_RODATA("main/ssxapp", kLoadIconShape);
#ifdef SKIP_ASM
// A shape file (SHPS) holding the "load" image.
const unsigned char kLoadIconShape[0x7E0] = {
#include "main/loadiconshape.inc"
};
#endif
