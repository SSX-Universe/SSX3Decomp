// The first front-end unity translation unit (PSP __sti__all_in_one_fe_cpp): the PS2 built fe/debugfe through
// path/patheditmenu as one unit. This file holds its static initialiser (named through config/static_inits.txt),
// which retail places inside the unit's inline-copy run, between inline/debugfe_1DBAB8 and inline/debugfe_1DC900;
// its $I/$D stubs are fe/all_in_one_fe_stubs.
#include "common.h"
#include "confman/cfm_sav.h"
#include "fe/ovstateeventresults.h"
#include "worldpainter/worldpainterlayer.h"
#include "worldpainter/worldpainterquery.h"
#include "vector.h"
#include "argb.h"
#include "fe/feflowstate.h"
#include "fe/festatenetbase.h"
#ifdef SKIP_ASM
#include "fe/festatenetmainmenu.h"
#endif

#ifdef SKIP_ASM
// This unit's own file static (as in online/lobbyman, after worldpainterquery.h's here): a region type with every
// bit set (layer 0xFF, id 0xFFFFFF), a descriptive placeholder name (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);

// The unity unit's " " (fe/ovstates.h's cOVState constructor copies it). fe/festatenetmainmenu reads it
// gp-relative, so retail had it as a small global, not only a literal; the asm build takes it from the unnamed
// .sdata piece before fe/festatecharselect's.
char D_004A1390[2] = " ";
#endif


INCLUDE_ASM("fe/all_in_one_fe", func_001DBC98);
#ifdef SKIP_ASM
// The static initialiser/destroyer of the front end's all-in-one unit (PSP: __sti__all_in_one_fe_cpp builds the
// same globals in the same order). GCC builds it from the definitions below; its symbol gets this name through
// config/static_inits.txt (scripts/rename_static_init.py). Names are the PSP ones where the PSP initialiser has
// the same object at the same place; D_ names are PS2-only or unplaced. The two sizes are copy-initialised (with
// direct initialisation GCC reuses kLens0Colour's zero for their z instead of storing zero).
t3Vector gSmallSize = t3Vector(100.0f, 128.0f, 0.0f);
t3Vector gBigSize = t3Vector(130.0f, 166.0f, 0.0f);
tARGB gStaticColour(0.5f, 0.0f, 0.0f, 0.0f);
tARGB gDisableColour(1.0f, 0.6f, 0.6f, 0.6f);
tARGB kInvalidColour(1.0f, 0.90196085f, 0.117647067f, 0.117647067f);
tARGB kOriginalColour(1.0f, 0.862745166f, 0.34117648f, 0.0f);
tARGB kColourEnabled(1.0f, 1.0f, 1.0f, 1.0f);
tARGB kColourDisabled(1.0f, 0.8f, 0.2f, 0.2f);
tARGB kColourPurchased(1.0f, 0.0f, 1.0f, 0.0f);
tARGB kColourNonSelectable(1.0f, 0.0f, 0.0f, 0.0f);
tARGB kColourHilight(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kColourNormal(1.0f, 1.0f, 1.0f, 1.0f);
tARGB kColourHeader(1.0f, 0.5f, 1.0f, 1.0f);
// The front end's flow state (PSP name; every cFEFlowState call uses this one).
cFEFlowState gFlowState;
// festatenet's challenge state (gNetChallengePending and the AI rider count after it; the PSP initialiser has no such
// pair).
tNetChallengeFlags gNetChallengePending;
tARGB kFEUnknownColour(1.0f, 0.0f, 0.1f, 0.9f);
tARGB gPopupWhite(1.0f, 1.0f, 1.0f, 1.0f);
tARGB gPopupBlack(1.0f, 0.0f, 0.0f, 0.0f);
tARGB gPopupBlue(1.0f, 0.4f, 0.72f, 0.79f);
tARGB gtStaticColor(0.4f, 0.0f, 0.0f, 0.0f);
tARGB gtNotStatic(1.0f, 1.0f, 1.0f, 1.0f);
tARGB gtEnabled(1.0f, 1.0f, 0.5f, 0.25f);
tARGB gtSelectedKey(1.0f, 0.0f, 0.0f, 0.0f);
tARGB gtNonSelectedKey(0.3f, 0.0f, 0.0f, 0.0f);
tARGB gSelectedColour(1.0f, 1.0f, 1.0f, 1.0f);
tARGB gUnselectedColour(0.6f, 1.0f, 1.0f, 1.0f);
tARGB cOVState_HEAT_STANDINGS::sSelectedColour(1.0f, 1.0f, 1.0f, 1.0f);
tARGB gUnusedWhiteColour(1.0f, 1.0f, 1.0f, 1.0f);
#endif

INCLUDE_RODATA("fe/all_in_one_fe", _vt$24cFEStateReadMessagePopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$20cFEStateNetMessenger);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$15cFEStateRelogin);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$15cFEStateNetNews);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$13cFEStateStats);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$13cFEStateLogin);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$23cFEStateCreateDuplicate);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$19cFEStateCreateStep2);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$19cFEStateCreateStep1);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$21cFEStateNetAccountMem);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$21cFEStateAuthDNASError);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$16cFEStateAuthDNAS);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$17cFEStateNetConfig);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$29cFEStateOnlineCharacterSelect);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$30cFEStateChallengeReceivedPopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$22cFEStateChallengePopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$21cFEStateSelectPersona);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$21cFEUseExistingAccount);

INCLUDE_RODATA("fe/all_in_one_fe", D_00469178);

INCLUDE_RODATA("fe/all_in_one_fe", D_00469248);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$8cOVSound);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$10cFEUISound);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$19cFEStateRequestLine);

INCLUDE_RODATA("fe/all_in_one_fe", D_00469448);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$29cFEPopupSelectMultiplayerMode);

INCLUDE_RODATA("fe/all_in_one_fe", D_004695E8);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$18cFEStateTrophyRoom);

INCLUDE_RODATA("fe/all_in_one_fe", D_00469788);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$20cFEStateMountainRoom);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$19cFEStateVideoPlayer);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$21cFEStatePreviewReward);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$31cFEStateRewardGalleryCheatChars);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$25cFEStateRewardGalleryToys);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$27cFEStateRewardGalleryVideos);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$32cFEStateRewardGalleryConceptArts);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$33cFEStateRewardGalleryTradingCards);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$28cFEStateRewardGalleryPosters);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046A3C8);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$17cFEStateCharEquip);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$20cFEStateNetHelpPopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$26cFEStateNetCreateRoomPopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$17cFEStateLobbyMenu);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$24cFEStateNetQuickMessages);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$19cFEStateNetSSXWorld);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$25cFEStateNetQuickPlayPopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$23cFEStateOnlineAgreement);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$22cFEStateOnlineMainMenu);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$16cFEStateChatRoom);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$22cFEStateBraggingRights);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$19cBraggingRightsMenu);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046B090);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046B160);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$17cFEPopupScreenPos);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$24cFEPopupVideoCalibration);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$19cFEPopupOptionReset);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$13cFEStateLegal);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$15cFEStateMemCard);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$13cFEBlankPopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$11cFEStateNet);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046B918);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046B9E8);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$13cFEStateTitle);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$18cFEStateTransition);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$18cFEStateBackground);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046BD28);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046BDF8);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$14cKeyboardPopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$9cFELocale);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$19cFEStateProfileLoad);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046C158);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$27cFEStateOptionsDeviceSelect);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$23cFEStateOptionsSaveLoad);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$25cFEStateOptionsController);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$18cFEStateOptionsHUD);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$20cFEStateOptionsSound);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$19cFEStateOptionsGame);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$15cFEStateOptions);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$15cFEPopupConfirm);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$10cFEMemCard);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$16cUIStateBuyPopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$12cScreenPopup);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$10cPopupInfo);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046CCC0);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046CD90);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046CE60);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$23cFEStateCheatCharSelect);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$18cFEStateCharSelect);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$8cFEState);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$15cScreenKeyboard);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$8cFEInput);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$17cDebugLobbyScreen);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D378);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D3D0);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D428);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D480);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoom);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D530);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D588);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D5E0);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$t11AccountMenu2ZQ217cDebugLobbyScreen8OnCreateZQ217cDebugLobbyScreen7OnLogin);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$t18AccountDetailsMenu1ZQ217cDebugLobbyScreen8OnCreate);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$t18AccountDetailsMenu1ZQ217cDebugLobbyScreen7OnLogin);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D740);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D798);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$7cRealFE);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$9cFECustom);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$18cUILocaleInterface);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$3cFE);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$15cPrivateMessage);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$9cFECamera);

INCLUDE_RODATA("fe/all_in_one_fe", D_0046D900);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$12cDebugScreen);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$10cAppModule);

INCLUDE_RODATA("fe/all_in_one_fe", kStatsCourses);

INCLUDE_RODATA("fe/all_in_one_fe", kStatsFreestyleModes);

INCLUDE_RODATA("fe/all_in_one_fe", kStatsRaceModes);
#ifdef SKIP_ASM
// The stats screen's course table (Id, Location, Event, Mode; the last nine rows are empty) and its event modes.
const tStatsCourse kStatsCourses[0x1D] = {
    { 4, 0, 0, 1 },
    { 5, 1, 0, 1 },
    { 6, 2, 0, 1 },
    { 7, 3, 0, 1 },
    { 8, 4, 0, 1 },
    { 9, 14, 4, 1 },
    { 10, 15, 4, 1 },
    { 11, 16, 4, 1 },
    { 12, 5, 1, 2 },
    { 13, 6, 1, 2 },
    { 14, 7, 1, 2 },
    { 20, 14, 4, 2 },
    { 21, 15, 4, 2 },
    { 22, 16, 4, 2 },
    { 23, 8, 2, 2 },
    { 24, 9, 2, 2 },
    { 25, 10, 2, 2 },
    { 26, 11, 3, 2 },
    { 27, 12, 3, 2 },
    { 28, 13, 3, 2 },
};
const int kStatsFreestyleModes[4] = { 1, 4, 2, 3 };
const int kStatsRaceModes[4] = { 0, 4 };
#endif

INCLUDE_RODATA("fe/all_in_one_fe", D_0046DBA8);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$18cUICustomInterface);

INCLUDE_RODATA("fe/all_in_one_fe", _vt$17cUISoundInterface);

